#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <sensor.h>
#include <training_config.h>

#ifdef SENSOR_INTERNAL_OFFSET
#error "The sensor's private header must not be included by main.c"
#endif
#ifndef TD_TRAINING_BUILD
#error "The INTERFACE target's definition did not reach app"
#endif
int main(void)
{
    printk("temperature=%d, limit=%d, build=%d\n",
           sensor_read_c(), TD_TEMP_LIMIT, TD_TRAINING_BUILD);
    return 0;
}
