#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
int main(void)
{
    /* Uptime is time since boot, not wall-clock time. */
    printk("TechDhaba: entered main at %lld ms\n", (long long)k_uptime_get());
    for (int i = 0; i < 5; ++i) {
        printk("training heartbeat %d\n", i);
        k_sleep(K_MSEC(500)); /* Yield the CPU while waiting. */
    }
    return 0; /* Only the main thread exits. */
}
