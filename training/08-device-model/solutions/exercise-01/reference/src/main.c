#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/sys/printk.h>
#include "td_counter.h"
int main(void)
{
    const struct device *dev = DEVICE_DT_GET(DT_NODELABEL(td0));
    if (!device_is_ready(dev)) { printk("driver not ready\n"); return 1; }
    int value;
    int rc = td_counter_read(dev, &value);
    if (rc) { printk("read=%d\n", rc); return 1; }
    printk("virtual counter=%d\n", value);
    return value == 9 ? 0 : 1;
}
