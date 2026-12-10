#ifndef AUDIO_ENGINE_INTERNAL_H
#define AUDIO_ENGINE_INTERNAL_H

#include <zaudio/audio_engine.h>

int audio_engine_source_init(audio_engine_t *engine, uint8_t stream_id);
int audio_engine_source_read(audio_engine_t *engine, uint8_t stream_id, int16_t *output, uint16_t sample_count);
int audio_engine_source_reset(audio_engine_t *engine, uint8_t stream_id);
void audio_engine_report_error(audio_engine_t *engine, int error);
void audio_reader_thread(void *p1, void *p2, void *p3);
void audio_mixer_thread(void *p1, void *p2, void *p3);
void audio_playback_thread(void *p1, void *p2, void *p3);

#endif
