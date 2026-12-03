#include <zaudio/audio_pcm.h>

uint32_t audio_pcm_period_bytes(const pcm_config_t *config)
{
    return (uint32_t)config->period_size * config->channels * sizeof(int16_t);
}

uint32_t audio_pcm_buffer_bytes(const pcm_config_t *config)
{
    return audio_pcm_period_bytes(config) * config->period_count;
}

void audio_pcm_mono_to_stereo(const int16_t *input, int16_t *output, uint16_t frame_count)
{
    for (uint32_t i = 0; i < frame_count; i++)
    {
        output[2 * i]     = input[i];
        output[2 * i + 1] = input[i];
    }
}