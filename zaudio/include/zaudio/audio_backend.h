#ifndef AUDIO_BACKEND_H
#define AUDIO_BACKEND_H

#include <stdint.h>
#include <stddef.h>

#include <zaudio/audio_pcm.h>
#include <zaudio/audio_buffer.h>

typedef struct audio_backend audio_backend_t;

typedef enum {
    BACKEND_UNINITIALIZED = 0,
    BACKEND_READY,
    BACKEND_RUNNING,
    BACKEND_ERROR
} audio_backend_state_t;

typedef struct {
    int (*init)(audio_backend_t *backend);
    int (*start)(audio_backend_t *backend);
    int (*write)(audio_backend_t *backend, int16_t *block, size_t bytes);
    int (*stop)(audio_backend_t *backend);
} audio_backend_ops_t;

struct audio_backend {
    const audio_backend_ops_t *ops;
    const pcm_config_t *pcm;
    audio_buffer_t *buffer;
    void *data;
    audio_backend_state_t state;
};

int audio_backend_init(audio_backend_t *backend);
int audio_backend_start(audio_backend_t *backend);
int audio_backend_write(audio_backend_t *backend, int16_t *block, size_t bytes);
int audio_backend_stop(audio_backend_t *backend);

#endif