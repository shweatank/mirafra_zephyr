#include <zaudio/audio_stats.h>
#include <string.h>

void audio_stats_init(audio_stats_t *stats)
{
    memset(stats, 0, sizeof(*stats));
}

void audio_stats_record(audio_stats_t *stats, audio_profile_t *profile, uint32_t cycles)
{
    k_spinlock_key_t key = k_spin_lock(&stats->lock);

    if(profile->count == 0U ||
       cycles < profile->min_cycles)
    {
        profile->min_cycles = cycles;
    }

    if(cycles > profile->max_cycles)
    {
        profile->max_cycles = cycles;
    }

    profile->total_cycles += cycles;
    profile->count++;

    k_spin_unlock(&stats->lock, key);
}

void audio_stats_snapshot(audio_stats_t *stats, const audio_profile_t *profile, audio_profile_t *snapshot)
{
    k_spinlock_key_t key = k_spin_lock(&stats->lock);

    *snapshot = *profile;

    k_spin_unlock(&stats->lock, key);
}

uint64_t audio_stats_average_us(const audio_profile_t *profile)
{
    if(profile->count == 0U)
    {
        return 0U;
    }

    uint64_t average_cycles =
        profile->total_cycles / profile->count;

    return k_cyc_to_us_floor64(average_cycles);
}

uint64_t audio_stats_max_us(const audio_profile_t *profile)
{
    return k_cyc_to_us_floor64(profile->max_cycles);
}

uint64_t audio_stats_min_us(const audio_profile_t *profile)
{
    return k_cyc_to_us_floor64(profile->min_cycles);
}