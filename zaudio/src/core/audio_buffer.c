#include <errno.h>
#include <zaudio/audio_buffer.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(audio_buffer, LOG_LEVEL_DBG);


int audio_buffer_init(audio_buffer_t *buffer, void *slab_storage, size_t block_size, uint32_t block_count, void *queue_storage)
{
    if (buffer == NULL || slab_storage == NULL || queue_storage == NULL)
    {
        LOG_ERR("Invalid buffer or storage pointer");
        return -EINVAL;
    }

    if (block_size < sizeof(void *) || block_count == 0U)
    {
        LOG_ERR("Invalid block size or block count");
        return -EINVAL;
    }

    if ((uintptr_t)slab_storage % AUDIO_BUFFER_ALIGNMENT != 0U)
    {
        LOG_ERR("Slab storage is not aligned");
        return -EINVAL;
    }

    if (block_size % AUDIO_BUFFER_ALIGNMENT != 0U)
    {
        LOG_ERR("Block size is not aligned");
        return -EINVAL;
    }

    int ret;

    ret = k_mem_slab_init(&buffer->audio_slab, slab_storage, block_size, block_count);

    if (ret < 0)
    {
        LOG_ERR("Memory slab initialization failed: %d", ret);
        return ret;
    }

    k_msgq_init(&buffer->audio_msgq, queue_storage, sizeof(int16_t *), block_count);

    buffer->block_size = block_size;
    buffer->block_count = block_count;

    LOG_INF("Audio buffer initialized: %zu bytes x %u blocks",
            block_size, block_count);

    return 0;
}


int audio_buffer_acquire_free_block(audio_buffer_t *buffer, int16_t **block, k_timeout_t timeout)
{
    if (buffer == NULL || block == NULL)
    {
        LOG_ERR("Invalid buffer or block pointer");
        return -EINVAL;
    }

    void *mem = NULL;

    int ret = k_mem_slab_alloc(&buffer->audio_slab, &mem, timeout);

    if (ret < 0)
    {
        return ret;
    }

    *block = mem;

    return 0;
}


int audio_buffer_acquire_ready_block(audio_buffer_t *buffer, int16_t **block, k_timeout_t timeout)
{
    if (buffer == NULL || block == NULL)
    {
        LOG_ERR("Invalid buffer or block pointer");
        return -EINVAL;
    }

    int ret = k_msgq_get(&buffer->audio_msgq, block, timeout);

    if (ret < 0)
    {
        return ret;
    }

    return 0;
}


int audio_buffer_publish_filled_block(audio_buffer_t *buffer, int16_t *block)
{
    if (buffer == NULL || block == NULL)
    {
        LOG_ERR("Invalid buffer or block pointer");
        return -EINVAL;
    }

    int ret = k_msgq_put(&buffer->audio_msgq, &block, K_NO_WAIT);

    if (ret < 0)
    {
        return ret;
    }

    return 0;
}


int audio_buffer_release_block(audio_buffer_t *buffer, int16_t *block)
{
    if (buffer == NULL || block == NULL)
    {
        LOG_ERR("Invalid buffer or block pointer");
        return -EINVAL;
    }

    k_mem_slab_free(&buffer->audio_slab, block);

    return 0;
}