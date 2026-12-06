#ifndef AUDIO_ENGINE_H
#define AUDIO_ENGINE_H

#include <zaudio/audio_stream.h>
#include <zaudio/audio_buffer.h>
#include <zaudio/audio_mixer.h>
#include <zaudio/audio_tone.h>
#include <zaudio/audio_pcm.h>

#define AUDIO_MAX_STREAMS       3U
#define AUDIO_SAMPLE_RATE       48000U

#define AUDIO_CHANNEL_MONO      1U
#define AUDIO_CHANNEL_STEREO    2U

#define AUDIO_FREQUENCY_1       440U
#define AUDIO_FREQUENCY_2       660U
#define AUDIO_FREQUENCY_3       860U

#define AUDIO_AMPLITUDE_1       0.5f
#define AUDIO_AMPLITUDE_2       0.7f
#define AUDIO_AMPLITUDE_3       0.9f

#define AUDIO_INITIAL_STREAM_GAIN  0.5f
#define AUDIO_INITIAL_MASTER_GAIN  0.8f


typedef enum {
    ENGINE_UNINITIALIZED = 0,
    ENGINE_STOPPED,
    ENGINE_RUNNING,
    ENGINE_ERROR
} engine_state_t;


typedef struct {

    // Audio streams and sources 
    audio_stream_t stream[AUDIO_MAX_STREAMS];
    tone_source_t tone[AUDIO_MAX_STREAMS];

    // PCM configurations 
    pcm_config_t input_pcm;
    pcm_config_t output_pcm;

    // Input buffer managers 
    audio_buffer_t input_buffer[AUDIO_MAX_STREAMS];

    // Input slab backing memory 
    char __aligned(AUDIO_BUFFER_ALIGNMENT) input_slab_storage[AUDIO_MAX_STREAMS][AUDIO_INPUT_STORAGE_BYTES];

    // Input message queue backing memory 
    char input_queue_storage[AUDIO_MAX_STREAMS][AUDIO_INPUT_QUEUE_BYTES];

    // Output buffer manager 
    audio_buffer_t output_buffer;

    // Output slab backing memory 
    char __aligned(AUDIO_BUFFER_ALIGNMENT) output_slab_storage[AUDIO_OUTPUT_STORAGE_BYTES];

    // Output message queue backing memory 
    char output_queue_storage[AUDIO_OUTPUT_QUEUE_BYTES];

    // Mixer resources
    audio_gain_state_t master_gain;

    int16_t mixed_mono[AUDIO_BLOCK_SAMPLES];

    // Engine lifecycle 
    engine_state_t state;

} audio_engine_t;


int audio_engine_init(audio_engine_t *engine);

int audio_engine_start(audio_engine_t *engine);

int audio_engine_stop(audio_engine_t *engine);

int audio_engine_set_master_gain(audio_engine_t *engine, float gain, uint32_t ramp_frames);

#endif