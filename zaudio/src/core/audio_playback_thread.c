#include "audio_engine_internal.h"
#include <zephyr/logging/log.h>
#include <errno.h>
#include <string.h>

LOG_MODULE_DECLARE(audio_engine, LOG_LEVEL_DBG);

static int audio_playback_submit(audio_engine_t *engine, int16_t *block)
{
    uint32_t start_cycles = k_cycle_get_32();

    int ret = audio_backend_write(
                    &engine->backend,
                    block,
                    engine->output_buffer.block_size);

    uint32_t elapsed_cycles =
        k_cycle_get_32() - start_cycles;

    audio_stats_record(&engine->stats,
                       &engine->stats.playback_profile,
                       elapsed_cycles);

    if(ret < 0)
    {
        atomic_inc(&engine->stats.backend_errors);
    }
    else
    {
        atomic_inc(&engine->stats.submitted_blocks);
    }

    return ret;
}

void audio_playback_thread(void *p1, void *p2, void *p3)
{
    ARG_UNUSED(p2);
    ARG_UNUSED(p3);

    audio_engine_t *engine = p1;
    audio_backend_t *backend = &engine->backend;

    int16_t *block = NULL;

    uint32_t prefilled_blocks = 0;

    bool startup_notified = false;

    int ret = 0;
    int stop_ret;

    LOG_INF("Playback thread started");

    while (prefilled_blocks < AUDIO_BACKEND_PREFILL)
    {
        if (!atomic_get(&engine->run_requested))
        {
            ret = -ECANCELED;
            goto cleanup;
        }

        do
        {
            ret = audio_buffer_acquire_ready_block(&engine->output_buffer, &block, K_MSEC(AUDIO_THREAD_TIMEOUT_MS));
            if(ret == -EAGAIN && atomic_get(&engine->run_requested))
            {
                atomic_inc(&engine->stats.playback_timeouts);
            }
        } while (ret == -EAGAIN && atomic_get(&engine->run_requested));

        if (ret < 0)
        {
            if (ret == -EAGAIN && !atomic_get(&engine->run_requested))
            {
                ret = -ECANCELED;
            }
            else
            {
                LOG_ERR("Prefill block acquisition failed: %d", ret);
            }

            goto cleanup;
        }

        if (!atomic_get(&engine->run_requested))
        {
            ret = -ECANCELED;
            goto cleanup;
        }

        ret = audio_playback_submit(engine, block);
        if (ret < 0)
        {
            LOG_ERR("Backend prefill failed: %d", ret);
            goto cleanup;
        }

        block = NULL;

        prefilled_blocks++;
    }

    LOG_INF("Backend prefilled with %u blocks", prefilled_blocks);

    if (!atomic_get(&engine->run_requested))
    {
        ret = -ECANCELED;
        goto cleanup;
    }

    ret = audio_backend_start(backend);

    if (ret < 0)
    {
        LOG_ERR("Backend start failed: %d", ret);
        goto cleanup;
    }

    engine->playback_start_result = 0;

    startup_notified = true;

    k_sem_give(&engine->playback_started);

    LOG_INF("Audio playback started");

    while (atomic_get(&engine->run_requested))
    {
        do
        {
            ret = audio_buffer_acquire_ready_block(&engine->output_buffer, &block, K_MSEC(AUDIO_THREAD_TIMEOUT_MS));
        } while (ret == -EAGAIN && atomic_get(&engine->run_requested));

        if (ret < 0)
        {
            if (ret == -EAGAIN && !atomic_get(&engine->run_requested))
            {
                ret = 0;
            }
            else
            {
                LOG_ERR("Playback block acquisition failed: %d", ret);
            }
            goto cleanup;
        }

        if (!atomic_get(&engine->run_requested))
        {
            ret = 0;
            goto cleanup;
        }

        ret = audio_playback_submit(engine, block);
        if (ret < 0)
        {
            LOG_ERR("Backend write failed: %d", ret);
            goto cleanup;
        }

        block = NULL;
    }

    ret = 0;

cleanup:

    if(ret < 0 && ret != -ECANCELED)
    {
        audio_engine_report_error(engine, ret);
    }

    atomic_clear(&engine->run_requested);

    if(block != NULL)
    {
        audio_buffer_release_block(&engine->output_buffer, block);
        block = NULL;
    }

    if(backend->state == BACKEND_READY ||
       backend->state == BACKEND_RUNNING ||
       backend->state == BACKEND_ERROR)
    {
        stop_ret = audio_backend_stop(backend);
        if(stop_ret < 0)
        {
            LOG_ERR("Backend stop failed: %d", stop_ret);
            audio_engine_report_error(engine, stop_ret);

            if(ret == 0 || ret == -ECANCELED)
            {
                ret = stop_ret;
            }
        }
    }

    if(!startup_notified)
    {
        engine->playback_start_result = (ret < 0) ? ret : -ECANCELED;
        k_sem_give(&engine->playback_started);
    }

    LOG_INF("Playback thread exited: %d", ret);
}
