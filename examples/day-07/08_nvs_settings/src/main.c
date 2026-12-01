/* SPDX-License-Identifier: Apache-2.0 */
#include "td_store.h"
#include <zephyr/kernel.h>
int main(void)
{
    struct app_cfg cfg;
    int rc = td_store_init();
    if (rc) {
        printk("mount failed %d\n", rc);
        return 0;
    }
    rc = td_store_load(&cfg);
    if (rc) {
        printk("load failed %d\n", rc);
        return 0;
    }
    printk("restored schema=%u threshold=%d period=%u\n", cfg.schema, cfg.threshold_mC,
           cfg.period_ms);
    cfg.period_ms = (cfg.period_ms == 1000) ? 2000 : 1000; /* Change one config value per boot. */
    rc = td_store_save(&cfg);
    printk("save period=%u rc=%d; reboot to verify\n", cfg.period_ms, rc);
    return 0;
}
