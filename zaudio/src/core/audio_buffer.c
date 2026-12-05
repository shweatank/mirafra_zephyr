#include <errno.h>
#include <zaudio/audio_buffer.h>

#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(audio_buffer, LOG_LEVEL_DBG);

int audio_buffer_init(input_buffer_t *buffer)
{
    if(buffer == NULL)
    {
        LOG_ERR("Audio buffer pointer is NULL");
        return -EINVAL;
    }
    int ret;
    ret = k_mem_slab_init(&buffer->audio_slab, buffer->my_slab_buffer, AUDIO_BLOCK_BYTES, AUDIO_INPUT_BLOCKS);
    if(ret < 0)
    {
        LOG_ERR("Memory Slab initialization failed");
        return ret;
    }
    k_msgq_init(&buffer->audio_msgq, buffer->msgq_buffer, sizeof(int16_t *), AUDIO_INPUT_BLOCKS);
    LOG_INF("audio buffer initialized successfully");
    return 0;
}

int audio_buffer_acquire_free_block(input_buffer_t *buffer, int16_t **block, k_timeout_t timeout)
{
    if(buffer == NULL || block == NULL)
    {
        LOG_ERR("Invalid buffer or block pointer");
        return -EINVAL;
    }
    void *mem = NULL;
    int ret = k_mem_slab_alloc(&buffer->audio_slab, &mem, timeout);
    if(ret < 0)
    {
        return ret; 
    }
    *block = mem;
    return 0;
}

int audio_buffer_acquire_ready_block(input_buffer_t *buffer, int16_t **block, k_timeout_t timeout)
{
    if(buffer == NULL || block == NULL)
    {
        LOG_ERR("Invalid buffer or block pointer");
        return -EINVAL;
    }
    int ret = k_msgq_get(&buffer->audio_msgq, block, timeout);
    if(ret < 0)
    {
        return ret; 
    }
    return 0;
}

int audio_buffer_publish_filled_block(input_buffer_t *buffer, int16_t *block)
{
    if(buffer == NULL || block == NULL)
    {
        LOG_ERR("Invalid buffer or block pointer");
        return -EINVAL;
    }
    int ret = k_msgq_put(&buffer->audio_msgq, &block, K_NO_WAIT);
    if(ret < 0)
    {
        return ret; 
    }
    return 0;
}

int audio_buffer_release_block(input_buffer_t *buffer, int16_t *block)
{
    if(buffer == NULL || block == NULL)
    {
        LOG_ERR("Invalid buffer or block pointer");
        return -EINVAL;
    }
    k_mem_slab_free(&buffer->audio_slab, block);
    return 0;
}
