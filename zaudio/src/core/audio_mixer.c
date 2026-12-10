#include <zaudio/audio_mixer.h>

void audio_mix_s16(const int16_t *const *audio_streams, uint8_t stream_count, int16_t *const outstream, uint16_t sample_count, const float *const stream_gain, float master_gain)
{ 
    for(uint16_t i = 0; i < sample_count; i++)
    {
        float result = 0.0f;
        for(uint8_t j = 0; j < stream_count; j++)
        {
            result += (audio_streams[j][i] * stream_gain[j]);
        }
        result *= master_gain;

        if(result > INT16_MAX)
            result = INT16_MAX;
        else if(result < INT16_MIN)
            result = INT16_MIN;
         
        outstream[i] = (int16_t)result;
    }
}

void audio_gain_init(struct audio_gain_state *state, float initial_gain)
{
    state->current_gain = initial_gain;
    state->gain_step = 0.0f;
    state->target_gain = initial_gain;
    state->remaining_frames = 0;
}

void audio_gain_set_target(struct audio_gain_state *state, float target_gain, uint32_t ramp_frames)
{
    state->target_gain = target_gain;
    state->remaining_frames = ramp_frames;
    if(ramp_frames == 0)
    {
       state->current_gain = state->target_gain;
       state->gain_step = 0.0f;
       return;
    }
    state->gain_step = (target_gain - state->current_gain) / state->remaining_frames;
}

float audio_gain_advance(struct audio_gain_state *state)
{
    if(state->remaining_frames > 0)
    {
        state->current_gain += state->gain_step;
        state->remaining_frames--;
        if(state->remaining_frames == 0)
        {
           state->current_gain = state->target_gain;
        } 
    }
     
    return state->current_gain;
}

uint32_t audio_mix_s16_gain_ramp(const int16_t *const *audio_streams, uint8_t stream_count,
                   int16_t *const outstream, uint16_t sample_count, 
                   struct audio_gain_state *const *stream_gain, struct audio_gain_state *master_gain)
{
    uint32_t clipped_samples = 0U;

    for(uint16_t i = 0; i < sample_count; i++)
    {
        float result = 0.0f;
        for(uint8_t j = 0; j < stream_count; j++)
        {
            result += audio_streams[j][i] * audio_gain_advance(stream_gain[j]);
        }

        result *= audio_gain_advance(master_gain);
        if(result > INT16_MAX)
        {
            result = INT16_MAX;
            clipped_samples++;
        }
        else if(result < INT16_MIN)
        {
            result = INT16_MIN;
            clipped_samples++;
        }

        outstream[i] = (int16_t)result;
    }

    return clipped_samples;
}
