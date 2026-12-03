#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

int main(void)
{
    printk("TechDhaba: Zephyr firmware is running\n");
    for (uint32_t n = 0; ; ++n) {
        printk("tick=%u uptime_ms=%u\n", n, k_uptime_get_32());
        k_msleep(1000);
    }
    return 0;
}
