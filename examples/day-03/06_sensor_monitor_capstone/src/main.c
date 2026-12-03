#include <zephyr/kernel.h>
#include <zephyr/sys/atomic.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/util.h>

/* Synthetic temperature source; there is no I2C/GPIO dependency today. */
static atomic_t latest_temp = ATOMIC_INIT(25);
static struct k_work_q processing_queue;
K_THREAD_STACK_DEFINE(processing_stack, 2048);
K_THREAD_STACK_DEFINE(sensor_stack, 2048);
static struct k_thread sensor_thread;
static struct k_work_sync completion_sync;

static void alarm_handler(struct k_work *work)
{
    ARG_UNUSED(work);
    /* This is latest-value processing, not one callback per sample. */
    int temp = (int)atomic_get(&latest_temp);
    printk("%u ms: alarm check temp=%d state=%s\n",
           k_uptime_get_32(), temp, temp >= 30 ? "HOT" : "NORMAL");
}
static void report_handler(struct k_work *work)
{
    ARG_UNUSED(work);
    printk("%u ms: quiet-period report latest=%d\n",
           k_uptime_get_32(), (int)atomic_get(&latest_temp));
}
K_WORK_DEFINE(alarm_work, alarm_handler);
K_WORK_DELAYABLE_DEFINE(report_work, report_handler);

static void sensor_entry(void *a, void *b, void *c)
{
    static const int samples[] = {25, 28, 33, 34, 29, 26};
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c);
    for (size_t i = 0; i < ARRAY_SIZE(samples); ++i) {
        atomic_set(&latest_temp, samples[i]);
        printk("%u ms: sample=%d\n", k_uptime_get_32(), samples[i]);
        int r1 = k_work_submit_to_queue(&processing_queue, &alarm_work);
        int r2 = k_work_reschedule_for_queue(&processing_queue,
                                             &report_work, K_MSEC(500));
        if (r1 < 0 || r2 < 0) {
            printk("submission error alarm=%d report=%d\n", r1, r2);
        }
        k_msleep(200);
    }
}
int main(void)
{
    /* Initialize the queue before allowing the sensor producer to run. */
    k_work_queue_start(&processing_queue, processing_stack,
        K_THREAD_STACK_SIZEOF(processing_stack), 5, NULL);
    k_tid_t tid = k_thread_create(&sensor_thread, sensor_stack,
        K_THREAD_STACK_SIZEOF(sensor_stack), sensor_entry,
        NULL, NULL, NULL, 2, 0, K_NO_WAIT);
    int ret = k_thread_join(tid, K_SECONDS(5));
    if (ret != 0) { printk("sensor join=%d\n", ret); return 0; }
    /* Allow the final report's original timeout to expire naturally. */
    k_msleep(600);
    (void)k_work_flush(&alarm_work, &completion_sync);
    (void)k_work_flush_delayable(&report_work, &completion_sync);
    printk("finite Day 3 sensor demonstration complete\n");
    return 0;
}
