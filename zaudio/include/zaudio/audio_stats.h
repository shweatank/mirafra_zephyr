#ifndef AUDIO_STATS_H
#define AUDIO_STATS_H

#include <stdint.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/atomic.h>

typedef struct
{
    uint32_t count;
    uint32_t min_cycles;
    uint32_t max_cycles;
    uint64_t total_cycles;

} audio_profile_t;

typedef struct
{
    struct k_spinlock lock;

    atomic_t input_blocks[3];
    atomic_t mixed_blocks;
    atomic_t submitted_blocks;

    atomic_t clipped_samples;
    atomic_t backend_errors;

    atomic_t reader_timeouts;
    atomic_t mixer_timeouts;
    atomic_t playback_timeouts;

    audio_profile_t reader_profile;
    audio_profile_t mixer_profile;
    audio_profile_t playback_profile;

} audio_stats_t;

void audio_stats_init(audio_stats_t *stats);

void audio_stats_record(audio_stats_t *stats,
                        audio_profile_t *profile,
                        uint32_t cycles);

void audio_stats_snapshot(audio_stats_t *stats,
                          const audio_profile_t *profile,
                          audio_profile_t *snapshot);

uint64_t audio_stats_average_us(const audio_profile_t *profile);

uint64_t audio_stats_max_us(const audio_profile_t *profile);

uint64_t audio_stats_min_us(const audio_profile_t *profile);

#endif