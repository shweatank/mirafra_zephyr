#include <zaudio/audio_tone.h>
#include <zephyr/logging/log.h>
#include <errno.h>
#include <stddef.h>
#include <math.h>

#define AUDIO_PI      3.14159265358979323846f
#define AUDIO_TWO_PI  (2.0f * AUDIO_PI)

LOG_MODULE_REGISTER(audio_tone, LOG_LEVEL_DBG);

int audio_tone_init(tone_source_t *tone, uint16_t frequency, uint32_t sampling_rate, float amplitude)
{
    if(tone == NULL)
    {
        LOG_ERR("Source tone pointer is NULL");
        return -EINVAL;
    }

    if (frequency == 0U || sampling_rate == 0U)
    {
        return -EINVAL;
    }

    if (sampling_rate <= (2U * frequency))
    {
        LOG_ERR("Frequency must be below Nyquist limit");
        return -EINVAL;
    }

    if (!(amplitude >= 0.0f && amplitude <= 1.0f))
    {
        LOG_ERR("Invalid tone amplitude");
        return -EINVAL;
    }

    tone->freq = frequency;
    tone->amplitude = amplitude;
    tone->sampling_rate = sampling_rate;
    tone->current_phase = 0.0f;
    tone->phase_increment = ( AUDIO_TWO_PI * frequency ) / sampling_rate;

    return 0;
}

int audio_tone_generate(tone_source_t *tone, int16_t *output, uint16_t no_of_samples)
{
    if(tone == NULL || output == NULL)
    {
        LOG_ERR("Source tone pointer is NULL");
        return -EINVAL;
    }
    for(int i = 0; i < no_of_samples; i++)
    {
        float res = tone->amplitude * sinf(tone->current_phase) * INT16_MAX;
        output[i] = (int16_t)res;
        tone->current_phase += tone->phase_increment;
        if(tone->current_phase >= (AUDIO_TWO_PI))
        {
            tone->current_phase -= (AUDIO_TWO_PI);
        } 
    }
    return 0;
}

int audio_tone_reset(tone_source_t *tone)
{
    if(tone == NULL)
    {
        LOG_ERR("Source tone pointer is NULL");
        return -EINVAL;
    }
    tone->current_phase = 0.0;
    return 0;
}