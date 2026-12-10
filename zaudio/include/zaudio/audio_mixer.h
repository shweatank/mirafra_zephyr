#ifndef AUDIO_MIXING_H
#define AUDIO_MIXING_H

#include <stdint.h>

typedef struct audio_gain_state {
    float current_gain;
    float target_gain;
    float gain_step;
    uint32_t remaining_frames;
} audio_gain_state_t;

// Floating point gain approach
void audio_mix_s16(const int16_t *const *audio_streams, uint8_t stream_count, int16_t *const outstream, 
                    uint16_t sample_count, const float *const stream_gain, float master_gain);

void audio_gain_init(struct audio_gain_state *state, float initial_gain);

void audio_gain_set_target(struct audio_gain_state *state, float target_gain, uint32_t ramp_frames);

float audio_gain_advance(struct audio_gain_state *state);

uint32_t audio_mix_s16_gain_ramp(const int16_t *const *audio_streams, uint8_t stream_count,
                   int16_t *const outstream, uint16_t sample_count, 
                   struct audio_gain_state *const *stream_gain, struct audio_gain_state *master_gain);

#endif