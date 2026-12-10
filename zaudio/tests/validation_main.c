#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <errno.h>
#include <math.h>
#include <string.h>

#include <zaudio/audio_pcm.h>
#include <zaudio/audio_mixer.h>
#include <zaudio/audio_stream.h>
#include <zaudio/audio_buffer.h>
#include <zaudio/audio_tone.h>

#define TEST_STREAM_COUNT  3U
#define TEST_SAMPLE_RATE   48000U
#define TEST_FRAME_COUNT   AUDIO_BLOCK_SAMPLES

static uint32_t tests_passed;
static uint32_t tests_failed;

/*
 * Stop the current test suite on failure.
 * Other independent test suites will still execute.
 */
#define TEST_CHECK(condition, description)                 \
    do                                                     \
    {                                                      \
        if (condition)                                     \
        {                                                  \
            tests_passed++;                                \
            printk("[PASS] %s\n", description);            \
        }                                                  \
        else                                               \
        {                                                  \
            tests_failed++;                                \
            printk("[FAIL] %s (line %d)\n",                \
                   description, __LINE__);                 \
            return;                                        \
        }                                                  \
    } while (0)


/* =====================================================
 * STATIC TEST RESOURCES
 * ===================================================== */

static audio_buffer_t test_buffers[TEST_STREAM_COUNT];
static char __aligned(AUDIO_BUFFER_ALIGNMENT) test_slabs[TEST_STREAM_COUNT][AUDIO_INPUT_STORAGE_BYTES];
static char test_queues[TEST_STREAM_COUNT][AUDIO_INPUT_QUEUE_BYTES];

static audio_stream_t test_streams[TEST_STREAM_COUNT];

static tone_source_t test_tones[TEST_STREAM_COUNT];

static int16_t mixed_output[TEST_FRAME_COUNT];

static int16_t stereo_output[TEST_FRAME_COUNT * 2U];

static int16_t tone_reference[TEST_FRAME_COUNT * 2U];

static int16_t tone_split[TEST_FRAME_COUNT * 2U];

static int16_t silence[TEST_FRAME_COUNT];

static const pcm_config_t input_pcm = {
    .rate = TEST_SAMPLE_RATE,
    .period_size = TEST_FRAME_COUNT,
    .channels = 1,
    .period_count = AUDIO_INPUT_BLOCKS
};

static const pcm_config_t output_pcm = {
    .rate = TEST_SAMPLE_RATE,
    .period_size = TEST_FRAME_COUNT,
    .channels = 2,
    .period_count = 3
};


/* =====================================================
 * TEST 1: PCM MODULE
 * ===================================================== */

static void test_pcm(void)
{
    printk("\n========== PCM TEST ==========\n");

    TEST_CHECK(audio_pcm_period_bytes(&input_pcm) == 960,
               "Mono period size");

    TEST_CHECK(audio_pcm_buffer_bytes(&input_pcm) == 1920,
               "Mono buffer size");

    TEST_CHECK(audio_pcm_period_bytes(&output_pcm) == 1920,
               "Stereo period size");

    TEST_CHECK(audio_pcm_buffer_bytes(&output_pcm) == 5760,
               "Stereo buffer size");

    const int16_t mono[] = {
        1000, -2000, 3000, -4000
    };

    int16_t stereo[8] = {0};

    const int16_t expected[] = {
        1000, 1000,
        -2000, -2000,
        3000, 3000,
        -4000, -4000
    };

    audio_pcm_mono_to_stereo(mono, stereo, 4);

    TEST_CHECK(memcmp(stereo, expected, sizeof(expected)) == 0,
               "Mono to stereo conversion");
}


/* =====================================================
 * TEST 2: MIXER MODULE
 * ===================================================== */

static void test_mixer(void)
{
    printk("\n========== MIXER TEST ==========\n");

    const int16_t stream0[] = {
        1000, 2000, 30000, -30000
    };

    const int16_t stream1[] = {
        2000, 3000, 20000, -20000
    };

    const int16_t stream2[] = {
        3000, 4000, 10000, -10000
    };

    const int16_t *streams[] = {
        stream0,
        stream1,
        stream2
    };

    float gains[] = {
        1.0f, 1.0f, 1.0f
    };

    int16_t output[4] = {0};

    audio_mix_s16(streams,
                  3,
                  output,
                  4,
                  gains,
                  1.0f);

    TEST_CHECK(output[0] == 6000,
               "Three-stream addition");

    TEST_CHECK(output[1] == 9000,
               "Multiple sample mixing");

    TEST_CHECK(output[2] == INT16_MAX,
               "Positive saturation");

    TEST_CHECK(output[3] == INT16_MIN,
               "Negative saturation");

    gains[0] = 0.5f;
    gains[1] = 0.5f;
    gains[2] = 0.5f;

    audio_mix_s16(streams,
                  3,
                  output,
                  4,
                  gains,
                  1.0f);

    TEST_CHECK(output[0] == 3000,
               "Stream gain");

    TEST_CHECK(output[2] == 30000,
               "Gain prevents clipping");

    audio_mix_s16(streams,
                  3,
                  output,
                  4,
                  gains,
                  0.5f);

    TEST_CHECK(output[0] == 1500,
               "Master gain");

    audio_mix_s16(streams,
                  3,
                  output,
                  4,
                  gains,
                  0.0f);

    TEST_CHECK(output[0] == 0 &&
               output[1] == 0 &&
               output[2] == 0 &&
               output[3] == 0,
               "Master mute");

    gains[0] = 1.0f;
    gains[1] = 0.0f;
    gains[2] = 0.0f;

    audio_mix_s16(streams,
                  3,
                  output,
                  4,
                  gains,
                  1.0f);

    TEST_CHECK(memcmp(output, stream0, sizeof(output)) == 0,
               "Independent stream mute");
}


/* =====================================================
 * TEST 3: GAIN RAMPING
 * ===================================================== */

static void test_gain(void)
{
    printk("\n========== GAIN TEST ==========\n");

    audio_gain_state_t gain;

    audio_gain_init(&gain, 1.0f);

    TEST_CHECK(gain.current_gain == 1.0f,
               "Initial current gain");

    TEST_CHECK(gain.target_gain == 1.0f,
               "Initial target gain");

    TEST_CHECK(gain.gain_step == 0.0f,
               "Initial gain step");

    TEST_CHECK(gain.remaining_frames == 0,
               "Initial remaining frames");

    audio_gain_set_target(&gain, 0.0f, 4);

    TEST_CHECK(audio_gain_advance(&gain) == 0.75f,
               "Ramp down frame 1");

    TEST_CHECK(audio_gain_advance(&gain) == 0.50f,
               "Ramp down frame 2");

    TEST_CHECK(audio_gain_advance(&gain) == 0.25f,
               "Ramp down frame 3");

    TEST_CHECK(audio_gain_advance(&gain) == 0.0f,
               "Ramp down frame 4");

    TEST_CHECK(gain.remaining_frames == 0,
               "Ramp completion");

    TEST_CHECK(audio_gain_advance(&gain) == 0.0f,
               "Gain remains stable after ramp");

    audio_gain_set_target(&gain, 1.0f, 4);

    TEST_CHECK(audio_gain_advance(&gain) == 0.25f,
               "Ramp up frame 1");

    TEST_CHECK(audio_gain_advance(&gain) == 0.50f,
               "Ramp up frame 2");

    TEST_CHECK(audio_gain_advance(&gain) == 0.75f,
               "Ramp up frame 3");

    TEST_CHECK(audio_gain_advance(&gain) == 1.0f,
               "Ramp up frame 4");

    audio_gain_set_target(&gain, 0.5f, 0);

    TEST_CHECK(gain.current_gain == 0.5f &&
               gain.remaining_frames == 0,
               "Immediate gain update");

    audio_gain_set_target(&gain, 1.0f, 4);

    TEST_CHECK(audio_gain_advance(&gain) == 0.625f,
               "New gain ramp");

    audio_gain_set_target(&gain, 0.125f, 2);

    TEST_CHECK(audio_gain_advance(&gain) == 0.375f,
               "Redirect active ramp");

    TEST_CHECK(audio_gain_advance(&gain) == 0.125f,
               "Redirected ramp completion");
}


/* =====================================================
 * TEST 4: STREAM LIFECYCLE
 * ===================================================== */

static void test_stream(void)
{
    printk("\n========== STREAM TEST ==========\n");

    static audio_stream_t stream;
    static audio_buffer_t buffer;
    static char __aligned(AUDIO_BUFFER_ALIGNMENT) slab[AUDIO_INPUT_STORAGE_BYTES];
    static char queue[AUDIO_INPUT_QUEUE_BYTES];

    TEST_CHECK(audio_buffer_init(&buffer, slab, AUDIO_INPUT_BLOCK_BYTES, AUDIO_INPUT_BLOCKS, queue) == 0,
               "Stream test buffer initialization");

    TEST_CHECK(audio_stream_init(&stream,
                                 0,
                                 SOURCE_TONE,
                                 0.5f,
                                 &input_pcm,
                                 &buffer) == 0,
               "Stream initialization");

    TEST_CHECK(stream.state == STREAM_IDLE,
               "Initial IDLE state");

    TEST_CHECK(audio_stream_start(&stream) == -EPERM,
               "Reject start from IDLE");

    TEST_CHECK(stream.state == STREAM_IDLE,
               "Invalid transition preserves state");

    TEST_CHECK(audio_stream_open(&stream) == 0,
               "Stream open");

    TEST_CHECK(stream.state == STREAM_STOP,
               "Open transitions to STOP");

    TEST_CHECK(audio_stream_open(&stream) == -EPERM,
               "Reject duplicate open");

    TEST_CHECK(audio_stream_start(&stream) == 0,
               "Stream start");

    TEST_CHECK(stream.state == STREAM_PLAYING,
               "PLAYING state");

    TEST_CHECK(audio_stream_pause(&stream) == 0,
               "Stream pause");

    TEST_CHECK(stream.state == STREAM_PAUSED,
               "PAUSED state");

    TEST_CHECK(audio_stream_resume(&stream) == 0,
               "Stream resume");

    TEST_CHECK(stream.state == STREAM_PLAYING,
               "Resume transitions to PLAYING");

    TEST_CHECK(audio_stream_set_gain(&stream,
                                    0.75f,
                                    0) == 0,
               "Stream gain update");

    TEST_CHECK(stream.gain.current_gain == 0.75f,
               "Stream gain value");

    TEST_CHECK(audio_stream_set_gain(&stream,
                                    1.5f,
                                    0) == -EINVAL,
               "Reject invalid gain");

    TEST_CHECK(audio_stream_pause(&stream) == 0,
               "Pause before stop");

    TEST_CHECK(audio_stream_stop(&stream) == 0,
               "Stop from PAUSED");

    TEST_CHECK(stream.state == STREAM_STOP,
               "STOP state");

    TEST_CHECK(audio_stream_resume(&stream) == -EPERM,
               "Reject resume from STOP");

    TEST_CHECK(audio_stream_close(&stream) == 0,
               "Stream close");

    TEST_CHECK(stream.state == STREAM_IDLE,
               "Return to IDLE");
}


/* =====================================================
 * TEST 5: INPUT BUFFER
 * ===================================================== */

static void test_buffer(void)
{
    printk("\n========== BUFFER TEST ==========\n");

    static audio_buffer_t buffer;
    static char __aligned(AUDIO_BUFFER_ALIGNMENT) slab[AUDIO_INPUT_STORAGE_BYTES];
    static char queue[AUDIO_INPUT_QUEUE_BYTES];

    int16_t *block_a = NULL;
    int16_t *block_b = NULL;
    int16_t *block_c = NULL;
    int16_t *received = NULL;

    TEST_CHECK(audio_buffer_init(NULL, slab, AUDIO_INPUT_BLOCK_BYTES, AUDIO_INPUT_BLOCKS, queue) == -EINVAL,
               "Reject NULL buffer");

    TEST_CHECK(audio_buffer_init(&buffer, slab, AUDIO_INPUT_BLOCK_BYTES, AUDIO_INPUT_BLOCKS, queue) == 0,
               "Buffer initialization");

    TEST_CHECK(k_mem_slab_num_free_get(
                   &buffer.audio_slab) == AUDIO_INPUT_BLOCKS,
               "Initial free block count");

    TEST_CHECK(audio_buffer_acquire_free_block(
                   &buffer, &block_a, K_NO_WAIT) == 0,
               "Allocate block A");

    TEST_CHECK(audio_buffer_acquire_free_block(
                   &buffer, &block_b, K_NO_WAIT) == 0,
               "Allocate block B");

    TEST_CHECK(block_a != NULL &&
               block_b != NULL &&
               block_a != block_b,
               "Distinct allocated blocks");

    TEST_CHECK(((uintptr_t)block_a % 8U) == 0 &&
               ((uintptr_t)block_b % 8U) == 0,
               "Block alignment");

    TEST_CHECK(audio_buffer_acquire_free_block(
                   &buffer, &block_c, K_NO_WAIT) == -ENOMEM,
               "Slab exhaustion");

    for (uint16_t i = 0; i < AUDIO_BLOCK_SAMPLES; i++)
    {
        block_a[i] = (int16_t)i;
        block_b[i] = -(int16_t)i;
    }

    TEST_CHECK(audio_buffer_publish_filled_block(
                   &buffer, block_a) == 0,
               "Publish block A");

    TEST_CHECK(audio_buffer_publish_filled_block(
                   &buffer, block_b) == 0,
               "Publish block B");

    TEST_CHECK(k_msgq_num_used_get(
                   &buffer.audio_msgq) == 2,
               "Ready queue contains two blocks");

    TEST_CHECK(audio_buffer_acquire_ready_block(
                   &buffer, &received, K_NO_WAIT) == 0,
               "Retrieve block A");

    TEST_CHECK(received == block_a,
               "FIFO pointer integrity A");

    bool valid = true;

    for (uint16_t i = 0; i < AUDIO_BLOCK_SAMPLES; i++)
    {
        if (received[i] != (int16_t)i)
        {
            valid = false;
            break;
        }
    }

    TEST_CHECK(valid, "PCM data integrity A");

    TEST_CHECK(audio_buffer_release_block(
                   &buffer, received) == 0,
               "Release block A");

    TEST_CHECK(audio_buffer_acquire_ready_block(
                   &buffer, &received, K_NO_WAIT) == 0,
               "Retrieve block B");

    TEST_CHECK(received == block_b,
               "FIFO pointer integrity B");

    valid = true;

    for (uint16_t i = 0; i < AUDIO_BLOCK_SAMPLES; i++)
    {
        if (received[i] != -(int16_t)i)
        {
            valid = false;
            break;
        }
    }

    TEST_CHECK(valid, "PCM data integrity B");

    TEST_CHECK(audio_buffer_release_block(
                   &buffer, received) == 0,
               "Release block B");

    TEST_CHECK(audio_buffer_acquire_ready_block(
                   &buffer, &received, K_NO_WAIT) == -ENOMSG,
               "Empty queue detection");

    TEST_CHECK(k_mem_slab_num_free_get(
                   &buffer.audio_slab) == 2,
               "All slab blocks returned");

    TEST_CHECK(k_msgq_num_used_get(
                   &buffer.audio_msgq) == 0,
               "Ready queue empty");

    /* Repeated allocation and release test. */

    bool stress_passed = true;

    for (uint32_t i = 0; i < 1000; i++)
    {
        int16_t *block = NULL;
        int16_t *ready = NULL;

        if (audio_buffer_acquire_free_block(
                &buffer, &block, K_NO_WAIT) != 0)
        {
            stress_passed = false;
            break;
        }

        block[0] = (int16_t)i;

        if (audio_buffer_publish_filled_block(
                &buffer, block) != 0)
        {
            audio_buffer_release_block(&buffer, block);
            stress_passed = false;
            break;
        }

        if (audio_buffer_acquire_ready_block(
                &buffer, &ready, K_NO_WAIT) != 0)
        {
            stress_passed = false;
            break;
        }

        if (ready != block)
        {
            stress_passed = false;
            break;
        }

        if (ready[0] != (int16_t)i)
        {
            audio_buffer_release_block(&buffer, ready);
            stress_passed = false;
            break;
        }

        if (audio_buffer_release_block(
                &buffer, ready) != 0)
        {
            stress_passed = false;
            break;
        }
    }

    TEST_CHECK(stress_passed,
               "1000 buffer lifecycle iterations");

    TEST_CHECK(k_mem_slab_num_free_get(
                   &buffer.audio_slab) == 2,
               "No slab block leaks");

    TEST_CHECK(k_msgq_num_used_get(
                   &buffer.audio_msgq) == 0,
               "No pending messages after stress test");
}


/* =====================================================
 * TEST 6: TONE SOURCE
 * ===================================================== */

static void test_tone(void)
{
    printk("\n========== TONE TEST ==========\n");

    tone_source_t tone;

    TEST_CHECK(audio_tone_init(
                   &tone, 0, 48000, 0.5f) == -EINVAL,
               "Reject zero frequency");

    TEST_CHECK(audio_tone_init(
                   &tone, 440, 0, 0.5f) == -EINVAL,
               "Reject zero sampling rate");

    TEST_CHECK(audio_tone_init(
                   &tone, 24000, 48000, 0.5f) == -EINVAL,
               "Reject Nyquist frequency");

    TEST_CHECK(audio_tone_init(
                   &tone, 440, 48000, 1.5f) == -EINVAL,
               "Reject invalid amplitude");

    TEST_CHECK(audio_tone_init(
                   &tone, 440, 48000, NAN) == -EINVAL,
               "Reject NaN amplitude");

    TEST_CHECK(audio_tone_init(
                   &tone, 440, 48000, 0.5f) == 0,
               "Initialize 440 Hz tone");

    TEST_CHECK(tone.current_phase == 0.0f,
               "Initial phase");

    TEST_CHECK(fabsf(tone.phase_increment -
                     0.0575959f) < 0.000001f,
               "Phase increment calculation");

    TEST_CHECK(audio_tone_generate(
                   &tone,
                   tone_reference,
                   TEST_FRAME_COUNT * 2U) == 0,
               "Generate 960 samples");

    TEST_CHECK(tone_reference[0] == 0,
               "First sample at zero phase");

    bool positive = false;
    bool negative = false;
    bool valid_range = true;

    int16_t min_sample = INT16_MAX;
    int16_t max_sample = INT16_MIN;

    for (uint16_t i = 0; i < TEST_FRAME_COUNT * 2U; i++)
    {
        int16_t sample = tone_reference[i];

        if (sample > 0)
            positive = true;

        if (sample < 0)
            negative = true;

        if (sample > 16383 || sample < -16383)
            valid_range = false;

        if (sample < min_sample)
            min_sample = sample;

        if (sample > max_sample)
            max_sample = sample;
    }

    TEST_CHECK(positive && negative,
               "Bipolar waveform");

    TEST_CHECK(valid_range,
               "Amplitude within PCM limits");

    TEST_CHECK(max_sample > 16000 &&
               min_sample < -16000,
               "Expected waveform peak amplitude");

    /*
     * Check the first samples against an independently
     * calculated sine-wave reference.
     */
    bool waveform_valid = true;

    for (uint16_t i = 0; i < 16; i++)
    {
        double phase = (2.0 * 3.141592653589793 *
                        440.0 * i) / 48000.0;

        int32_t expected =
            (int32_t)(0.5 * 32767.0 * sin(phase));

        int32_t difference =
            (int32_t)tone_reference[i] - expected;

        if (difference < -2 || difference > 2)
        {
            waveform_valid = false;
            break;
        }
    }

    TEST_CHECK(waveform_valid,
               "Sine waveform reference comparison");

    printk("Tone minimum: %d\n", min_sample);
    printk("Tone maximum: %d\n", max_sample);

    printk("First 10 samples: ");

    for (uint16_t i = 0; i < 10; i++)
    {
        printk("%d ", tone_reference[i]);
    }

    printk("\n");

    /* Verify phase continuity across block boundaries. */

    TEST_CHECK(audio_tone_reset(&tone) == 0,
               "Tone reset");

    TEST_CHECK(audio_tone_generate(
                   &tone,
                   tone_split,
                   TEST_FRAME_COUNT) == 0,
               "Generate first 480-sample block");

    TEST_CHECK(audio_tone_generate(
                   &tone,
                   &tone_split[TEST_FRAME_COUNT],
                   TEST_FRAME_COUNT) == 0,
               "Generate second 480-sample block");

    TEST_CHECK(memcmp(tone_reference,
                      tone_split,
                      sizeof(tone_reference)) == 0,
               "Phase continuity across blocks");

    TEST_CHECK(audio_tone_init(
                   &tone, 440, 48000, 0.0f) == 0,
               "Initialize silent tone");

    TEST_CHECK(audio_tone_generate(
                   &tone,
                   tone_split,
                   TEST_FRAME_COUNT) == 0,
               "Generate silent tone");

    TEST_CHECK(memcmp(tone_split,
                      silence,
                      sizeof(silence)) == 0,
               "Zero amplitude produces silence");
}


/* =====================================================
 * TEST 7: COMPLETE AUDIO PIPELINE
 * ===================================================== */

static void test_integration(void)
{
    printk("\n======= AUDIO INTEGRATION TEST =======\n");

    const uint16_t frequencies[TEST_STREAM_COUNT] = {
        440, 660, 880
    };

    const int16_t *input_blocks[TEST_STREAM_COUNT];

    int16_t *owned_blocks[TEST_STREAM_COUNT];

    audio_gain_state_t *stream_gains[TEST_STREAM_COUNT];

    audio_gain_state_t master_gain;

    audio_gain_init(&master_gain, 1.0f);

    /*
     * Initialize all streams, buffers and tone sources.
     */
    for (uint8_t i = 0; i < TEST_STREAM_COUNT; i++)
    {
        TEST_CHECK(audio_buffer_init(
                       &test_buffers[i], test_slabs[i], AUDIO_INPUT_BLOCK_BYTES,
                       AUDIO_INPUT_BLOCKS, test_queues[i]) == 0,
                   "Integration buffer initialization");

        TEST_CHECK(audio_tone_init(
                       &test_tones[i],
                       frequencies[i],
                       TEST_SAMPLE_RATE,
                       0.5f) == 0,
                   "Integration tone initialization");

        TEST_CHECK(audio_stream_init(
                       &test_streams[i],
                       i,
                       SOURCE_TONE,
                       0.5f,
                       &input_pcm,
                       &test_buffers[i]) == 0,
                   "Integration stream initialization");

        TEST_CHECK(audio_stream_open(
                       &test_streams[i]) == 0,
                   "Integration stream open");

        TEST_CHECK(audio_stream_start(
                       &test_streams[i]) == 0,
                   "Integration stream start");

        stream_gains[i] = &test_streams[i].gain;
    }

    /*
     * Simulate 100 audio processing periods.
     *
     * 100 periods x 10 ms = 1 second of audio.
     */
    uint32_t start_cycles = k_cycle_get_32();

    uint32_t clipping_count = 0;
    int16_t min_sample = INT16_MAX;
    int16_t max_sample = INT16_MIN;

    bool stereo_valid = true;
    bool ownership_valid = true;
    bool mix_valid = true;

    for (uint32_t period = 0; period < 100; period++)
    {
        /*
         * Simulated reader thread.
         */
        for (uint8_t i = 0; i < TEST_STREAM_COUNT; i++)
        {
            int16_t *block = NULL;

            if (audio_buffer_acquire_free_block(
                    &test_buffers[i],
                    &block,
                    K_NO_WAIT) != 0)
            {
                printk("Reader allocation failed\n");
                tests_failed++;
                return;
            }

            if (audio_tone_generate(
                    &test_tones[i],
                    block,
                    TEST_FRAME_COUNT) != 0)
            {
                audio_buffer_release_block(
                    &test_buffers[i], block);

                printk("Tone generation failed\n");
                tests_failed++;
                return;
            }

            if (audio_buffer_publish_filled_block(
                    &test_buffers[i], block) != 0)
            {
                audio_buffer_release_block(
                    &test_buffers[i], block);

                printk("Block publication failed\n");
                tests_failed++;
                return;
            }
        }

        /*
         * Simulated mixer thread.
         */
        for (uint8_t i = 0; i < TEST_STREAM_COUNT; i++)
        {
            if (audio_buffer_acquire_ready_block(
                    &test_buffers[i],
                    &owned_blocks[i],
                    K_NO_WAIT) != 0)
            {
                printk("Mixer acquisition failed\n");
                tests_failed++;
                return;
            }

            input_blocks[i] = owned_blocks[i];
        }

        audio_mix_s16_gain_ramp(
            input_blocks,
            TEST_STREAM_COUNT,
            mixed_output,
            TEST_FRAME_COUNT,
            stream_gains,
            &master_gain);

        /*
         * Verify mixed output against expected gain.
         */
        for (uint16_t i = 0; i < TEST_FRAME_COUNT; i++)
        {
            int32_t sum = (int32_t)input_blocks[0][i] +
                          (int32_t)input_blocks[1][i] +
                          (int32_t)input_blocks[2][i];

            int16_t expected = (int16_t)(sum / 2);

            if (mixed_output[i] != expected)
            {
                mix_valid = false;
            }
        }

        /*
         * Release all consumed input blocks.
         */
        for (uint8_t i = 0; i < TEST_STREAM_COUNT; i++)
        {
            if (audio_buffer_release_block(
                    &test_buffers[i],
                    owned_blocks[i]) != 0)
            {
                printk("Block release failed\n");
                tests_failed++;
                return;
            }

            if (k_mem_slab_num_free_get(
                    &test_buffers[i].audio_slab) !=
                    AUDIO_INPUT_BLOCKS ||
                k_msgq_num_used_get(
                    &test_buffers[i].audio_msgq) != 0)
            {
                ownership_valid = false;
            }
        }

        /*
         * PCM conversion for stereo playback.
         */
        audio_pcm_mono_to_stereo(
            mixed_output,
            stereo_output,
            TEST_FRAME_COUNT);

        /*
         * Simulated playback validation.
         */
        for (uint16_t i = 0; i < TEST_FRAME_COUNT; i++)
        {
            int16_t sample = mixed_output[i];

            if (sample == INT16_MAX ||
                sample == INT16_MIN)
            {
                clipping_count++;
            }

            if (sample < min_sample)
                min_sample = sample;

            if (sample > max_sample)
                max_sample = sample;

            if (stereo_output[2U * i] != sample ||
                stereo_output[2U * i + 1U] != sample)
            {
                stereo_valid = false;
            }
        }
    }

    uint32_t elapsed_cycles =
        k_cycle_get_32() - start_cycles;

    uint32_t elapsed_us =
        k_cyc_to_us_floor32(elapsed_cycles);

    TEST_CHECK(mix_valid,
               "Mixed PCM matches expected output");

    TEST_CHECK(stereo_valid,
               "Stereo channel integrity");

    TEST_CHECK(ownership_valid,
               "Buffer ownership preserved");

    TEST_CHECK(clipping_count == 0,
               "No clipping during integration");

    TEST_CHECK(max_sample > 0 && min_sample < 0,
               "Valid mixed audio waveform");

    for (uint8_t i = 0; i < TEST_STREAM_COUNT; i++)
    {
        TEST_CHECK(audio_stream_stop(
                       &test_streams[i]) == 0,
                   "Integration stream stop");

        TEST_CHECK(audio_stream_close(
                       &test_streams[i]) == 0,
                   "Integration stream close");
    }

    printk("\n--- Integration Statistics ---\n");

    printk("Streams          : %u\n", TEST_STREAM_COUNT);
    printk("Sample rate      : %u Hz\n", TEST_SAMPLE_RATE);
    printk("Periods processed: 100\n");
    printk("Audio duration   : 1000 ms\n");
    printk("Input samples    : 144000\n");
    printk("Mixed samples    : 48000\n");
    printk("Stereo samples   : 96000\n");
    printk("Minimum sample   : %d\n", min_sample);
    printk("Maximum sample   : %d\n", max_sample);
    printk("Clipping count   : %u\n", clipping_count);
    printk("Processing time  : %u us\n", elapsed_us);
    printk("Average period   : %u us\n", elapsed_us / 100U);
}


/* =====================================================
 * MAIN
 * ===================================================== */

int main(void)
{
    printk("\n");
    printk("========================================\n");
    printk("       ZAUDIO VALIDATION SUITE\n");
    printk("========================================\n");

    test_pcm();

    test_mixer();

    test_gain();

    test_stream();

    test_buffer();

    test_tone();

    test_integration();

    printk("\n");
    printk("========================================\n");
    printk("           TEST SUMMARY\n");
    printk("========================================\n");

    printk("Total checks : %u\n",
           tests_passed + tests_failed);

    printk("Passed       : %u\n", tests_passed);
    printk("Failed       : %u\n", tests_failed);

    if (tests_failed == 0)
    {
        printk("\nZAUDIO VALIDATION PASSED\n");
    }
    else
    {
        printk("\nZAUDIO VALIDATION FAILED\n");
    }

    printk("========================================\n");

    return 0;
}