#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

int main(void)
{
    printk("\n");
    printk("============================\n");
    printk("       ZAudio v0.1.0\n");
    printk("============================\n");

    printk("Maximum streams : %d\n",
           CONFIG_ZAUDIO_MAX_STREAMS);

    printk("Sample rate     : %d Hz\n",
           CONFIG_ZAUDIO_SAMPLE_RATE);

    printk("Block duration  : %d ms\n",
           CONFIG_ZAUDIO_BLOCK_MS);

    return 0;
}
