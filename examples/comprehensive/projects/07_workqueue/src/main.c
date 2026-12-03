#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
static void handle(struct k_work *item)
{
    ARG_UNUSED(item);
    printk("work executed in thread context\n");
}
K_WORK_DEFINE(deferred, handle);
static void tick(struct k_timer *timer)
{
    ARG_UNUSED(timer);
    (void)k_work_submit(&deferred); /* No blocking operation here. */
}
K_TIMER_DEFINE(periodic, tick, NULL);
int main(void)
{
    k_timer_start(&periodic, K_MSEC(100), K_MSEC(500));
    k_sleep(K_SECONDS(3));
    k_timer_stop(&periodic);
    k_work_flush(&deferred, &(struct k_work_sync){});
    return 0;
}
