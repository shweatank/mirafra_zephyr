#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <stdint.h>
struct window { int16_t x[8]; };
K_MSGQ_DEFINE(windows, sizeof(struct window), 2, 4);
static void classify(void *a, void *b, void *c)
{
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c);
    struct window w;
    while (1) {
        k_msgq_get(&windows, &w, K_FOREVER);
        int32_t sum = 0;
        for (int i = 0; i < 8; ++i) { sum += (int32_t)w.x[i] * w.x[i]; }
        int32_t mean_square = sum / 8; /* Synthetic bounded values only. */
        printk("energy=%d rule=%s (not ML)\n", (int)mean_square,
               mean_square > 100 ? "ACTIVE" : "QUIET");
    }
}
K_THREAD_DEFINE(inference, 1536, classify, NULL, NULL, NULL, 5, 0, 0);
int main(void)
{
    for (int n = 0; n < 6; ++n) {
        struct window w;
        for (int i = 0; i < 8; ++i) { w.x[i] = n % 2 ? 20 : 2; }
        if (k_msgq_put(&windows, &w, K_MSEC(50))) { printk("window dropped\n"); }
        k_sleep(K_MSEC(200));
    }
    return 0;
}
