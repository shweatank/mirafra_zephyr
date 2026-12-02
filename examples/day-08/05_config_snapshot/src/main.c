/* SPDX-License-Identifier: Apache-2.0 */
#include "td_policy.h"
#include <errno.h>
#include <zephyr/kernel.h>
static K_MUTEX_DEFINE(settings_lock);
static struct td_settings current = {100, 42};
static int replace_settings(const struct td_settings *next)
{
    if (!td_settings_valid(next))
        return -EINVAL;
    k_mutex_lock(&settings_lock, K_FOREVER);
    current = *next;
    k_mutex_unlock(&settings_lock);
    return 0;
}
static struct td_settings snapshot(void)
{
    struct td_settings copy;
    k_mutex_lock(&settings_lock, K_FOREVER);
    copy = current;
    k_mutex_unlock(&settings_lock);
    return copy;
}
static void reader(void *a, void *b, void *c)
{
    ARG_UNUSED(a);
    ARG_UNUSED(b);
    ARG_UNUSED(c);
    for (int i = 0; i < 6; i++) {
        struct td_settings c = snapshot();
        printk("snapshot period=%u threshold=%d\n", c.period_ms, c.threshold);
        k_msleep(10);
    }
}
K_THREAD_DEFINE(reader_tid, 1024, reader, NULL, NULL, NULL, 5, 0, 0);
int main(void)
{
    struct td_settings a = {200, 17}, bad = {0, 999};
    printk("valid update=%d invalid update=%d\n", replace_settings(&a), replace_settings(&bad));
    k_thread_join(reader_tid, K_FOREVER);
    return 0;
}
