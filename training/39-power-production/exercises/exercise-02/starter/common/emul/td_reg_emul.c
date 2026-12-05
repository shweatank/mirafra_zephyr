/* SPDX-License-Identifier: Apache-2.0 */
#define DT_DRV_COMPAT techdhaba_training_register
#include "td_reg_emul.h"
#include <errno.h>
#include <zephyr/drivers/emul.h>
#include <zephyr/drivers/i2c_emul.h>
#include <zephyr/sys/atomic.h>
struct emul_cfg {
    uint8_t initial;
};
struct emul_data {
    atomic_t sample;
    atomic_t fail_next;
};
int td_emul_set_sample(const struct emul *emul, uint8_t value)
{
    struct emul_data *d = emul->data;
    atomic_set(&d->sample, value);
    return 0;
}
int td_emul_fail_next(const struct emul *emul, int error)
{
    if (error >= 0)
        return -EINVAL;
    struct emul_data *d = emul->data;
    atomic_set(&d->fail_next, error);
    return 0;
}
static int transfer(const struct emul *target, struct i2c_msg *msgs, int count, int addr)
{
    ARG_UNUSED(addr);
    struct emul_data *d = target->data;
    int rc = (int)atomic_set(&d->fail_next, 0);
    if (rc)
        return rc;
    if (count != 2 || msgs[0].len != 1 || (msgs[0].flags & I2C_MSG_READ) || msgs[1].len != 1 ||
        !(msgs[1].flags & I2C_MSG_READ))
        return -EIO;
    switch (msgs[0].buf[0]) {
    case 0x00:
        msgs[1].buf[0] = 0xA5;
        return 0;
    case 0x01:
        msgs[1].buf[0] = (uint8_t)atomic_get(&d->sample);
        return 0;
    default:
        return -EINVAL;
    }
}
static int emul_init(const struct emul *emul, const struct device *parent)
{
    ARG_UNUSED(parent);
    const struct emul_cfg *cfg = emul->cfg;
    struct emul_data *d = emul->data;
    atomic_set(&d->sample, cfg->initial);
    atomic_set(&d->fail_next, 0);
    return 0;
}
static const struct i2c_emul_api api = {.transfer = transfer};
#define TD_EMUL_DEFINE(inst)                                                                       \
    static struct emul_data data_##inst;                                                           \
    static const struct emul_cfg cfg_##inst = {.initial = DT_INST_PROP(inst, sample_value)};       \
    EMUL_DT_INST_DEFINE(inst, emul_init, &data_##inst, &cfg_##inst, &api, NULL);
DT_INST_FOREACH_STATUS_OKAY(TD_EMUL_DEFINE)
