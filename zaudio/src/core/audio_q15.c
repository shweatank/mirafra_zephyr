#include <include/zaudio/audio_q15.h>

// Fixed-point approach
audio_gain_q15_t audio_gain_to_q15(float gain)
{
    if (!(gain > 0.0f))
        return AUDIO_Q15_ZERO;

    if (gain >= 1.0f)
        return AUDIO_Q15_UNITY;

    return (audio_gain_q15_t)(gain * AUDIO_Q15_SCALE + 0.5f);
}

audio_gain_q15_t audio_gain_percent_to_q15(uint8_t percent)
{
    if (percent >= 100)
        return AUDIO_Q15_UNITY;

    return (audio_gain_q15_t)
           (((uint32_t)percent * AUDIO_Q15_SCALE + 50U) / 100U);
}

void audio_mix_s16_q15(const int16_t *const *audio_streams, uint8_t stream_count, int16_t *const outstream,
                    uint16_t sample_count, const audio_gain_q15_t *const stream_gain, audio_gain_q15_t master_gain)
{
    for (uint16_t i = 0; i < sample_count; i++)
    {
        int64_t result = 0;
        for (uint8_t j = 0; j < stream_count; j++)
        {
            result += (int32_t)audio_streams[j][i] *
                      (int32_t)stream_gain[j];
        }
        result *= master_gain;
        result /= (INT64_C(1) << (2U * AUDIO_Q15_FRAC_BITS));

        if (result > INT16_MAX)
            result = INT16_MAX;
        else if (result < INT16_MIN)
            result = INT16_MIN;

        outstream[i] = (int16_t)result;
    }
}

