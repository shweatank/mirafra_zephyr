/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
int main(void)
{
    for (int i=0; i<5; ++i) {
        printk("heartbeat=%d period=%d ms\n", i, CONFIG_TD_PERIOD_MS);
        k_msleep(CONFIG_TD_PERIOD_MS);
    }
    return 0;
}
