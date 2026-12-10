#ifndef AUDIO_PCM_SOURCE_H
#define AUDIO_PCM_SOURCE_H

#include <stdint.h>
#include <stdbool.h>

typedef struct
{
    const int16_t *samples;
    uint32_t sample_count;
    uint32_t position;
    bool loop;

} pcm_source_t;

int audio_pcm_source_init(pcm_source_t *source,
                          const int16_t *samples,
                          uint32_t sample_count,
                          bool loop);

int audio_pcm_source_read(pcm_source_t *source,
                          int16_t *output,
                          uint16_t sample_count);

int audio_pcm_source_reset(pcm_source_t *source);

#endif