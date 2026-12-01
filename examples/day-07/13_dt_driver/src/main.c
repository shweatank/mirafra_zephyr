/* SPDX-License-Identifier: Apache-2.0 */
#include <errno.h>
#include <zephyr/device.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/kernel.h>
#define TD_NODE DT_NODELABEL(td_monitor)
struct td_cfg {
    const struct device *bus;
};
struct td_data {
    uint32_t reads;
};
struct td_api {
    int (*read)(const struct device *, uint32_t *);
};
static int td_read(const struct device *dev, uint32_t *value)
{
    struct td_data *data = dev->data;
    *value = ++data->reads;
    return 0;
}
static const struct td_cfg cfg = {.bus = DEVICE_DT_GET(DT_BUS(TD_NODE))};
static struct td_data data;
static const struct td_api api = {.read = td_read};
static int td_init(const struct device *dev)
{
    const struct td_cfg *c = dev->config;
    return device_is_ready(c->bus) ? 0 : -ENODEV;
}
DEVICE_DT_DEFINE(TD_NODE, td_init, NULL, &data, &cfg, POST_KERNEL, 90, &api);
int main(void)
{
    const struct device *dev = DEVICE_DT_GET(TD_NODE);
    uint32_t value;
    if (!device_is_ready(dev)) {
        printk("td_monitor init failed; check parent bus priority\n");
        return 0;
    }
    const struct td_api *ops = dev->api;
    int rc = ops->read(dev, &value);
    printk("DT driver read rc=%d virtual_count=%u\n", rc, value);
    return 0;
}
