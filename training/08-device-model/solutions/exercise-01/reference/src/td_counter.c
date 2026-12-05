#define DT_DRV_COMPAT techdhaba_virtual_counter
#include <zephyr/device.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/atomic.h>
#include "td_counter.h"
#include <errno.h>
struct td_config { int initial; };
struct td_data { atomic_t value; };
static int td_init(const struct device *dev)
{
    const struct td_config *cfg = dev->config;
    struct td_data *data = dev->data;
    atomic_set(&data->value, cfg->initial);
    return 0;
}
static int td_read(const struct device *dev, int *out)
{
    if (out == NULL) { return -EINVAL; }
    struct td_data *data = dev->data;
    *out = atomic_get(&data->value);
    return 0;
}
static const struct td_counter_api api = { .read = td_read };
#define TD_DEFINE(inst) \
    static struct td_data data_##inst; \
    static const struct td_config cfg_##inst = { .initial = DT_INST_PROP(inst, initial_value) }; \
    DEVICE_DT_INST_DEFINE(inst, td_init, NULL, &data_##inst, &cfg_##inst, POST_KERNEL, 90, &api);
DT_INST_FOREACH_STATUS_OKAY(TD_DEFINE)
