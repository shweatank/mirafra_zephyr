#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
struct sample { int seq; int milli_c; };
K_MSGQ_DEFINE(samples, sizeof(struct sample), 2, 4);
static void consume(void *a, void *b, void *c)
{
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c);
    struct sample s;
    while (1) {
        k_msgq_get(&samples, &s, K_FOREVER);
        printk("seq=%d temp=%d mC\n", s.seq, s.milli_c);
        k_sleep(K_MSEC(300));
    }
}
K_THREAD_DEFINE(consumer, 1024, consume, NULL, NULL, NULL, 5, 0, 0);
int main(void)
{
    for (int i = 0; i < 10; ++i) {
        struct sample s = {i, 24000 + i * 10}; /* Synthetic input. */
        int rc = k_msgq_put(&samples, &s, K_MSEC(20));
        if (rc) { printk("drop seq=%d rc=%d\n", i, rc); }
        k_sleep(K_MSEC(50));
    }
    return 0;
}
