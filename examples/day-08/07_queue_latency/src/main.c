/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
struct sample {
    uint32_t start;
};
K_MSGQ_DEFINE(queue, sizeof(struct sample), 8, 4);
static uint32_t min_cycles = UINT32_MAX, max_cycles;
static uint64_t sum;
static unsigned int count;
static void receiver(void *a, void *b, void *c)
{
    ARG_UNUSED(a);
    ARG_UNUSED(b);
    ARG_UNUSED(c);
    for (int i = 0; i < 20; i++) {
        struct sample s;
        k_msgq_get(&queue, &s, K_FOREVER);
        uint32_t delta = k_cycle_get_32() - s.start; /* Valid for one wrap interval. */
        min_cycles = MIN(min_cycles, delta);
        max_cycles = MAX(max_cycles, delta);
        sum += delta;
        count++;
    }
}
K_THREAD_DEFINE(receiver_tid, 1024, receiver, NULL, NULL, NULL, 5, 0, 0);
int main(void)
{
    for (int i = 0; i < 20; i++) {
        struct sample s = {k_cycle_get_32()};
        k_msgq_put(&queue, &s, K_FOREVER);
        k_msleep(1);
    }
    k_thread_join(receiver_tid, K_FOREVER);
    printk("samples=%u cycles min=%u max=%u mean=%u\n", count, min_cycles, max_cycles,
           (uint32_t)(sum / count));
    printk("max_us=%llu (scheduler + queue + instrumentation, not ISR latency)\n",
           (unsigned long long)k_cyc_to_us_floor64(max_cycles));
    return 0;
}
