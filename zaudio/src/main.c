#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zaudio/audio_engine.h>

static audio_engine_t engine;

int main(void)
{
    printk("\n");
    printk("========================================\n");
    printk("       ZAUDIO ENGINE VALIDATION\n");
    printk("========================================\n");

    int ret = audio_engine_init(&engine);

    if (ret < 0)
    {
        printk("[FAIL] Engine initialization: %d\n", ret);
        return ret;
    }

    printk("[PASS] Engine initialized\n");

    printk("\n--- PCM Configuration ---\n");

    printk("Input sample rate : %u Hz\n",
           engine.input_pcm.rate);

    printk("Input channels    : %u\n",
           engine.input_pcm.channels);

    printk("Input frames      : %u\n",
           engine.input_pcm.period_size);

    printk("Output sample rate: %u Hz\n",
           engine.output_pcm.rate);

    printk("Output channels   : %u\n",
           engine.output_pcm.channels);

    printk("Output frames     : %u\n",
           engine.output_pcm.period_size);

    printk("\n--- Input Buffers ---\n");

    for (uint32_t i = 0; i < AUDIO_MAX_STREAMS; i++)
    {
        audio_buffer_t *buffer = &engine.input_buffer[i];

        printk("Stream %u:\n", i);

        printk("  Block size  : %zu bytes\n",
               buffer->block_size);

        printk("  Block count : %u\n",
               buffer->block_count);

        printk("  Free blocks : %u\n",
               k_mem_slab_num_free_get(&buffer->audio_slab));

        printk("  Ready blocks: %u\n",
               k_msgq_num_used_get(&buffer->audio_msgq));
    }

    printk("\n--- Output Buffer ---\n");

    printk("Block size  : %zu bytes\n",
           engine.output_buffer.block_size);

    printk("Block count : %u\n",
           engine.output_buffer.block_count);

    printk("Free blocks : %u\n",
           k_mem_slab_num_free_get(
               &engine.output_buffer.audio_slab));

    printk("Ready blocks: %u\n",
           k_msgq_num_used_get(
               &engine.output_buffer.audio_msgq));

    printk("\n--- Engine Information ---\n");

    printk("Engine size : %zu bytes\n", sizeof(engine));

    if (engine.state != ENGINE_STOPPED)
    {
        printk("[FAIL] Invalid initial engine state\n");
        return -1;
    }

    printk("[PASS] Engine state: STOPPED\n");

    printk("\n========================================\n");
    printk("       ENGINE INITIALIZATION COMPLETE\n");
    printk("========================================\n");

    return 0;
}