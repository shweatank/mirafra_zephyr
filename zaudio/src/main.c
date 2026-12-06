#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zaudio/audio_engine.h>

audio_engine_t engine;

int main(void)
{
    printk("\n");
    printk("========================================\n");
    printk("       ZAUDIO VALIDATION SUITE\n");
    printk("========================================\n");

    
    audio_engine_init(&engine);
    return 0;
}