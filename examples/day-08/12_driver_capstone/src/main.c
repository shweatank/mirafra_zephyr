/* SPDX-License-Identifier: Apache-2.0 */
#include "td_policy.h"
#include "td_reg.h"
#include <errno.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/atomic.h>
static const struct device *source = DEVICE_DT_GET(DT_NODELABEL(td_reg0));
struct reading {
    uint32_t seq;
    uint8_t value;
};
K_MSGQ_DEFINE(readings, sizeof(struct reading), 4, 4);
static atomic_t dropped, errors;
static K_SEM_DEFINE(ready, 0, 1);
static void producer(void *a, void *b, void *c)
{
    ARG_UNUSED(a);
    ARG_UNUSED(b);
    ARG_UNUSED(c);
    k_sem_take(&ready, K_FOREVER);
    for (uint32_t seq = 1; seq <= 10; seq++) {
        struct reading r = {.seq = seq};
        int rc = -EIO;
        for (unsigned int n = 1; n <= 3; n++) {
            rc = td_reg_read(source, &r.value);
            if (!td_should_retry(rc, n, 3))
                break;
            k_msleep(5 * n);
        }
        if (rc)
            atomic_inc(&errors);
        else if (k_msgq_put(&readings, &r, K_NO_WAIT))
            atomic_inc(&dropped);
        k_msleep(10);
    }
}
K_THREAD_DEFINE(producer_tid, 1536, producer, NULL, NULL, NULL, 5, 0, 0);
int main(void)
{
    if (!device_is_ready(source)) {
        printk("source not ready\n");
        return 0;
    }
    k_sem_give(&ready);
    for (;;) {
        struct reading r;
        int rc = k_msgq_get(&readings, &r, K_MSEC(200));
        if (rc)
            break;
        printk("sample seq=%u value=%u\n", r.seq, r.value);
    }
    k_thread_join(producer_tid, K_FOREVER);
    printk("capstone errors=%ld dropped=%ld\n", (long)atomic_get(&errors),
           (long)atomic_get(&dropped));
    return 0;
}
