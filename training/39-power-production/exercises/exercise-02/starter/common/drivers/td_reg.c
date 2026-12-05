/* SPDX-License-Identifier: Apache-2.0 */
#define DT_DRV_COMPAT techdhaba_training_register
#include "td_reg.h"
#include <errno.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/kernel.h>
#include <zephyr/pm/device.h>
#include <zephyr/pm/device_runtime.h>
struct td_cfg {
    struct i2c_dt_spec bus;
};
struct td_data {
    struct k_mutex lock;
    uint32_t reads;
};
static int read_sample(const struct device *dev, uint8_t *value)
{
    if (value == NULL)
        return -EINVAL;
    const struct td_cfg *cfg = dev->config;
    struct td_data *data = dev->data;
    int rc = k_mutex_lock(&data->lock, K_FOREVER);
    if (rc)
        return rc;
    rc = pm_device_runtime_get(dev);
    if (!rc) {
        uint8_t tmp;
        rc = i2c_reg_read_byte_dt(&cfg->bus, 0x01, &tmp);
        int put_rc = pm_device_runtime_put(dev);
        if (!rc)
            rc = put_rc;
        if (!rc) {
            *value = tmp;
            data->reads++;
        }
    }
    k_mutex_unlock(&data->lock);
    return rc;
}
static int __unused td_pm(const struct device *dev, enum pm_device_action action)
{
    ARG_UNUSED(dev);
    /* The synthetic device has no physical rail. Add real hardware actions in a port. */
    return (action == PM_DEVICE_ACTION_SUSPEND || action == PM_DEVICE_ACTION_RESUME) ? 0 : -ENOTSUP;
}
static int td_init(const struct device *dev)
{
    const struct td_cfg *cfg = dev->config;
    struct td_data *data = dev->data;
    if (!i2c_is_ready_dt(&cfg->bus))
        return -ENODEV;
    k_mutex_init(&data->lock);
    return IS_ENABLED(CONFIG_PM_DEVICE_RUNTIME) ? pm_device_runtime_enable(dev) : 0;
}
static const struct td_reg_api api = {.read = read_sample};
#define TD_DEFINE(inst)                                                                            \
    static const struct td_cfg cfg_##inst = {.bus = I2C_DT_SPEC_INST_GET(inst)};                   \
    static struct td_data data_##inst;                                                             \
    PM_DEVICE_DT_INST_DEFINE(inst, td_pm);                                                         \
    DEVICE_DT_INST_DEFINE(inst, td_init, PM_DEVICE_DT_INST_GET(inst), &data_##inst, &cfg_##inst,   \
                          POST_KERNEL, 90, &api);
DT_INST_FOREACH_STATUS_OKAY(TD_DEFINE)
