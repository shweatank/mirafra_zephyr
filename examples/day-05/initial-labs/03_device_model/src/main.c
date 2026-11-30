/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/sys/printk.h>
#include <errno.h>
#include "demo.h"

int main(void)
{
    const struct device *dev = DEVICE_DT_GET(DT_NODELABEL(demo0));
    if (!device_is_ready(dev)) {
        printk("Demo device not ready\n");
        return -ENODEV;
    }
    uint32_t value;
    int ret = demo_read(dev, &value);
    if (ret != 0) { return ret; }
    printk("Initial value: %u\n", value);
    ret = demo_write(dev, 42);
    if (ret != 0) { return ret; }
    ret = demo_read(dev, &value);
    if (ret != 0) { return ret; }
    printk("Updated value: %u\n", value);
    return value == 42 ? 0 : -EIO;
}
