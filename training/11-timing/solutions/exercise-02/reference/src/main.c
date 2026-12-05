#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
int main(void)
{
    int64_t next = k_uptime_get();
    for (int i = 0; i < 5; ++i) {
        next += 100;
        k_sleep(K_TIMEOUT_ABS_MS(next));
        int64_t late = k_uptime_get() - next;
        printk("release=%d late_ms=%lld\n", i, (long long)late);
        k_busy_wait(20000); /* Simulated bounded work, not an energy-friendly delay. */
    }
    return 0;
}
