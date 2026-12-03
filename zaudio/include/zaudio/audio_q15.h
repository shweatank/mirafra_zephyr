#ifndef AUDIO_Q15_H
#define AUDIO_Q15_H

#include <stdint.h>

// Fixed point gain approach

#define AUDIO_Q15_FRAC_BITS  15U
#define AUDIO_Q15_SCALE      32768U
#define AUDIO_Q15_UNITY      32768U
#define AUDIO_Q15_ZERO       0U

typedef uint16_t audio_gain_q15_t;

audio_gain_q15_t audio_gain_to_q15(float gain);

audio_gain_q15_t audio_gain_percent_to_q15(uint8_t percent);

void audio_mix_s16_q15(const int16_t *const *audio_streams, uint8_t stream_count, int16_t *const outstream,
                    uint16_t sample_count, const audio_gain_q15_t *const stream_gain, audio_gain_q15_t master_gain
);

#endif