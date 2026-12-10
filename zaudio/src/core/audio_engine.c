#include "audio_engine_internal.h"
#include <zephyr/logging/log.h>
#include <errno.h>
#include <string.h>

LOG_MODULE_REGISTER(audio_engine, LOG_LEVEL_DBG);

static const audio_source_t stream_sources[AUDIO_MAX_STREAMS] =
{
    SOURCE_PCM,
    SOURCE_PCM,
    SOURCE_TONE
};

int audio_engine_init(audio_engine_t *engine)
{
    if(engine == NULL)
    {
        LOG_ERR("Engine pointer is NULL");
        return -EINVAL;
    }
    if (engine->state != ENGINE_UNINITIALIZED)
    {
        LOG_ERR("Engine already initialized or in error state");
        return -EPERM;
    }
    audio_stats_init(&engine->stats);

    engine->input_pcm = (pcm_config_t) {
        .rate = AUDIO_SAMPLE_RATE,
        .channels = AUDIO_CHANNEL_MONO,
        .period_size = AUDIO_BLOCK_SAMPLES,
        .period_count = AUDIO_INPUT_BLOCKS
    };

    engine->output_pcm = (pcm_config_t) {
        .rate = AUDIO_SAMPLE_RATE,
        .channels = AUDIO_CHANNEL_STEREO,
        .period_size = AUDIO_BLOCK_SAMPLES,
        .period_count = AUDIO_OUTPUT_BLOCKS
    };


    int ret;
    audio_gain_init(&engine->master_gain, AUDIO_INITIAL_MASTER_GAIN);

    ret = audio_ctl_init(&engine->ctl);
    if(ret < 0)
    {
        LOG_ERR("Audio control initialization failed: %d", ret);
        engine->state = ENGINE_ERROR;
        return ret;
    }

    for(int i = 0; i < AUDIO_MAX_STREAMS; i++)
    {
        ret = audio_buffer_init(&engine->input_buffer[i], engine->input_slab_storage[i], AUDIO_INPUT_BLOCK_BYTES, AUDIO_INPUT_BLOCKS, engine->input_queue_storage[i]);
        if (ret < 0)
        {
            LOG_ERR("Failed to initialize buffer %d: %d", i, ret);
            goto init_failed;
        }

        ret = audio_stream_init(&engine->stream[i], i, stream_sources[i], AUDIO_INITIAL_STREAM_GAIN, &engine->input_pcm, &engine->input_buffer[i]);
        if (ret < 0)
        {
            LOG_ERR("Failed to initialize stream %d: %d", i, ret);
            goto init_failed;
        }
        ret = audio_engine_source_init(engine, i);
        if(ret < 0)
        {
            engine->state = ENGINE_ERROR;
            return ret;
        }

        ret = audio_stream_open(&engine->stream[i]);
        if (ret < 0)
        {
            LOG_ERR("Failed to open stream %d: %d", i, ret);
            goto init_failed;
        }
    }
    ret = audio_buffer_init(&engine->output_buffer, engine->output_slab_storage, AUDIO_OUTPUT_BLOCK_BYTES,
                              AUDIO_OUTPUT_BLOCKS, engine->output_queue_storage);

    if (ret < 0)
    {
        LOG_ERR("Output buffer initialization failed");
        goto init_failed;
    }

    atomic_clear(&engine->run_requested);
    atomic_clear(&engine->worker_error);

    k_sem_init(&engine->playback_started, 0, 1);

    engine->playback_start_result = -EINPROGRESS;

    engine->state = ENGINE_STOPPED;

    LOG_INF("Audio engine initialized successfully");

    return 0;

    init_failed:
    engine->state = ENGINE_ERROR;
    return ret;
}

void audio_engine_report_error(audio_engine_t *engine,int error)
{
    if (error < 0)
    {
        atomic_cas(&engine->worker_error, 0, error);
        atomic_clear(&engine->run_requested);
    }
}

static void audio_engine_drain_buffer(audio_buffer_t *buffer)
{
    int16_t *block = NULL;

    while (audio_buffer_acquire_ready_block(
               buffer,
               &block,
               K_NO_WAIT) == 0)
    {
        audio_buffer_release_block(buffer, block);

        block = NULL;
    }
}

int audio_engine_start(audio_engine_t *engine)
{
    int ret;
    int stop_ret;

    if (engine == NULL)
    {
        LOG_ERR("Invalid engine pointer");
        return -EINVAL;
    }

    if (engine->state != ENGINE_STOPPED)
    {
        LOG_ERR("Engine is not stopped");
        return -EPERM;
    }

    if (engine->backend.state != BACKEND_READY)
    {
        LOG_ERR("Audio backend is not ready");
        return -EPERM;
    }

    engine->state = ENGINE_STARTING;

    k_sem_reset(&engine->playback_started);

    atomic_clear(&engine->worker_error);

    engine->playback_start_result = -EINPROGRESS;

    for (int i = 0; i < AUDIO_MAX_STREAMS; i++)
    {
        ret = audio_stream_start(&engine->stream[i]);
        if (ret < 0)
        {
            LOG_ERR("Failed to start stream %d: %d", i, ret);
            for (int j = 0; j < i; j++)
            {
                audio_stream_stop(&engine->stream[j]);
            }
            engine->state = ENGINE_ERROR;
            return ret;
        }
    }

    atomic_set(&engine->run_requested, 1);

    k_thread_create(
        &engine->reader_thread,
        engine->reader_stack,
        K_KERNEL_STACK_SIZEOF(engine->reader_stack),
        audio_reader_thread,
        engine,
        NULL,
        NULL,
        AUDIO_READER_PRIORITY,
        0,
        K_NO_WAIT);
    k_thread_name_set(&engine->reader_thread, "zaudio_reader");

    k_thread_create(
        &engine->mixer_thread,
        engine->mixer_stack,
        K_KERNEL_STACK_SIZEOF(engine->mixer_stack),
        audio_mixer_thread,
        engine,
        NULL,
        NULL,
        AUDIO_MIXER_PRIORITY,
        0,
        K_NO_WAIT);
    k_thread_name_set(&engine->mixer_thread, "zaudio_mixer");

    k_thread_create(
        &engine->playback_thread,
        engine->playback_stack,
        K_KERNEL_STACK_SIZEOF(engine->playback_stack),
        audio_playback_thread,
        engine,
        NULL,
        NULL,
        AUDIO_PLAYBACK_PRIORITY,
        0,
        K_NO_WAIT);
    k_thread_name_set(&engine->playback_thread, "zaudio_playback");

    ret = k_sem_take(&engine->playback_started, K_MSEC(AUDIO_START_TIMEOUT_MS));

    if (ret < 0)
    {
        LOG_ERR("Playback startup timed out");
        ret = -ETIMEDOUT;
        goto startup_failed;
    }

    ret = engine->playback_start_result;
    if (ret < 0)
    {
        LOG_ERR("Playback startup failed: %d", ret);
        goto startup_failed;
    }

    ret = (int)atomic_get(&engine->worker_error);
    if (ret < 0)
    {
        LOG_ERR("Worker startup failed: %d", ret);
        goto startup_failed;
    }

    if (!atomic_get(&engine->run_requested))
    {
        ret = -ECANCELED;
        goto startup_failed;
    }
    ret = audio_ctl_enable(&engine->ctl);
    if(ret < 0)
    {
        LOG_ERR("Failed to enable audio control: %d", ret);

        audio_engine_stop(engine);

        engine->state = ENGINE_ERROR;
        return ret;
    }

    engine->state = ENGINE_RUNNING;
    LOG_INF("Audio engine started successfully");

    return 0;

startup_failed:

    stop_ret = audio_engine_stop(engine);
    if (stop_ret < 0)
    {
        LOG_ERR("Startup cleanup failed: %d", stop_ret);
    }
    engine->state = ENGINE_ERROR;
    return ret;
}

int audio_engine_stop(audio_engine_t *engine)
{
    int ret;
    int worker_error;
    int cleanup_error = 0;

    if (engine == NULL)
    {
        LOG_ERR("Invalid engine pointer");
        return -EINVAL;
    }

    if (engine->state != ENGINE_RUNNING &&
        engine->state != ENGINE_STARTING)
    {
        LOG_ERR("Engine cannot be stopped in current state");
        return -EPERM;
    }
    ret = audio_ctl_disable(&engine->ctl);
    if(ret < 0)
    {
        LOG_ERR("Failed to disable audio control: %d", ret);
        return ret;
    }

    engine->state = ENGINE_STOPPING;

    LOG_INF("Stopping audio engine");

    atomic_clear(&engine->run_requested);

    ret = k_thread_join(
        &engine->reader_thread,
        K_MSEC(AUDIO_STOP_TIMEOUT_MS));

    if (ret < 0)
    {
        LOG_ERR("Reader thread join failed: %d", ret);
        cleanup_error = ret;
    }

    ret = k_thread_join(
        &engine->mixer_thread,
        K_MSEC(AUDIO_STOP_TIMEOUT_MS));

    if (ret < 0)
    {
        LOG_ERR("Mixer thread join failed: %d", ret);

        if (cleanup_error == 0)
        {
            cleanup_error = ret;
        }
    }

    ret = k_thread_join(
        &engine->playback_thread,
        K_MSEC(AUDIO_STOP_TIMEOUT_MS));

    if (ret < 0)
    {
        LOG_ERR("Playback thread join failed: %d", ret);

        if (cleanup_error == 0)
        {
            cleanup_error = ret;
        }
    }

    if (cleanup_error < 0)
    {
        engine->state = ENGINE_ERROR;

        return cleanup_error;
    }

    ret = audio_ctl_purge(&engine->ctl);
    if(ret < 0)
    {
        LOG_ERR("Failed to purge audio control: %d", ret);
        engine->state = ENGINE_ERROR;
        return ret;
    }

    for (int i = 0; i < AUDIO_MAX_STREAMS; i++)
    {
        audio_engine_drain_buffer(
            &engine->input_buffer[i]);
    }

    audio_engine_drain_buffer(&engine->output_buffer);

    for (int i = 0; i < AUDIO_MAX_STREAMS; i++)
    {
        if (engine->stream[i].state == STREAM_PLAYING ||
            engine->stream[i].state == STREAM_PAUSED)
        {
            ret = audio_stream_stop(&engine->stream[i]);
            if (ret < 0 && cleanup_error == 0)
            {
                cleanup_error = ret;
            }
        }

        ret = audio_engine_source_reset(engine, i);
        if (ret < 0 && cleanup_error == 0)
        {
            cleanup_error = ret;
        }
    }

    for (int i = 0; i < AUDIO_MAX_STREAMS; i++)
    {
        if (k_mem_slab_num_free_get(
                &engine->input_buffer[i].audio_slab)
            != AUDIO_INPUT_BLOCKS)
        {
            LOG_ERR("Stream %d buffer recovery failed", i);

            if (cleanup_error == 0)
            {
                cleanup_error = -EIO;
            }
        }
    }

    if (k_mem_slab_num_free_get(&engine->output_buffer.audio_slab) != AUDIO_OUTPUT_BLOCKS)
    {
        LOG_ERR("Output buffer recovery failed");
        if (cleanup_error == 0)
        {
            cleanup_error = -EIO;
        }
    }

    if (engine->backend.state != BACKEND_READY)
    {
        LOG_ERR("Backend did not return to READY state");
        if (cleanup_error == 0)
        {
            cleanup_error = -EIO;
        }
    }

    worker_error = (int)atomic_get(&engine->worker_error);
    if (cleanup_error < 0)
    {
        engine->state = ENGINE_ERROR;
        return cleanup_error;
    }
    if (worker_error < 0)
    {
        engine->state = ENGINE_ERROR;
        return worker_error;
    }
    engine->state = ENGINE_STOPPED;
    LOG_INF("Audio engine stopped successfully");
    return 0;
}

int audio_engine_set_master_gain(audio_engine_t *engine, float gain, uint32_t ramp_frames)
{
    if(engine == NULL || !(gain >= 0.0f && gain <= 1.0f))
    {
        return -EINVAL;
    }

    if(engine->state != ENGINE_STOPPED)
    {
        return -EPERM;
    }

    audio_gain_set_target(&engine->master_gain, gain, ramp_frames);
    return 0;
}
