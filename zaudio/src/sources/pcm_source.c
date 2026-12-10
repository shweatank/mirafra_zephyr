#include <zaudio/audio_pcm_source.h>
#include <zephyr/logging/log.h>
#include <errno.h>
#include <string.h>

LOG_MODULE_REGISTER(pcm_source, LOG_LEVEL_DBG);

int audio_pcm_source_init(pcm_source_t *source, const int16_t *samples, uint32_t sample_count, bool loop)
{
    if(source == NULL || samples == NULL)
    {
        LOG_ERR("Invalid PCM source or sample pointer");
        return -EINVAL;
    }

    if(sample_count == 0U)
    {
        LOG_ERR("Invalid PCM sample count");
        return -EINVAL;
    }

    source->samples = samples;
    source->sample_count = sample_count;
    source->position = 0U;
    source->loop = loop;

    LOG_INF("PCM source initialized: %u samples, loop: %d",
            sample_count, loop);

    return 0;
}

int audio_pcm_source_read(pcm_source_t *source, int16_t *output, uint16_t sample_count)
{
    uint32_t remaining;
    uint32_t samples_to_copy;
    uint32_t samples_written = 0U;

    if(source == NULL || output == NULL)
    {
        return -EINVAL;
    }

    if(source->samples == NULL ||
       source->sample_count == 0U ||
       source->position > source->sample_count)
    {
        return -EINVAL;
    }

    while(samples_written < sample_count)
    {
        if(source->position == source->sample_count)
        {
            if(source->loop)
            {
                source->position = 0U;
            }
            else
            {
                memset(&output[samples_written], 0,
                       (sample_count - samples_written) *
                       sizeof(int16_t));

                return 0;
            }
        }

        remaining = source->sample_count - source->position;

        samples_to_copy = sample_count - samples_written;

        if(samples_to_copy > remaining)
        {
            samples_to_copy = remaining;
        }

        memcpy(&output[samples_written],
               &source->samples[source->position],
               samples_to_copy * sizeof(int16_t));

        source->position += samples_to_copy;
        samples_written += samples_to_copy;
    }

    return 0;
}

int audio_pcm_source_reset(pcm_source_t *source)
{
    if(source == NULL)
    {
        return -EINVAL;
    }

    if(source->samples == NULL || source->sample_count == 0U)
    {
        return -EINVAL;
    }

    source->position = 0U;

    LOG_DBG("PCM source reset successfully");

    return 0;
}