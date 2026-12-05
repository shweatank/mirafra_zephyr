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
    const struct device *second=DEVICE_DT_GET(DT_NODELABEL(td1));
    if (!device_is_ready(second)) { return 1; }
    int other;
    rc=td_counter_read(second,&other);
    printk("second counter=%d rc=%d\n",other,rc);
    return value==7 && !rc && other==100 ? 0 : 1;
}
