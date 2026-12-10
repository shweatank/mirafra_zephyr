#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#include <zaudio/audio_engine.h>
#include <zaudio/simulated_backend.h>

static audio_engine_t engine;
static simulated_backend_data_t simulated_data;

static int validate_buffers(void)
{
    for(int i = 0; i < AUDIO_MAX_STREAMS; i++)
    {
        uint32_t free_blocks = k_mem_slab_num_free_get(&engine.input_buffer[i].audio_slab);
        uint32_t ready_blocks = k_msgq_num_used_get(&engine.input_buffer[i].audio_msgq);

        printk("Stream %d: Free = %u, Ready = %u\n", i, free_blocks, ready_blocks);

        if(free_blocks != AUDIO_INPUT_BLOCKS || ready_blocks != 0)
        {
            return -1;
        }

        if(engine.stream[i].state != STREAM_STOP)
        {
            return -1;
        }
    }

    uint32_t free_blocks = k_mem_slab_num_free_get(&engine.output_buffer.audio_slab);
    uint32_t ready_blocks = k_msgq_num_used_get(&engine.output_buffer.audio_msgq);

    printk("Output: Free = %u, Ready = %u\n", free_blocks, ready_blocks);

    if(free_blocks != AUDIO_OUTPUT_BLOCKS || ready_blocks != 0)
    {
        return -1;
    }

    return 0;
}

int main(void)
{
    int ret;
    simulated_backend_stats_t stats;
    uint64_t previous_blocks = 0;

    printk("\n========================================\n");
    printk("      ZAUDIO INTEGRATION VALIDATION\n");
    printk("========================================\n");

    ret = audio_engine_init(&engine);
    if(ret < 0)
    {
        printk("[FAIL] Engine initialization: %d\n", ret);
        return ret;
    }

    printk("[PASS] Engine initialization\n");

    ret = simulated_backend_bind(&engine.backend, &simulated_data, &engine.output_pcm, &engine.output_buffer);
    if(ret < 0)
    {
        printk("[FAIL] Backend binding: %d\n", ret);
        return ret;
    }

    printk("[PASS] Backend binding\n");

    ret = audio_backend_init(&engine.backend);
    if(ret < 0)
    {
        printk("[FAIL] Backend initialization: %d\n", ret);
        return ret;
    }

    printk("[PASS] Backend initialization\n");

    for(int i = 0; i < 3; i++)
    {
        printk("\n---------- Playback Cycle %d ----------\n", i + 1);

        ret = audio_engine_start(&engine);
        if(ret < 0)
        {
            printk("[FAIL] Engine start: %d\n", ret);
            return ret;
        }

        printk("[PASS] Engine started\n");

        k_sleep(K_SECONDS(5));

        ret = audio_engine_stop(&engine);
        if(ret < 0)
        {
            printk("[FAIL] Engine stop: %d\n", ret);
            return ret;
        }

        printk("[PASS] Engine stopped\n");

        ret = validate_buffers();
        if(ret < 0)
        {
            printk("[FAIL] Buffer recovery\n");
            return ret;
        }

        printk("[PASS] Buffer recovery\n");

        if(engine.state != ENGINE_STOPPED ||
           engine.backend.state != BACKEND_READY ||
           atomic_get(&engine.run_requested) != 0 ||
           atomic_get(&engine.worker_error) != 0)
        {
            printk("[FAIL] Engine lifecycle validation\n");
            return -1;
        }

        printk("[PASS] Engine lifecycle validation\n");

        ret = simulated_backend_get_stats(&engine.backend, &stats);
        if(ret < 0)
        {
            printk("[FAIL] Backend statistics: %d\n", ret);
            return ret;
        }

        printk("\n--- Backend Statistics (Cumulative) ---\n");

        printk("Blocks played : %llu\n", (unsigned long long)stats.blocks_played);
        printk("Frames played : %llu\n", (unsigned long long)stats.frames_played);
        printk("Bytes played  : %llu\n", (unsigned long long)stats.bytes_played);
        printk("Underruns     : %u\n", stats.underrun_count);
        printk("Dropped blocks: %u\n", stats.blocks_dropped);

        if(stats.blocks_played <= previous_blocks)
        {
            printk("[FAIL] No playback progress\n");
            return -1;
        }

        if(stats.frames_played != stats.blocks_played * engine.output_pcm.period_size ||
           stats.bytes_played != stats.blocks_played * engine.output_buffer.block_size)
        {
            printk("[FAIL] Playback accounting\n");
            return -1;
        }

        previous_blocks = stats.blocks_played;

        printk("[PASS] Playback progress and accounting\n");
        printk("[PASS] Playback cycle %d completed\n", i + 1);
    }

    printk("\n========================================\n");
    printk("     ZAUDIO INTEGRATION TEST PASSED\n");
    printk("========================================\n");

    return 0;
}