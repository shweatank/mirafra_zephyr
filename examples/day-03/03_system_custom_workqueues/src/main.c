#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/util.h>

static struct k_work_q slow_queue;
K_THREAD_STACK_DEFINE(slow_stack, 2048);
static struct k_work_sync sync_state;

static void slow_handler(struct k_work *work)
{
    ARG_UNUSED(work);
    printk("%u ms: slow begins\n", k_uptime_get_32());
    /* Deliberately poor handler design, to demonstrate queue blocking. */
    k_msleep(350);
    printk("%u ms: slow ends\n", k_uptime_get_32());
}
static void fast_handler(struct k_work *work)
{
    ARG_UNUSED(work);
    printk("%u ms: fast runs\n", k_uptime_get_32());
}
static void notice_handler(struct k_work *work)
{
    ARG_UNUSED(work);
    printk("%u ms: notice runs once for a queued burst\n", k_uptime_get_32());
}
K_WORK_DEFINE(slow_work, slow_handler);
K_WORK_DEFINE(fast_work, fast_handler);
K_WORK_DEFINE(notice_work, notice_handler);

int main(void)
{
    int ret;
    if (IS_ENABLED(CONFIG_TD_ISOLATE_SLOW)) {
        /* A custom queue owns a separate thread and a separate stack. */
        k_work_queue_start(&slow_queue, slow_stack,
            K_THREAD_STACK_SIZEOF(slow_stack), 6, NULL);
        ret = k_work_submit_to_queue(&slow_queue, &slow_work);
    } else {
        ret = k_work_submit(&slow_work);
    }
    printk("slow submission=%d\n", ret);
    ret = k_work_submit(&fast_work);
    printk("fast submission=%d\n", ret);
    /* Main priority 0 outranks both queues, so the burst is deterministic
     * on the single-core targets used for these exercises. */
    for (int i = 0; i < 6; ++i) {
        ret = k_work_submit(&notice_work);
        printk("notice submission[%d]=%d\n", i, ret);
    }
    /* Wait in main, never from a handler on the queue being flushed. */
    (void)k_work_flush(&slow_work, &sync_state);
    (void)k_work_flush(&fast_work, &sync_state);
    (void)k_work_flush(&notice_work, &sync_state);
    printk("all submitted work completed\n");
    return 0;
}
