#include <zaudio/audio_engine.h>
#include <zephyr/logging/log.h>
#include <errno.h>

LOG_MODULE_REGISTER(audio_engine, LOG_LEVEL_DBG);

int audio_engine_init(audio_engine_t *engine)
{
    if(engine == NULL)
    {
        LOG_ERR("Stream pointer is NULL");
        return -EINVAL;
    }
    if (engine->state != ENGINE_UNINITIALIZED)
    {
        LOG_ERR("Engine already initialized or in error state");
        return -EPERM;
    }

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

    static const uint16_t frequencies[AUDIO_MAX_STREAMS] = { AUDIO_FREQUENCY_1, AUDIO_FREQUENCY_2, AUDIO_FREQUENCY_3 };
    
    static const float amplitudes[AUDIO_MAX_STREAMS] = { AUDIO_AMPLITUDE_1, AUDIO_AMPLITUDE_2, AUDIO_AMPLITUDE_3 };

    int ret;
    audio_gain_init(&engine->master_gain, 0.8f);

    for(int i = 0; i < AUDIO_MAX_STREAMS; i++)
    { 
        ret = audio_buffer_init(&engine->input_buffer[i], engine->input_slab_storage[i], AUDIO_INPUT_BLOCK_BYTES,
                                AUDIO_INPUT_BLOCKS, engine->input_queue_storage[i]);
        if (ret < 0)
        {
            LOG_ERR("Failed to initialize buffer %d: %d", i, ret);
            goto init_failed;
        }
        ret = audio_tone_init(&engine->tone[i], frequencies[i], AUDIO_SAMPLE_RATE, amplitudes[i]);
        if (ret < 0)
        {
            LOG_ERR("Failed to initialize tone %d: %d", i, ret);
            goto init_failed;
        }
        ret = audio_stream_init(&engine->stream[i], i, SOURCE_TONE, 0.5f, &engine->input_pcm, &engine->input_buffer[i]);
        if (ret < 0)
        {
            LOG_ERR("Failed to initialize stream %d: %d", i, ret);
            goto init_failed;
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
    
    engine->state = ENGINE_STOPPED;

    LOG_INF("Audio engine initialized successfully");

    return 0;

    init_failed:
    engine->state = ENGINE_ERROR;
    return ret;
}

int audio_engine_start(audio_engine_t *engine)
{
    return 0;
}

int audio_engine_stop(audio_engine_t *engine)
{
    return 0;
}

int audio_engine_pause(audio_engine_t *engine)
{
    return 0;
}

int audio_engine_resume(audio_engine_t *engine)
{
    return 0;
}

int audio_engine_set_master_gain(audio_engine_t *engine, float gain, uint32_t ramp_frames)
{
    return 0;
}
