#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#include <zaudio/audio_engine.h>
#include <zaudio/audio_ctl.h>
#include <errno.h>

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
    int stop_ret;

    printk("\n========================================\n");
    printk("    ZAUDIO RUNTIME CONTROL VALIDATION\n");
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

#else

#error "Unsupported ZAudio target"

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

    ret = configure_stream_gains(0.5f, 0.5f, 0.5f);
    if(ret < 0)
    {
        return ret;
    }

    printk("\n---------- CTL-01 ----------\n");
    printk("Starting all three streams\n");

    ret = audio_engine_start(&engine);
    if(ret < 0)
    {
        printk("[FAIL] Engine start: %d\n", ret);
        return ret;
    }

    printk("[PASS] Engine started\n");

    k_sleep(K_SECONDS(3));

    printk("\n---------- CTL-02 ----------\n");
    printk("Reducing stream 0 gain: 0.5 -> 0.1\n");

    ret = audio_ctl_set_stream_gain(&engine.ctl, 0, 0.1f, 4800);
    if(ret < 0)
    {
        goto cleanup;
    }

    printk("[PASS] Stream gain command queued\n");

    k_sleep(K_SECONDS(3));

    printk("\n---------- CTL-03 ----------\n");
    printk("Pausing stream 1: 660 Hz\n");

    ret = audio_ctl_pause_stream(&engine.ctl, 1);
    if(ret < 0)
    {
        goto cleanup;
    }

    printk("[PASS] Pause command queued\n");

    k_sleep(K_SECONDS(3));

    printk("\n---------- CTL-04 ----------\n");
    printk("Pausing stream 2: 860 Hz\n");

    ret = audio_ctl_pause_stream(&engine.ctl, 2);
    if(ret < 0)
    {
        goto cleanup;
    }

    printk("[PASS] Pause command queued\n");

    k_sleep(K_SECONDS(3));

    printk("\n---------- CTL-05 ----------\n");
    printk("Resuming stream 1: 660 Hz\n");

    ret = audio_ctl_resume_stream(&engine.ctl, 1);
    if(ret < 0)
    {
        goto cleanup;
    }

    printk("[PASS] Resume command queued\n");

    k_sleep(K_SECONDS(3));

    printk("\n---------- CTL-06 ----------\n");
    printk("Resuming stream 2: 860 Hz\n");

    ret = audio_ctl_resume_stream(&engine.ctl, 2);
    if(ret < 0)
    {
        goto cleanup;
    }

    printk("[PASS] Resume command queued\n");

    k_sleep(K_SECONDS(3));

    printk("\n---------- CTL-07 ----------\n");
    printk("Master gain fade out: 0.3 -> 0.0\n");

    ret = audio_ctl_set_master_gain(&engine.ctl, 0.0f, 48000);
    if(ret < 0)
    {
        goto cleanup;
    }

    printk("[PASS] Master gain command queued\n");

    k_sleep(K_SECONDS(3));

    printk("\n---------- CTL-08 ----------\n");
    printk("Master gain fade in: 0.0 -> 0.3\n");

    ret = audio_ctl_set_master_gain(&engine.ctl, 0.3f, 48000);
    if(ret < 0)
    {
        goto cleanup;
    }

    printk("[PASS] Master gain command queued\n");

    k_sleep(K_SECONDS(3));

    printk("\n---------- CTL-09 ----------\n");
    printk("Stopping audio engine\n");

    ret = audio_engine_stop(&engine);
    if(ret < 0)
    {
        printk("[FAIL] Engine stop: %d\n", ret);
        return ret;
    }

    ret = validate_buffers();
    if(ret < 0)
    {
        printk("[FAIL] Buffer validation: %d\n", ret);
        return ret;
    }

    if(engine.state != ENGINE_STOPPED ||
       engine.backend.state != BACKEND_READY ||
       atomic_get(&engine.run_requested) ||
       atomic_get(&engine.worker_error))
    {
        printk("[FAIL] Engine lifecycle validation\n");
        return -EIO;
    }

    if(k_msgq_num_used_get(&engine.ctl.reader_queue) != 0 ||
       k_msgq_num_used_get(&engine.ctl.mixer_queue) != 0)
    {
        printk("[FAIL] Control queues are not empty\n");
        return -EIO;
    }

    printk("[PASS] Engine stopped\n");
    printk("[PASS] PCM buffers recovered\n");
    printk("[PASS] Control queues empty\n");

    printk("\n---------- CTL-10 ----------\n");
    printk("Submitting commands while engine is stopped\n");

    ret = audio_ctl_pause_stream(&engine.ctl, 0);
    if(ret != -EPERM)
    {
        printk("[FAIL] Pause command rejection: %d\n", ret);
        return -EIO;
    }

    ret = audio_ctl_resume_stream(&engine.ctl, 0);
    if(ret != -EPERM)
    {
        printk("[FAIL] Resume command rejection: %d\n", ret);
        return -EIO;
    }

    ret = audio_ctl_set_stream_gain(&engine.ctl, 0, 0.5f, 0);
    if(ret != -EPERM)
    {
        printk("[FAIL] Stream gain command rejection: %d\n", ret);
        return -EIO;
    }

    ret = audio_ctl_set_master_gain(&engine.ctl, 0.5f, 0);
    if(ret != -EPERM)
    {
        printk("[FAIL] Master gain command rejection: %d\n", ret);
        return -EIO;
    }

    printk("[PASS] Runtime commands rejected while stopped\n");

    k_sleep(K_SECONDS(2));

    printk("\n---------- CTL-11 ----------\n");
    printk("Restarting engine with all three streams\n");

    ret = configure_stream_gains(0.5f, 0.5f, 0.5f);
    if(ret < 0)
    {
        return ret;
    }

    ret = audio_engine_set_master_gain(&engine, 0.3f, 0);
    if(ret < 0)
    {
        return ret;
    }

    ret = playback_test(5);
    if(ret < 0)
    {
        printk("[FAIL] Engine restart: %d\n", ret);
        return ret;
    }

    printk("[PASS] Engine restart completed\n");

    printk("\n========================================\n");
    printk("    ZAUDIO CONTROL SEQUENCE COMPLETED\n");
    printk("========================================\n");

    return 0;

cleanup:

    printk("[FAIL] Runtime control command: %d\n", ret);

    stop_ret = audio_engine_stop(&engine);
    if(stop_ret < 0)
    {
        printk("[FAIL] Engine cleanup: %d\n", stop_ret);
    }

    return ret;
}