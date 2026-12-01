/* SPDX-License-Identifier: Apache-2.0 */
#include "td_ble.h"
#include <zephyr/kernel.h>
int main(void)
{
    int rc = td_ble_start();
    if (rc) {
        printk("BLE init %d\n", rc);
        return 0;
    }
    struct reading r = {.temp_mC = -1250};
    for (;;) {
        r.seq++;
        rc = td_ble_publish(&r);
        printk("notify seq=%u rc=%d\n", r.seq, rc);
        k_sleep(K_SECONDS(1));
    }
}
