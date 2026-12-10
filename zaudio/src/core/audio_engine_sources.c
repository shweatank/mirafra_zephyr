#include "audio_engine_internal.h"
#include <zephyr/logging/log.h>
#include <errno.h>
#include <string.h>

#include <zaudio/audio_assets.h>

LOG_MODULE_DECLARE(audio_engine, LOG_LEVEL_DBG);

int audio_engine_source_init(audio_engine_t *engine, uint8_t stream_id)
{
    int ret;

    if(engine == NULL || stream_id >= AUDIO_MAX_STREAMS)
    {
        return -EINVAL;
    }

    switch(engine->stream[stream_id].source)
    {
        case SOURCE_TONE:
        {
            ret = audio_tone_init(&engine->tone[stream_id], AUDIO_NOTIFICATION_FREQ, AUDIO_SAMPLE_RATE, AUDIO_NOTIFICATION_AMPLITUDE);
            if(ret < 0)
            {
                break;
            }

            ret = audio_tone_set_periodic(&engine->tone[stream_id], AUDIO_NOTIFICATION_ACTIVE_MS, AUDIO_NOTIFICATION_PERIOD_MS);
            break;
        }

        case SOURCE_PCM:
        {
            if(stream_id == 0U)
            {
                ret = audio_pcm_source_init(&engine->pcm_source[stream_id], music_pcm, music_pcm_count, true);
            }
            else if(stream_id == 1U)
            {
                ret = audio_pcm_source_init(&engine->pcm_source[stream_id], voice_pcm, voice_pcm_count, true);
            }
            else
            {
                ret = -EINVAL;
            }

            break;
        }

        default:
        {
            ret = -EINVAL;
            break;
        }
    }

    if(ret < 0)
    {
        LOG_ERR("Stream %u source initialization failed: %d", stream_id, ret);
        return ret;
    }

    return 0;
}

int audio_engine_source_read(audio_engine_t *engine, uint8_t stream_id, int16_t *output, uint16_t sample_count)
{
    if(engine == NULL || output == NULL || stream_id >= AUDIO_MAX_STREAMS)
    {
        return -EINVAL;
    }

    switch(engine->stream[stream_id].source)
    {
        case SOURCE_TONE:
        {
            return audio_tone_generate(&engine->tone[stream_id], output, sample_count);
        }

        case SOURCE_PCM:
        {
            return audio_pcm_source_read(&engine->pcm_source[stream_id], output, sample_count);
        }

        default:
        {
            return -EINVAL;
        }
    }
}

int audio_engine_source_reset(audio_engine_t *engine, uint8_t stream_id)
{
    if(engine == NULL || stream_id >= AUDIO_MAX_STREAMS)
    {
        return -EINVAL;
    }

    switch(engine->stream[stream_id].source)
    {
        case SOURCE_TONE:
        {
            return audio_tone_reset(&engine->tone[stream_id]);
        }

        case SOURCE_PCM:
        {
            return audio_pcm_source_reset(&engine->pcm_source[stream_id]);
        }

        default:
        {
            return -EINVAL;
        }
    }
}
