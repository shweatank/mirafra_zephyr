#ifndef AUDIO_TONE_H
#define AUDIO_TONE_H

#include <stdint.h>

typedef struct
{
    float amplitude;
    uint16_t freq;
    uint32_t sampling_rate;
    float current_phase;
    float phase_increment;

    uint32_t active_samples;
    uint32_t period_samples;
    uint32_t sample_position;

} tone_source_t;

int audio_tone_init(tone_source_t *tone, uint16_t frequency, uint32_t sampling_rate, float amplitude);

int audio_tone_generate(tone_source_t *tone, int16_t *output, uint16_t no_of_samples);

int audio_tone_set_periodic(tone_source_t *tone, uint32_t active_ms, uint32_t period_ms);

int audio_tone_reset(tone_source_t *tone);

#endif