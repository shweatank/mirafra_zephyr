#ifndef I2S_BACKEND_H
#define I2S_BACKEND_H

#include <stdbool.h>

#include <zephyr/device.h>
#include <zephyr/drivers/i2s.h>
#include <zephyr/audio/codec.h>

#include <zaudio/audio_backend.h>

#define AUDIO_I2S_WORD_SIZE          16U
#define AUDIO_I2S_TIMEOUT_MS         20U
#define AUDIO_CODEC_INITIAL_VOLUME  75

typedef struct
{
    const struct device *i2s_dev;
    const struct device *codec_dev;

    bool initialized;

} i2s_backend_data_t;

int i2s_backend_bind(audio_backend_t *backend, i2s_backend_data_t *data, const pcm_config_t *pcm, audio_buffer_t *buffer);

#endif