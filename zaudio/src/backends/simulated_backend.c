#include <zaudio/simulated_backend.h>

#include <zephyr/logging/log.h>

#include <errno.h>
#include <string.h>

LOG_MODULE_REGISTER(simulated_backend, LOG_LEVEL_INF);


/* Private callback declarations */

static int simulated_init(audio_backend_t *backend);

static int simulated_start(audio_backend_t *backend);

static int simulated_write(audio_backend_t *backend,
                           int16_t *block,
                           size_t bytes);

static int simulated_stop(audio_backend_t *backend);


static const audio_backend_ops_t simulated_ops = {
    .init  = simulated_init,
    .start = simulated_start,
    .write = simulated_write,
    .stop  = simulated_stop
};


/*
 * Simulated DMA worker.
 *
 * Consumes one PCM block per playback period and
 * returns the consumed block to the output slab.
 */
static void simulated_dma_worker(void *p1,
                                 void *p2,
                                 void *p3)
{
    ARG_UNUSED(p2);
    ARG_UNUSED(p3);

    audio_backend_t *backend = p1;
    simulated_backend_data_t *data = backend->data;

    int16_t *block;
    int ret;

    while (true)
    {
        /* Wait until playback is requested. */
        k_sem_take(&data->start_sem, K_FOREVER);

        while (atomic_get(&data->running))
        {
            block = NULL;

            ret = k_msgq_get(&data->tx_queue,
                             &block,
                             K_NO_WAIT);

            if (ret < 0)
            {
                /*
                 * No PCM block available.
                 * Simulate one silent playback period.
                 */
                data->stats.underrun_count++;

                k_sleep(K_USEC(data->period_us));

                continue;
            }

            /*
             * Simulate asynchronous DMA transmission.
             */
            k_sleep(K_USEC(data->period_us));

            data->stats.blocks_played++;

            data->stats.frames_played +=
                backend->pcm->period_size;

            data->stats.bytes_played +=
                backend->buffer->block_size;

            /*
             * Playback completed.
             * Return ownership to the output slab.
             */
            audio_buffer_release_block(
                backend->buffer,
                block);
        }

        /*
         * No active block is owned by the worker.
         * Notify the stop callback.
         */
        k_sem_give(&data->stop_sem);
    }
}


/*
 * Initialize simulated playback resources.
 */
static int simulated_init(audio_backend_t *backend)
{
    simulated_backend_data_t *data = backend->data;

    if (data == NULL)
    {
        LOG_ERR("Invalid simulated backend data");
        return -EINVAL;
    }

    if (data->initialized)
    {
        LOG_ERR("Simulated backend already initialized");
        return -EPERM;
    }

    if (backend->buffer->block_count >
        SIM_BACKEND_QUEUE_DEPTH)
    {
        LOG_ERR("Output block count exceeds TX queue capacity");
        return -EINVAL;
    }

    uint64_t period_us =
        ((uint64_t)backend->pcm->period_size * 1000000ULL)
        / backend->pcm->rate;

    if (period_us == 0U || period_us > UINT32_MAX)
    {
        LOG_ERR("Invalid playback period");
        return -EINVAL;
    }

    data->period_us = (uint32_t)period_us;

    k_msgq_init(
        &data->tx_queue,
        data->tx_queue_storage,
        sizeof(int16_t *),
        backend->buffer->block_count);

    k_sem_init(&data->start_sem, 0, 1);
    k_sem_init(&data->stop_sem, 0, 1);

    atomic_clear(&data->running);

    memset(&data->stats, 0, sizeof(data->stats));

    k_thread_create(
        &data->worker_thread,
        data->worker_stack,
        K_KERNEL_STACK_SIZEOF(data->worker_stack),
        simulated_dma_worker,
        backend,
        NULL,
        NULL,
        SIM_BACKEND_PRIORITY,
        0,
        K_NO_WAIT);

    data->initialized = true;

    LOG_INF("Simulated backend initialized");

    LOG_INF("Playback period: %u us",
            data->period_us);

    return 0;
}


/*
 * Start simulated playback.
 *
 * At least one PCM block must be queued.
 */
static int simulated_start(audio_backend_t *backend)
{
    simulated_backend_data_t *data = backend->data;

    if (!data->initialized)
    {
        return -EPERM;
    }

    if (atomic_get(&data->running))
    {
        return -EPERM;
    }

    if (k_msgq_num_used_get(&data->tx_queue) == 0U)
    {
        LOG_WRN("Cannot start without prefilled PCM blocks");
        return -EAGAIN;
    }

    /*
     * Remove any stale acknowledgement from
     * an earlier playback session.
     */
    k_sem_reset(&data->stop_sem);

    atomic_set(&data->running, 1);

    k_sem_give(&data->start_sem);

    LOG_INF("Simulated playback started");

    return 0;
}


/*
 * Submit a PCM block.
 *
 * Success transfers block ownership to the backend.
 * Failure leaves ownership with the caller.
 */
static int simulated_write(audio_backend_t *backend,
                           int16_t *block,
                           size_t bytes)
{
    simulated_backend_data_t *data = backend->data;

    if (!data->initialized)
    {
        return -EPERM;
    }

    if (block == NULL ||
        bytes != backend->buffer->block_size)
    {
        return -EINVAL;
    }

    return k_msgq_put(
        &data->tx_queue,
        &block,
        K_NO_WAIT);
}


/*
 * Stop playback and release pending PCM blocks.
 */
static int simulated_stop(audio_backend_t *backend)
{
    simulated_backend_data_t *data = backend->data;

    if (data == NULL || !data->initialized)
    {
        return -EPERM;
    }

    /*
     * If playback is active, request shutdown
     * and wait until the worker releases its
     * current block.
     */
    if (atomic_get(&data->running))
    {
        atomic_clear(&data->running);

        k_sem_take(&data->stop_sem, K_FOREVER);
    }

    /*
     * The worker is now inactive.
     *
     * Release all remaining backend-owned blocks.
     */
    int16_t *block = NULL;

    while (k_msgq_get(&data->tx_queue,
                      &block,
                      K_NO_WAIT) == 0)
    {
        audio_buffer_release_block(
            backend->buffer,
            block);

        data->stats.blocks_dropped++;
    }

    LOG_INF("Simulated playback stopped");

    return 0;
}


/*
 * Bind the common backend instance to the
 * simulated backend implementation.
 */
int simulated_backend_bind(
    audio_backend_t *backend,
    simulated_backend_data_t *data,
    const pcm_config_t *pcm,
    audio_buffer_t *buffer)
{
    if (backend == NULL ||
        data == NULL ||
        pcm == NULL ||
        buffer == NULL)
    {
        return -EINVAL;
    }

    if (backend->state != BACKEND_UNINITIALIZED ||
        data->initialized)
    {
        return -EPERM;
    }

    backend->ops = &simulated_ops;
    backend->pcm = pcm;
    backend->buffer = buffer;
    backend->data = data;

    return 0;
}


/*
 * Retrieve playback statistics.
 *
 * Statistics may only be read when playback
 * is stopped.
 */
int simulated_backend_get_stats(
    const audio_backend_t *backend,
    simulated_backend_stats_t *stats)
{
    if (backend == NULL || stats == NULL)
    {
        return -EINVAL;
    }

    if (backend->ops != &simulated_ops ||
        backend->data == NULL)
    {
        return -EINVAL;
    }

    const simulated_backend_data_t *data =
        backend->data;

    if (!data->initialized)
    {
        return -EPERM;
    }

    if (backend->state != BACKEND_READY)
    {
        return -EBUSY;
    }

    *stats = data->stats;

    return 0;
}