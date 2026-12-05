/* SPDX-License-Identifier: Apache-2.0 */
#include "td_reg.h"
#include "td_reg_emul.h"
#include <zephyr/drivers/emul.h>
#include <errno.h>
#include <zephyr/kernel.h>
#include <zephyr/pm/device.h>
int main(void)
{
    const struct device *dev = DEVICE_DT_GET(DT_NODELABEL(td_reg0));
    if (!device_is_ready(dev)) {
        printk("driver not ready\n");
        return 0;
    }
    for (int i = 0; i < 3; i++) {
        if (i==1) { td_emul_fail_next(EMUL_DT_GET(DT_NODELABEL(td_reg0)),-EIO); }
        uint8_t v;
        int rc = td_reg_read(dev, &v);
        enum pm_device_state state;
        int state_rc = pm_device_state_get(dev, &state);
        printk("read rc=%d value=%u PM rc=%d state=%d\n", rc, rc ? 0 : v, state_rc,
               state_rc ? -1 : (int)state);
    }
    return 0;
}
