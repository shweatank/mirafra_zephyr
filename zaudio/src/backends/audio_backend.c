#include <zaudio/audio_backend.h>
#include <zephyr/logging/log.h>

#include <errno.h>

LOG_MODULE_REGISTER(audio_backend, LOG_LEVEL_DBG);

int audio_backend_init(audio_backend_t *backend)
{
    if(backend == NULL)
    {
        LOG_ERR("Invalid backend pointer");
        return -EINVAL;
    }
    if(backend->state != BACKEND_UNINITIALIZED)
    {
        LOG_ERR("Backend already initialized");
        return -EPERM;
    }
    if(backend->ops == NULL)
    {
        LOG_ERR("Backend operations not configured");
        return -EINVAL;
    }
    if(backend->ops->init == NULL || backend->ops->start == NULL || backend->ops->stop == NULL || backend->ops->write == NULL)
    {
        LOG_ERR("Required backend callback missing");
        return -ENOSYS;
    }
    if(backend->pcm == NULL)
    {
        LOG_ERR("Invalid PCM configuration");
        return -EINVAL;
    }
    if(backend->buffer == NULL)
    {
        LOG_ERR("Invalid output bufferr");
        return -EINVAL;
    }

    if (backend->pcm->rate == 0U ||
    backend->pcm->channels == 0U ||
    backend->pcm->period_size == 0U ||
    backend->pcm->period_count == 0U)
    {
        LOG_ERR("Invalid PCM parameters");
        return -EINVAL;
    }
    if (backend->pcm->period_count != backend->buffer->block_count)
    {
        LOG_ERR("PCM period count and buffer block count mismatch");
        return -EINVAL;
    }

    size_t period_bytes = audio_pcm_period_bytes(backend->pcm);
    if (period_bytes == 0U ||
        period_bytes != backend->buffer->block_size)
    {
        LOG_ERR("PCM period and buffer block size mismatch");
        return -EINVAL;
    }
    int ret = backend->ops->init(backend);
    if (ret < 0)
    {
        backend->state = BACKEND_ERROR;
        LOG_ERR("Backend initialization failed: %d", ret);
        return ret;
    } 
    backend->state = BACKEND_READY;  
    return 0;
}

int audio_backend_start(audio_backend_t *backend)
{
    if(backend == NULL)
    {
        LOG_ERR("Invalid backend pointer");
        return -EINVAL;
    }
    if (backend->state != BACKEND_READY)
    {
        LOG_ERR("Backend is not ready");
        return -EPERM;
    }
    int ret = backend->ops->start(backend);
    if (ret < 0)
    {
        LOG_ERR("Backend start failed: %d", ret);
        return ret;
    }
    backend->state = BACKEND_RUNNING;
    return 0;
}

int audio_backend_write(audio_backend_t *backend, int16_t *block, size_t bytes)
{
    if(backend == NULL)
    {
        LOG_ERR("Invalid backend pointer");
        return -EINVAL;
    }
    if(block == NULL)
    {
        LOG_ERR("Invalid block pointer");
        return -EINVAL;
    }
    if(backend->state != BACKEND_READY && backend->state != BACKEND_RUNNING)
    {
        LOG_ERR("Backend is not ready or running");
        return -EPERM;
    }
    if (bytes != backend->buffer->block_size)
    {
        LOG_ERR("Invalid playback block size: %zu", bytes);
        return -EINVAL;
    }
    return backend->ops->write(backend, block, bytes);
}

int audio_backend_stop(audio_backend_t *backend)
{
    if(backend == NULL)
    {
        LOG_ERR("Invalid backend pointer");
        return -EINVAL;
    }
    if (backend->state != BACKEND_READY && backend->state != BACKEND_RUNNING && backend->state != BACKEND_ERROR)
    {
        LOG_ERR("Invalid backend state for stop");
        return -EPERM;
    }
    int ret = backend->ops->stop(backend);
    if (ret < 0)
    {
        backend->state = BACKEND_ERROR;
        LOG_ERR("Backend stop failed: %d", ret);
        return ret;
    }
    backend->state = BACKEND_READY;
    return 0;
}