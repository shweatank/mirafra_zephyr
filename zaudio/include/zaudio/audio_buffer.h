#ifndef AUDIO_BUFFER_H
#define AUDIO_BUFFER_H

#include <stdint.h>
#include <stddef.h>
#include <zephyr/kernel.h>

// Common audio period configuration 
#define AUDIO_BLOCK_SAMPLES      480U
#define AUDIO_BUFFER_ALIGNMENT   8U

// Mono input buffer configuration
#define AUDIO_INPUT_BLOCK_BYTES  (AUDIO_BLOCK_SAMPLES * sizeof(int16_t))
#define AUDIO_INPUT_BLOCKS       2U

// Stereo output buffer configuration 
#define AUDIO_OUTPUT_BLOCK_BYTES (AUDIO_BLOCK_SAMPLES * 2U * sizeof(int16_t))
#define AUDIO_OUTPUT_BLOCKS      3U

// Backing storage requirements 
#define AUDIO_INPUT_STORAGE_BYTES (AUDIO_INPUT_BLOCK_BYTES * AUDIO_INPUT_BLOCKS)
#define AUDIO_OUTPUT_STORAGE_BYTES (AUDIO_OUTPUT_BLOCK_BYTES * AUDIO_OUTPUT_BLOCKS)
#define AUDIO_INPUT_QUEUE_BYTES  (AUDIO_INPUT_BLOCKS * sizeof(int16_t *))
#define AUDIO_OUTPUT_QUEUE_BYTES  (AUDIO_OUTPUT_BLOCKS * sizeof(int16_t *))


typedef struct {
    struct k_mem_slab audio_slab;
    struct k_msgq audio_msgq;

    size_t block_size;
    uint32_t block_count;

} audio_buffer_t;


int audio_buffer_init(audio_buffer_t *buffer, void *slab_storage, size_t block_size, uint32_t block_count, void *queue_storage);

int audio_buffer_acquire_free_block(audio_buffer_t *buffer, int16_t **block, k_timeout_t timeout);

int audio_buffer_acquire_ready_block(audio_buffer_t *buffer, int16_t **block, k_timeout_t timeout);

int audio_buffer_publish_filled_block(audio_buffer_t *buffer, int16_t *block);

int audio_buffer_release_block(audio_buffer_t *buffer, int16_t *block);

#endif