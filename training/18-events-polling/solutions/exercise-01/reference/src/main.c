#include <zephyr/kernel.h>
#include <zephyr/sys/atomic.h>
#include <zephyr/sys/printk.h>
K_EVENT_DEFINE(events);
static atomic_t produced;
static void producer(void *a, void *b, void *c)
{
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c);
    atomic_inc(&produced);
    atomic_inc(&produced);
    k_event_post(&events, BIT(0));
    k_event_post(&events, BIT(0)); /* May also be signaled by an ISR. */
}
K_THREAD_DEFINE(prod, 1024, producer, NULL, NULL, NULL, 5, 0, 0);
int main(void)
{
    uint32_t flags = k_event_wait(&events, BIT(0), false, K_MSEC(500));
    printk("flags=%u count=%ld\n", flags, (long)atomic_get(&produced));
    return flags == BIT(0) ? 0 : 1;
}
