#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

struct sample { uint32_t seq; uint32_t ms; };
K_MSGQ_DEFINE(samples, sizeof(struct sample), 4, 4);

static void producer(void *a, void *b, void *c)
{
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c);
    uint32_t seq = 0, dropped = 0;
    for (;;) {
        struct sample s = { .seq = seq++, .ms = k_uptime_get_32() };
        if (k_msgq_put(&samples, &s, K_NO_WAIT) != 0) {
            printk("queue full: dropped=%u\n", ++dropped);
        }
        k_msleep(100);
    }
}
static void consumer(void *a, void *b, void *c)
{
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c);
    for (;;) {
        struct sample s;
        int rc = k_msgq_get(&samples, &s, K_MSEC(500));
        if (rc == 0) {
            printk("seq=%u age_ms=%u\n", s.seq,
                   k_uptime_get_32() - s.ms);
            k_msleep(150); /* Deliberately slower than producer. */
        } else {
            printk("consumer timeout: %d\n", rc);
        }
    }
}
K_THREAD_DEFINE(prod_id, 1536, producer, NULL, NULL, NULL, 4, 0, 0);
K_THREAD_DEFINE(cons_id, 1536, consumer, NULL, NULL, NULL, 5, 0, 0);
int main(void) { return 0; }
