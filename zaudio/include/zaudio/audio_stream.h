#ifndef AUDIO_STREAM_H
#define AUDIO_STREAM_H

#include <stdint.h>
#include <zaudio/audio_mixer.h>
#include <zaudio/audio_pcm.h>
#include <zaudio/audio_buffer.h>

#define MAX_STREAM_ID 3

typedef enum{
    STREAM_IDLE, STREAM_PLAYING, STREAM_PAUSED, STREAM_STOP
} stream_state_t;

typedef enum{
    SOURCE_TONE, SOURCE_PCM, SOURCE_WAV
} audio_source_t;

typedef struct {
    uint8_t stream_id;
    audio_source_t source;
    stream_state_t state;
    audio_gain_state_t gain;
    const pcm_config_t *pcm;
    input_buffer_t *buffer; 
} audio_stream_t;

int audio_stream_init(audio_stream_t *stream, uint8_t stream_id, audio_source_t source,
                     float gain, const pcm_config_t *pcm, input_buffer_t *buffer);
                     
int audio_stream_open(audio_stream_t *stream);
int audio_stream_close(audio_stream_t *stream);

int audio_stream_start(audio_stream_t *stream);
int audio_stream_stop(audio_stream_t *stream);

int audio_stream_pause(audio_stream_t *stream);
int audio_stream_resume(audio_stream_t *stream);

int audio_stream_set_gain(audio_stream_t *stream, float gain, uint32_t ramp_frames);

#endif