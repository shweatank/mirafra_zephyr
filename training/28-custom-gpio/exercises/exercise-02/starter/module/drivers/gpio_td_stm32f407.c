/* SPDX-License-Identifier: Apache-2.0 */
#define DT_DRV_COMPAT techdhaba_stm32f407_gpio

#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/gpio/gpio_utils.h>
#include <zephyr/drivers/clock_control/stm32_clock_control.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/sys_io.h>
#include <errno.h>
#include "td_gpio_hw.h"

struct td_gpio_config {
    struct gpio_driver_config common; /* Zephyr requires this first. */
    uintptr_t base;
    const struct device *clock;
    struct stm32_pclken gate;
};

struct td_gpio_data {
    struct gpio_driver_data common; /* Holds Zephyr's active-low mask. */
    struct k_spinlock lock;
    struct td_gpio_io io;
    uint16_t outputs;
};

static uint32_t mmio_read(void *context, uint32_t offset)
{
    const struct td_gpio_config *cfg = context;
    return sys_read32(cfg->base + offset);
}

static void mmio_write(void *context, uint32_t offset, uint32_t value)
{
    const struct td_gpio_config *cfg = context;
    sys_write32(value, cfg->base + offset);
}

static int td_pin_configure(const struct device *dev, gpio_pin_t pin, gpio_flags_t flags)
{
    const struct td_gpio_config *cfg = dev->config;
    struct td_gpio_data *data = dev->data;
    const gpio_flags_t supported = GPIO_ACTIVE_LOW | GPIO_INPUT | GPIO_OUTPUT |
                                   GPIO_OUTPUT_INIT_LOW | GPIO_OUTPUT_INIT_HIGH | GPIO_PULL_UP |
                                   GPIO_PULL_DOWN;
    if (pin > 15 || !(cfg->common.port_pin_mask & BIT(pin))) {
        return -EINVAL;
    }
    if ((flags & ~supported) || ((flags & GPIO_INPUT) && (flags & GPIO_OUTPUT))) {
        return -ENOTSUP;
    }
    if ((flags & (GPIO_PULL_UP | GPIO_PULL_DOWN)) == (GPIO_PULL_UP | GPIO_PULL_DOWN) ||
        (flags & (GPIO_OUTPUT_INIT_LOW | GPIO_OUTPUT_INIT_HIGH)) ==
            (GPIO_OUTPUT_INIT_LOW | GPIO_OUTPUT_INIT_HIGH)) {
        return -EINVAL;
    }
    enum td_gpio_mode mode = (flags & GPIO_OUTPUT)  ? TD_OUTPUT
                             : (flags & GPIO_INPUT) ? TD_INPUT
                                                    : TD_DISCONNECTED;
    enum td_gpio_pull pull = (flags & GPIO_PULL_UP)     ? TD_PULL_UP
                             : (flags & GPIO_PULL_DOWN) ? TD_PULL_DOWN
                                                        : TD_NO_PULL;
    int initial = (flags & GPIO_OUTPUT_INIT_HIGH) ? 1 : (flags & GPIO_OUTPUT_INIT_LOW) ? 0 : -1;

    k_spinlock_key_t key = k_spin_lock(&data->lock);
    int rc = td_gpio_hw_configure(&data->io, pin, mode, pull, initial);
    if (!rc) {
        data->outputs &= (uint16_t)~BIT(pin);
        if (mode == TD_OUTPUT) {
            data->outputs |= (uint16_t)BIT(pin);
        }
    }
    k_spin_unlock(&data->lock, key);
    return rc;
}

static int td_port_get_raw(const struct device *dev, gpio_port_value_t *value)
{
    if (!value) {
        return -EINVAL;
    }
    const struct td_gpio_config *cfg = dev->config;
    struct td_gpio_data *data = dev->data;
    *value = td_gpio_hw_read(&data->io) & cfg->common.port_pin_mask;
    return 0;
}

static int change_outputs(const struct device *dev, gpio_port_pins_t pins, gpio_port_value_t value,
                          bool toggle)
{
    const struct td_gpio_config *cfg = dev->config;
    struct td_gpio_data *data = dev->data;
    if (pins & ~cfg->common.port_pin_mask) {
        return -EINVAL;
    }
    k_spinlock_key_t key = k_spin_lock(&data->lock);
    int rc = 0;
    if (pins & ~data->outputs) {
        rc = -EACCES; /* Configure a pin as output before writing it. */
    } else if (toggle) {
        td_gpio_hw_toggle(&data->io, (uint16_t)pins);
    } else {
        td_gpio_hw_write(&data->io, (uint16_t)pins, (uint16_t)value);
    }
    k_spin_unlock(&data->lock, key);
    return rc;
}

static int td_set_masked(const struct device *dev, gpio_port_pins_t mask, gpio_port_value_t value)
{
    return change_outputs(dev, mask, value, false);
}

static int td_set_bits(const struct device *dev, gpio_port_pins_t pins)
{
    return change_outputs(dev, pins, pins, false);
}

static int td_clear_bits(const struct device *dev, gpio_port_pins_t pins)
{
    return change_outputs(dev, pins, 0, false);
}

static int td_toggle_bits(const struct device *dev, gpio_port_pins_t pins)
{
    return change_outputs(dev, pins, 0, true);
}

static int td_interrupt_configure(const struct device *dev, gpio_pin_t pin, enum gpio_int_mode mode,
                                  enum gpio_int_trig trigger)
{
    ARG_UNUSED(dev);
    ARG_UNUSED(pin);
    ARG_UNUSED(trigger);
    return mode == GPIO_INT_MODE_DISABLED ? 0 : -ENOTSUP;
}

static DEVICE_API(gpio, td_gpio_api) = {
    .pin_configure = td_pin_configure,
    .port_get_raw = td_port_get_raw,
    .port_set_masked_raw = td_set_masked,
    .port_set_bits_raw = td_set_bits,
    .port_clear_bits_raw = td_clear_bits,
    .port_toggle_bits = td_toggle_bits,
    .pin_interrupt_configure = td_interrupt_configure,
};

static int td_gpio_init(const struct device *dev)
{
    const struct td_gpio_config *cfg = dev->config;
    struct td_gpio_data *data = dev->data;
    if (!device_is_ready(cfg->clock)) {
        return -ENODEV;
    }
    data->io = (struct td_gpio_io){mmio_read, mmio_write, (void *)cfg};
    /* Enable the port clock. Preserve unrelated pins and existing pin muxing. */
    return clock_control_on(cfg->clock, (clock_control_subsys_t)&cfg->gate);
}

#define TD_GPIO_DEFINE(n)                                                                          \
    BUILD_ASSERT(DT_INST_NUM_CLOCKS(n) == 1, "One GPIO clock gate required");                      \
    static struct td_gpio_data td_data_##n;                                                        \
    static const struct td_gpio_config td_config_##n = {                                           \
        .common = {.port_pin_mask = GPIO_PORT_PIN_MASK_FROM_DT_INST(n)},                           \
        .base = DT_INST_REG_ADDR(n),                                                               \
        .clock = DEVICE_DT_GET(DT_INST_CLOCKS_CTLR(n)),                                            \
        .gate = STM32_CLOCK_INFO(0, DT_DRV_INST(n)),                                               \
    };                                                                                             \
    DEVICE_DT_INST_DEFINE(n, td_gpio_init, NULL, &td_data_##n, &td_config_##n, PRE_KERNEL_1,       \
                          CONFIG_TD_GPIO_INIT_PRIORITY, &td_gpio_api);

DT_INST_FOREACH_STATUS_OKAY(TD_GPIO_DEFINE)
