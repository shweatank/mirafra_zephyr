#ifndef AUDIO_ENGINE_H
#define AUDIO_ENGINE_H

#include <stdint.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/atomic.h>

#include <zaudio/audio_stream.h>
#include <zaudio/audio_buffer.h>
#include <zaudio/audio_mixer.h>
#include <zaudio/audio_tone.h>
#include <zaudio/audio_pcm.h>
#include <zaudio/audio_backend.h>
#include <zaudio/audio_ctl.h>
#include <zaudio/audio_pcm_source.h>
#include <zaudio/audio_stats.h>

/* Audio configuration */
#define AUDIO_MAX_STREAMS           3U
#define AUDIO_SAMPLE_RATE           48000U

#define AUDIO_CHANNEL_MONO          1U
#define AUDIO_CHANNEL_STEREO        2U

/* Tone source configuration */
#define AUDIO_FREQUENCY_1           440U
#define AUDIO_FREQUENCY_2           660U
#define AUDIO_FREQUENCY_3           860U

#define AUDIO_AMPLITUDE_1           0.5f
#define AUDIO_AMPLITUDE_2           0.7f
#define AUDIO_AMPLITUDE_3           0.9f

/* Gain configuration */
#define AUDIO_INITIAL_STREAM_GAIN   0.5f
#define AUDIO_INITIAL_MASTER_GAIN   0.8f

/* Thread stack configuration */
#define AUDIO_READER_STACK_SIZE     2048U
#define AUDIO_MIXER_STACK_SIZE      2048U
#define AUDIO_PLAYBACK_STACK_SIZE   2048U

/* Thread priorities */
#define AUDIO_READER_PRIORITY       3
#define AUDIO_MIXER_PRIORITY        2
#define AUDIO_PLAYBACK_PRIORITY     1

/* Execution configuration */
#define AUDIO_BACKEND_PREFILL       2U
#define AUDIO_THREAD_TIMEOUT_MS     20U

#define AUDIO_START_TIMEOUT_MS  2000U
#define AUDIO_STOP_TIMEOUT_MS   2000U

#define AUDIO_NOTIFICATION_FREQ       1000U
#define AUDIO_NOTIFICATION_AMPLITUDE  0.5f
#define AUDIO_NOTIFICATION_ACTIVE_MS  200U
#define AUDIO_NOTIFICATION_PERIOD_MS  2000U

/* Engine lifecycle states */
typedef enum
{
    ENGINE_UNINITIALIZED = 0,
    ENGINE_STOPPED,
    ENGINE_STARTING,
    ENGINE_RUNNING,
    ENGINE_STOPPING,
    ENGINE_ERROR

} engine_state_t;

typedef struct
{
    audio_stream_t stream[AUDIO_MAX_STREAMS];

    tone_source_t tone[AUDIO_MAX_STREAMS];

    pcm_source_t pcm_source[AUDIO_MAX_STREAMS];

    pcm_config_t input_pcm;

    pcm_config_t output_pcm;

    audio_buffer_t input_buffer[AUDIO_MAX_STREAMS];

    char __aligned(AUDIO_BUFFER_ALIGNMENT) input_slab_storage[AUDIO_MAX_STREAMS][AUDIO_INPUT_STORAGE_BYTES];

    char input_queue_storage[AUDIO_MAX_STREAMS][AUDIO_INPUT_QUEUE_BYTES];

    audio_buffer_t output_buffer;

    char __aligned(AUDIO_BUFFER_ALIGNMENT) output_slab_storage[AUDIO_OUTPUT_STORAGE_BYTES];

    char output_queue_storage[AUDIO_OUTPUT_QUEUE_BYTES];

    audio_gain_state_t master_gain;

    int16_t mixed_mono[AUDIO_BLOCK_SAMPLES];

    audio_ctl_t ctl;

    audio_backend_t backend;

    struct k_thread reader_thread;

    struct k_thread mixer_thread;

    struct k_thread playback_thread;

    K_KERNEL_STACK_MEMBER(reader_stack, AUDIO_READER_STACK_SIZE);

    K_KERNEL_STACK_MEMBER(mixer_stack, AUDIO_MIXER_STACK_SIZE);

    K_KERNEL_STACK_MEMBER(playback_stack, AUDIO_PLAYBACK_STACK_SIZE);

    atomic_t run_requested;

    atomic_t worker_error;

    struct k_sem playback_started;

    int playback_start_result;

    engine_state_t state;

    audio_stats_t stats;

} audio_engine_t;


int audio_engine_init(audio_engine_t *engine);
int audio_engine_start(audio_engine_t *engine);
int audio_engine_stop(audio_engine_t *engine);
int audio_engine_set_master_gain(audio_engine_t *engine, float gain, uint32_t ramp_frames);

#endif 