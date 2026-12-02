/* SPDX-License-Identifier: Apache-2.0 */
#include "td_reg.h"
#include <zephyr/kernel.h>
int main(void)
{
    const struct device *devices[] = {DEVICE_DT_GET(DT_NODELABEL(td_reg0)),
                                      DEVICE_DT_GET(DT_NODELABEL(td_reg1))};
    for (size_t i = 0; i < ARRAY_SIZE(devices); i++) {
        if (!device_is_ready(devices[i])) {
            printk("device %u not ready\n", (unsigned)i);
            continue;
        }
        uint8_t sample = 0;
        int rc = td_reg_read(devices[i], &sample);
        printk("instance=%u rc=%d sample=%u\n", (unsigned)i, rc, sample);
    }
    return 0;
}
