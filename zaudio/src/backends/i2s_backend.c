#include <zaudio/i2s_backend.h>

#include <zephyr/kernel.h>
#include <zephyr/devicetree.h>
#include <zephyr/logging/log.h>

#include <errno.h>

LOG_MODULE_REGISTER(i2s_backend, LOG_LEVEL_DBG);

#define I2S_NODE    DT_ALIAS(i2s_codec_tx)
#define CODEC_NODE  DT_NODELABEL(audio_codec)

static int i2s_backend_init(audio_backend_t *backend);
static int i2s_backend_start(audio_backend_t *backend);
static int i2s_backend_write(audio_backend_t *backend, int16_t *block, size_t bytes);
static int i2s_backend_stop(audio_backend_t *backend);

static const audio_backend_ops_t i2s_backend_ops =
{
    .init = i2s_backend_init,
    .start = i2s_backend_start,
    .write = i2s_backend_write,
    .stop = i2s_backend_stop
};

int i2s_backend_bind(audio_backend_t *backend, i2s_backend_data_t *data, const pcm_config_t *pcm, audio_buffer_t *buffer)
{
    if(backend == NULL || data == NULL || pcm == NULL || buffer == NULL)
    {
        LOG_ERR("Invalid backend binding parameters");
        return -EINVAL;
    }

    if(backend->state != BACKEND_UNINITIALIZED || data->initialized)
    {
        LOG_ERR("Backend already initialized");
        return -EPERM;
    }

    data->i2s_dev = DEVICE_DT_GET(I2S_NODE);
    data->codec_dev = DEVICE_DT_GET(CODEC_NODE);

    backend->ops = &i2s_backend_ops;
    backend->pcm = pcm;
    backend->buffer = buffer;
    backend->data = data;

    LOG_INF("I2S backend bound successfully");

    return 0;
}

static int i2s_backend_set_mute(i2s_backend_data_t *data, bool mute)
{
    audio_property_value_t value = {
        .mute = mute
    };
    int ret = audio_codec_set_property(data->codec_dev, AUDIO_PROPERTY_OUTPUT_MUTE, AUDIO_CHANNEL_HEADPHONE_LEFT, value);
    if(ret < 0)
    {
        LOG_ERR("Left headphone mute configuration failed: %d", ret);
        return ret;
    }

    ret = audio_codec_set_property(data->codec_dev, AUDIO_PROPERTY_OUTPUT_MUTE, AUDIO_CHANNEL_HEADPHONE_RIGHT, value);
    if(ret < 0)
    {
        LOG_ERR("Right headphone mute configuration failed: %d", ret);
        return ret;
    }

    return audio_codec_apply_properties(data->codec_dev);
}

static int i2s_backend_set_volume(i2s_backend_data_t *data, int volume)
{
    if(volume < 0 || volume > 100)
    {
        return -EINVAL;
    }

    audio_property_value_t value = {
        .vol = volume
    };

    int ret = audio_codec_set_property(data->codec_dev, AUDIO_PROPERTY_OUTPUT_VOLUME, AUDIO_CHANNEL_HEADPHONE_LEFT, value);

    if(ret < 0)
    {
        LOG_ERR("Left headphone volume configuration failed: %d", ret);
        return ret;
    }

    ret = audio_codec_set_property(data->codec_dev, AUDIO_PROPERTY_OUTPUT_VOLUME, AUDIO_CHANNEL_HEADPHONE_RIGHT, value);

    if(ret < 0)
    {
        LOG_ERR("Right headphone volume configuration failed: %d", ret);
        return ret;
    }

    return audio_codec_apply_properties(data->codec_dev);
}

static int i2s_backend_init(audio_backend_t *backend)
{
    i2s_backend_data_t *data = backend->data;

    if(data == NULL)
    {
        LOG_ERR("Invalid I2S backend data");
        return -EINVAL;
    }

    if(data->initialized)
    {
        LOG_ERR("I2S backend already initialized");
        return -EPERM;
    }

    if(!device_is_ready(data->i2s_dev))
    {
        LOG_ERR("I2S device is not ready");
        return -ENODEV;
    }

    if(!device_is_ready(data->codec_dev))
    {
        LOG_ERR("Audio codec is not ready");
        return -ENODEV;
    }

    if(backend->pcm->channels != 2U)
    {
        LOG_ERR("Only stereo PCM is supported");
        return -EINVAL;
    }

    if(backend->pcm->rate != 48000U)
    {
        LOG_ERR("Unsupported PCM sample rate");
        return -EINVAL;
    }

    LOG_INF("I2S device: %s", data->i2s_dev->name);
    LOG_INF("Codec device: %s", data->codec_dev->name);

    struct i2s_config config = {
        .word_size = AUDIO_I2S_WORD_SIZE,
        .channels = backend->pcm->channels,
        .format = I2S_FMT_DATA_FORMAT_I2S,
        .options = I2S_OPT_BIT_CLK_CONTROLLER | I2S_OPT_FRAME_CLK_CONTROLLER,
        .frame_clk_freq = backend->pcm->rate,
        .mem_slab = &backend->buffer->audio_slab,
        .block_size = backend->buffer->block_size,
        .timeout = AUDIO_I2S_TIMEOUT_MS
    };

    struct audio_codec_cfg codec_config = {0};

    codec_config.dai_route = AUDIO_ROUTE_PLAYBACK;
    codec_config.dai_type = AUDIO_DAI_TYPE_I2S;
    codec_config.dai_cfg.i2s = config;
    codec_config.dai_cfg.i2s.options = I2S_OPT_BIT_CLK_TARGET | I2S_OPT_FRAME_CLK_TARGET;

    int ret = audio_codec_configure(data->codec_dev, &codec_config);

    if(ret < 0)
    {
        LOG_ERR("Audio codec configuration failed: %d", ret);
        return ret;
    }

    LOG_INF("Audio codec configured successfully");

    ret = i2s_backend_set_mute(data, true);
    if(ret < 0)
    {
        return ret;
    }

    ret = i2s_backend_set_volume(data, AUDIO_CODEC_INITIAL_VOLUME);
    if(ret < 0)
    {
        return ret;
    }

    k_msleep(1000);

    ret = i2s_configure(data->i2s_dev, I2S_DIR_TX, &config);

    if(ret < 0)
    {
        LOG_ERR("I2S TX configuration failed: %d", ret);
        return ret;
    }

    data->initialized = true;

    LOG_INF("I2S backend initialized successfully");
    LOG_INF("Sample rate: %u Hz", backend->pcm->rate);
    LOG_INF("Channels: %u", backend->pcm->channels);
    LOG_INF("Word size: %u bits", AUDIO_I2S_WORD_SIZE);
    LOG_INF("Block size: %u bytes", (unsigned int)backend->buffer->block_size);

    return 0;
}

static int i2s_backend_write(audio_backend_t *backend, int16_t *block, size_t bytes)
{
    i2s_backend_data_t *data = backend->data;

    if(data == NULL || block == NULL)
    {
        return -EINVAL;
    }

    if(!data->initialized)
    {
        return -EPERM;
    }

    if(bytes != backend->buffer->block_size)
    {
        LOG_ERR("Invalid I2S block size");
        return -EINVAL;
    }

    int ret = i2s_write(data->i2s_dev, block, bytes);

    if(ret < 0)
    {
        LOG_ERR("I2S write failed: %d", ret);
        return ret;
    }

    return 0;
}

static int i2s_backend_start(audio_backend_t *backend)
{
    i2s_backend_data_t *data = backend->data;

    if(data == NULL)
    {
        return -EINVAL;
    }

    if(!data->initialized)
    {
        return -EPERM;
    }

    int ret = i2s_backend_set_mute(data, false);
    if(ret < 0)
    {
        i2s_backend_set_mute(data, true);
        return ret;
    }

    ret = i2s_trigger(data->i2s_dev, I2S_DIR_TX, I2S_TRIGGER_START);

    if(ret < 0)
    {
        LOG_ERR("I2S start trigger failed: %d", ret);
        i2s_backend_set_mute(data, true);
        return ret;
    }

    LOG_INF("I2S DMA playback started");

    return 0;
}

static int i2s_backend_stop(audio_backend_t *backend)
{
    i2s_backend_data_t *data = backend->data;

    if(data == NULL)
    {
        return -EINVAL;
    }

    if(!data->initialized)
    {
        return -EPERM;
    }

    int mute_ret = i2s_backend_set_mute(data, true);

    int ret = i2s_trigger(data->i2s_dev, I2S_DIR_TX, I2S_TRIGGER_DROP);

    if(ret < 0)
    {
        LOG_ERR("I2S drop trigger failed: %d", ret);
        return ret;
    }

    if(mute_ret < 0)
    {
        LOG_ERR("Codec mute failed: %d", mute_ret);
        return mute_ret;
    }

    LOG_INF("I2S DMA playback stopped");

    return 0;
}