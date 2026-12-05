/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
K_MUTEX_DEFINE(config_lock);
static int threshold=30000;
int main(void)
{
    int rc=k_mutex_lock(&config_lock, K_MSEC(100));
    if (rc) { return rc; }
    threshold+=2000;
    int snapshot=threshold;
    k_mutex_unlock(&config_lock);
    printk("threshold=%d\n", snapshot);
    return 0;
}
