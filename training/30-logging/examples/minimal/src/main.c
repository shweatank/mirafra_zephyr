/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/logging/log.h>
LOG_MODULE_REGISTER(td_lab, LOG_LEVEL_DBG);
int main(void)
{
    LOG_INF("monitor starts");
    LOG_DBG("threshold=%d", 30000);
    LOG_WRN("synthetic sensor unavailable");
    k_msleep(100);
    return 0;
}
