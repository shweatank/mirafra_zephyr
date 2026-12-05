/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
static void worker(void *a, void *b, void *c)
{
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c);
    printk("worker starts priority=%d\n", k_thread_priority_get(k_current_get()));
    k_busy_wait(20000); /* A bounded CPU burst for this scheduling experiment. */
    printk("worker finishes CPU burst\n");
}
K_THREAD_DEFINE(worker_id, 1024, worker, NULL, NULL, NULL, K_PRIO_COOP(0), 0, 10);
int main(void)
{
    for (int i=0; i<5; ++i) {
        printk("main tick=%d at=%lld\n", i, (long long)k_uptime_get());
        k_msleep(10);
    }
    return 0;
}
