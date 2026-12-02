/* SPDX-License-Identifier: Apache-2.0 */
#include "td_policy.h"
#include <zephyr/kernel.h>
#include <zephyr/sys/atomic.h>
static atomic_t last_progress, seen;
static void worker(void *a, void *b, void *c)
{
    ARG_UNUSED(a);
    ARG_UNUSED(b);
    ARG_UNUSED(c);
    for (int i = 0; i < 3; i++) {
        atomic_set(&last_progress, (uint32_t)k_uptime_get_32());
        atomic_set(&seen, 1);
        k_msleep(100);
    }
    /* Deliberately stop progress. The supervisor must eventually withhold feeding. */
}
K_THREAD_DEFINE(worker_tid, 1024, worker, NULL, NULL, NULL, 5, 0, 0);
int main(void)
{
    for (int i = 0; i < 8; i++) {
        k_msleep(100);
        uint32_t now = k_uptime_get_32();
        bool healthy =
            atomic_get(&seen) && td_heartbeat_fresh(now, (uint32_t)atomic_get(&last_progress), 250);
        printk("supervisor %s at %u ms\n",
               healthy ? "would feed watchdog" : "withholds watchdog feed", now);
    }
    return 0;
}
