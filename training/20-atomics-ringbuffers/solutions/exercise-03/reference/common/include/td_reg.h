/* SPDX-License-Identifier: Apache-2.0 */
#ifndef TD_REG_H
#define TD_REG_H
#include <stdint.h>
#include <zephyr/device.h>
struct td_reg_api {
    int (*read)(const struct device *, uint8_t *);
};
/* Kernel-only custom API. This does not create a userspace syscall verifier. */
static inline int td_reg_read(const struct device *dev, uint8_t *value)
{
    const struct td_reg_api *api = dev->api;
    return api->read(dev, value);
}
#endif
