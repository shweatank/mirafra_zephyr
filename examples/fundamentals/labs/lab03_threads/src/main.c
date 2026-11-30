#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

static void fast(void *a, void *b, void *c)
{
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c);
    for (;;) {
        printk("A priority=2 uptime=%u\n", k_uptime_get_32());
        k_msleep(250);
    }
}

static void slow(void *a, void *b, void *c)
{
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c);
    for (;;) {
        printk("B priority=5 uptime=%u\n", k_uptime_get_32());
        k_msleep(1000);
    }
}

K_THREAD_DEFINE(fast_id, 1536, fast, NULL, NULL, NULL, 2, 0, 0);
K_THREAD_DEFINE(slow_id, 1536, slow, NULL, NULL, NULL, 5, 0, 0);

int main(void) { return 0; }
