#ifndef SIMULATED_BACKEND_H
#define SIMULATED_BACKEND_H

#include <stdint.h>
#include <stdbool.h>

#include <zephyr/kernel.h>
#include <zephyr/sys/atomic.h>

#include <zaudio/audio_backend.h>

#define SIM_BACKEND_STACK_SIZE     1024U
#define SIM_BACKEND_PRIORITY       0
#define SIM_BACKEND_QUEUE_DEPTH    AUDIO_OUTPUT_BLOCKS

typedef struct {
    uint64_t blocks_played;
    uint64_t frames_played;
    uint64_t bytes_played;

    uint32_t underrun_count;
    uint32_t blocks_dropped;

} simulated_backend_stats_t;


typedef struct {
    struct k_msgq tx_queue;

    char tx_queue_storage[
        SIM_BACKEND_QUEUE_DEPTH * sizeof(int16_t *)
    ];

    struct k_thread worker_thread;

    K_KERNEL_STACK_MEMBER(worker_stack,
                          SIM_BACKEND_STACK_SIZE);

    struct k_sem start_sem;
    struct k_sem stop_sem;

    atomic_t running;

    bool initialized;

    uint32_t period_us;

    simulated_backend_stats_t stats;

} simulated_backend_data_t;


int simulated_backend_bind(
    audio_backend_t *backend,
    simulated_backend_data_t *data,
    const pcm_config_t *pcm,
    audio_buffer_t *buffer);


int simulated_backend_get_stats(
    const audio_backend_t *backend,
    simulated_backend_stats_t *stats);

#endif