#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#include <zaudio/audio_engine.h>
#include <zaudio/audio_backend.h>
#include <zaudio/simulated_backend.h>

#include <errno.h>
#include <string.h>


static audio_engine_t engine;

static audio_backend_t backend;

static simulated_backend_data_t simulated_data;


#define TEST_CHECK(condition, message)                 \
    do {                                               \
        if (!(condition))                              \
        {                                              \
            printk("[FAIL] %s\n", message);            \
            return -1;                                 \
        }                                              \
        printk("[PASS] %s\n", message);                \
    } while (0)


static int submit_block(void)
{
    int16_t *block = NULL;

    int ret = audio_buffer_acquire_free_block(
        &engine.output_buffer,
        &block,
        K_NO_WAIT);

    if (ret < 0)
    {
        return ret;
    }

    /*
     * Generate a silent PCM block.
     * This test validates transport, not audio mixing.
     */
    memset(block, 0, AUDIO_OUTPUT_BLOCK_BYTES);

    ret = audio_backend_write(
        &backend,
        block,
        AUDIO_OUTPUT_BLOCK_BYTES);

    if (ret < 0)
    {
        audio_buffer_release_block(
            &engine.output_buffer,
            block);
    }

    return ret;
}


int main(void)
{
    int ret;

    simulated_backend_stats_t stats;

    printk("\n");
    printk("========================================\n");
    printk("   ZAUDIO SIMULATED BACKEND VALIDATION\n");
    printk("========================================\n");

    ret = audio_engine_init(&engine);

    TEST_CHECK(ret == 0,
               "Engine initialization");


    /* Bind backend */

    ret = simulated_backend_bind(
        &backend,
        &simulated_data,
        &engine.output_pcm,
        &engine.output_buffer);

    TEST_CHECK(ret == 0,
               "Simulated backend binding");


    /* Initialize backend */

    ret = audio_backend_init(&backend);

    TEST_CHECK(ret == 0,
               "Backend initialization");

    TEST_CHECK(backend.state == BACKEND_READY,
               "Backend state READY");


    /* Start without prefill */

    ret = audio_backend_start(&backend);

    TEST_CHECK(ret == -EAGAIN,
               "Reject start without prefill");

    TEST_CHECK(backend.state == BACKEND_READY,
               "Backend remains READY");


    /* Prefill two blocks */

    ret = submit_block();

    TEST_CHECK(ret == 0,
               "Submit PCM block 0");

    ret = submit_block();

    TEST_CHECK(ret == 0,
               "Submit PCM block 1");


    /* Ensure no playback before start */

    k_msleep(30);

    TEST_CHECK(
        k_msgq_num_used_get(&simulated_data.tx_queue) == 2,
        "Prefilled blocks retained before start");

    TEST_CHECK(
        k_mem_slab_num_free_get(
            &engine.output_buffer.audio_slab) == 1,
        "Two blocks owned by backend");


    /* Start playback */

    ret = audio_backend_start(&backend);

    TEST_CHECK(ret == 0,
               "Start simulated playback");

    TEST_CHECK(backend.state == BACKEND_RUNNING,
               "Backend state RUNNING");


    /* Allow both blocks to finish */

    k_msleep(100);


    /* Stop playback */

    ret = audio_backend_stop(&backend);

    TEST_CHECK(ret == 0,
               "Stop simulated playback");

    TEST_CHECK(backend.state == BACKEND_READY,
               "Backend returned to READY");


    /* Validate statistics */

    ret = simulated_backend_get_stats(
        &backend,
        &stats);

    TEST_CHECK(ret == 0,
               "Retrieve playback statistics");

    TEST_CHECK(stats.blocks_played == 2,
               "Two PCM blocks consumed");

    TEST_CHECK(stats.frames_played == 960,
               "960 PCM frames consumed");

    TEST_CHECK(stats.bytes_played == 3840,
               "3840 PCM bytes consumed");

    TEST_CHECK(stats.underrun_count > 0,
               "Underrun detected");


    /* Verify memory ownership */

    TEST_CHECK(
        k_mem_slab_num_free_get(
            &engine.output_buffer.audio_slab)
            == AUDIO_OUTPUT_BLOCKS,
        "All output blocks returned");


    /* Test stopping before playback starts */

    ret = submit_block();

    TEST_CHECK(ret == 0,
               "Prefill block for drop test");

    ret = audio_backend_stop(&backend);

    TEST_CHECK(ret == 0,
               "Stop backend before start");

    TEST_CHECK(
        k_mem_slab_num_free_get(
            &engine.output_buffer.audio_slab)
            == AUDIO_OUTPUT_BLOCKS,
        "Prefilled block released");


    /* Restart validation */

    ret = submit_block();

    TEST_CHECK(ret == 0,
               "Submit restart block");

    ret = audio_backend_start(&backend);

    TEST_CHECK(ret == 0,
               "Restart backend");

    k_msleep(50);

    ret = audio_backend_stop(&backend);

    TEST_CHECK(ret == 0,
               "Stop restarted backend");


    ret = simulated_backend_get_stats(
        &backend,
        &stats);

    TEST_CHECK(ret == 0,
               "Retrieve final statistics");

    TEST_CHECK(stats.blocks_played == 3,
               "Three total blocks played");

    TEST_CHECK(stats.blocks_dropped == 1,
               "One prefilled block dropped");

    TEST_CHECK(
        k_mem_slab_num_free_get(
            &engine.output_buffer.audio_slab)
            == AUDIO_OUTPUT_BLOCKS,
        "No output buffer leak");


    printk("\n--- Playback Statistics ---\n");

    printk("Blocks played : %llu\n",
           (unsigned long long)stats.blocks_played);

    printk("Frames played : %llu\n",
           (unsigned long long)stats.frames_played);

    printk("Bytes played  : %llu\n",
           (unsigned long long)stats.bytes_played);

    printk("Underruns     : %u\n",
           stats.underrun_count);

    printk("Blocks dropped: %u\n",
           stats.blocks_dropped);

    printk("\n========================================\n");
    printk("     BACKEND VALIDATION PASSED\n");
    printk("========================================\n");

    return 0;
}