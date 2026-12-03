#ifndef AUDIO_PCM_H
#define AUDIO_PCM_H

#include <stdint.h>

typedef struct
{
    uint32_t rate;
    uint16_t period_size;   
    uint8_t channels;
    uint8_t period_count;
} pcm_config_t;

uint32_t audio_pcm_period_bytes(const pcm_config_t *config);

uint32_t audio_pcm_buffer_bytes(const pcm_config_t *config);

void audio_pcm_mono_to_stereo(const int16_t *input, int16_t *output, uint16_t frame_count);

#endif