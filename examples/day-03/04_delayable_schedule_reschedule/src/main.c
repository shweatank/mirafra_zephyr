#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/util.h>

static struct k_work_sync cancel_sync;
static void first_handler(struct k_work *work)
{
    ARG_UNUSED(work);
    printk("%u ms: schedule handler (first pending deadline)\n",
           k_uptime_get_32());
}
static void quiet_handler(struct k_work *work)
{
    ARG_UNUSED(work);
    printk("%u ms: reschedule handler (latest pending deadline)\n",
           k_uptime_get_32());
}
static void cancelled_handler(struct k_work *work)
{
    ARG_UNUSED(work);
    printk("cancel demonstration handler ran\n");
}
K_WORK_DELAYABLE_DEFINE(first_work, first_handler);
K_WORK_DELAYABLE_DEFINE(quiet_work, quiet_handler);
K_WORK_DELAYABLE_DEFINE(cancelled_work, cancelled_handler);

int main(void)
{
    printk("Four synthetic edges, 50 ms apart, delay=200 ms\n");
    for (int i = 0; i < 4; ++i) {
        int a = k_work_schedule(&first_work, K_MSEC(200));
        int b = k_work_reschedule(&quiet_work, K_MSEC(200));
        printk("%u ms: edge=%d schedule=%d reschedule=%d\n",
               k_uptime_get_32(), i, a, b);
        if (a < 0 || b < 0) { return 0; }
        k_msleep(50);
    }
    /* Handler execution can be later than the timeout due to scheduling. */
    k_msleep(500);
    int ret = k_work_schedule(&cancelled_work, K_SECONDS(5));
    if (ret < 0) { printk("schedule failed=%d\n", ret); return 0; }
    /* No producer will submit this item after this cancellation. */
    bool was_pending = k_work_cancel_delayable_sync(&cancelled_work,
                                                   &cancel_sync);
    printk("synchronous cancel: was_pending=%d\n", was_pending);
    /* Also establish completion before main exits, even on a slow target. */
    (void)k_work_flush_delayable(&first_work, &cancel_sync);
    (void)k_work_flush_delayable(&quiet_work, &cancel_sync);
    return 0;
}
