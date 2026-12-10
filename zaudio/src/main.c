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

#include <zaudio/audio_shell.h>

int main(void)
{
    int ret;

    printk("\n========================================\n");
    printk("             ZAUDIO ENGINE\n");
    printk("========================================\n");

    ret = audio_engine_init(&engine);
    if(ret < 0)
    {
        return ret;
    }

#if defined(CONFIG_BOARD_STM32F4_DISCO)

    ret = i2s_backend_bind(&engine.backend, &backend_data, &engine.output_pcm, &engine.output_buffer);

#elif defined(CONFIG_BOARD_QEMU_X86)

    ret = simulated_backend_bind(&engine.backend, &backend_data, &engine.output_pcm, &engine.output_buffer);

#else

#error "Unsupported ZAudio target"

#endif

    if(ret < 0)
    {
        return ret;
    }

    ret = audio_backend_init(&engine.backend);
    if(ret < 0)
    {
        return ret;
    }

    ret = audio_engine_set_master_gain(&engine, 0.3f, 0);
    if(ret < 0)
    {
        return ret;
    }

    ret = audio_shell_init(&engine);
    if(ret < 0)
    {
        return ret;
    }

    printk("ZAudio initialized successfully\n");
    printk("Use 'audio start' to begin playback\n");
    printk("Use 'audio help' or 'audio -h' for commands\n");

    return 0;
}