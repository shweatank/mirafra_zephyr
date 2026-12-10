#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#include <zaudio/audio_engine.h>

#if defined(CONFIG_BOARD_STM32F4_DISCO)

#include <zaudio/i2s_backend.h>

static i2s_backend_data_t backend_data;

#elif defined(CONFIG_BOARD_QEMU_X86)

#include <zaudio/simulated_backend.h>

static simulated_backend_data_t backend_data;

#endif

static audio_engine_t engine;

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

static int configure_stream_gains(float gain0, float gain1, float gain2)
{
    int ret;

    ret = audio_stream_set_gain(&engine.stream[0], gain0, 0);
    if(ret < 0)
    {
        return ret;
    }

    ret = audio_stream_set_gain(&engine.stream[1], gain1, 0);
    if(ret < 0)
    {
        return ret;
    }

    ret = audio_stream_set_gain(&engine.stream[2], gain2, 0);
    if(ret < 0)
    {
        return ret;
    }

    return 0;
}

static int playback_test(uint32_t duration)
{
    int ret = audio_engine_start(&engine);

    if(ret < 0)
    {
        printk("[FAIL] Engine start: %d\n", ret);
        return ret;
    }

    printk("[PASS] Engine started\n");

    k_sleep(K_SECONDS(duration));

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

    return 0;
}

int main(void)
{
    int ret;

    printk("\n========================================\n");
    printk("       ZAUDIO PLAYBACK VALIDATION\n");
    printk("========================================\n");

    ret = audio_engine_init(&engine);

    if(ret < 0)
    {
        printk("[FAIL] Engine initialization: %d\n", ret);
        return ret;
    }

    printk("[PASS] Engine initialization\n");

#if defined(CONFIG_BOARD_STM32F4_DISCO)

    ret = i2s_backend_bind(&engine.backend, &backend_data,
                           &engine.output_pcm, &engine.output_buffer);

#elif defined(CONFIG_BOARD_QEMU_X86)

    ret = simulated_backend_bind(&engine.backend, &backend_data,
                                 &engine.output_pcm, &engine.output_buffer);

#endif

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

    ret = audio_engine_set_master_gain(&engine, 0.3f, 0);

    if(ret < 0)
    {
        return ret;
    }

    printk("\n---------- TEST 1 ----------\n");
    printk("Single audible stream: 440 Hz\n");

    ret = configure_stream_gains(0.5f, 0.0f, 0.0f);

    if(ret < 0)
    {
        return ret;
    }

    ret = playback_test(5);

    if(ret < 0)
    {
        return ret;
    }

    printk("[PASS] Test 1 lifecycle completed\n");

    k_sleep(K_SECONDS(2));

    printk("\n---------- TEST 2 ----------\n");
    printk("Two audible streams: 440 Hz + 660 Hz\n");

    ret = configure_stream_gains(0.5f, 0.5f, 0.0f);

    if(ret < 0)
    {
        return ret;
    }

    ret = playback_test(5);

    if(ret < 0)
    {
        return ret;
    }

    printk("[PASS] Test 2 lifecycle completed\n");

    k_sleep(K_SECONDS(2));

    printk("\n---------- TEST 3 ----------\n");
    printk("Three audible streams: 440 Hz + 660 Hz + 860 Hz\n");

    ret = configure_stream_gains(0.5f, 0.5f, 0.5f);

    if(ret < 0)
    {
        return ret;
    }

    ret = playback_test(10);

    if(ret < 0)
    {
        return ret;
    }

    printk("[PASS] Test 3 lifecycle completed\n");

    printk("\n========================================\n");
    printk("       ZAUDIO LIFECYCLE TEST PASSED\n");
    printk("========================================\n");

    return 0;
}