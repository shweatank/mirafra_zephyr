#ifndef AUDIO_BUFFER_H
#define AUDIO_BUFFER_H

#include <stdint.h>
#include <zephyr/kernel.h>

#define AUDIO_BLOCK_SAMPLES  480U
#define AUDIO_BLOCK_BYTES    (AUDIO_BLOCK_SAMPLES * sizeof(int16_t))
#define AUDIO_INPUT_BLOCKS   2U

typedef struct {
  struct k_mem_slab audio_slab;
  char __aligned(8) my_slab_buffer[AUDIO_BLOCK_BYTES * AUDIO_INPUT_BLOCKS];

  struct k_msgq audio_msgq;
  char msgq_buffer[AUDIO_INPUT_BLOCKS * sizeof(int16_t *)];

} input_buffer_t;

int audio_buffer_init(input_buffer_t *buffer);
int audio_buffer_acquire_free_block(input_buffer_t *buffer, int16_t **block, k_timeout_t timeout);
int audio_buffer_acquire_ready_block(input_buffer_t *buffer, int16_t **block, k_timeout_t timeout);
int audio_buffer_publish_filled_block(input_buffer_t *buffer, int16_t *block);
int audio_buffer_release_block(input_buffer_t *buffer, int16_t *block);

#endif