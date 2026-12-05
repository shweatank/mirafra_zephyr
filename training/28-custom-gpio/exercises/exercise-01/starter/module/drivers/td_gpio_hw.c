/* SPDX-License-Identifier: Apache-2.0 */
#include "td_gpio_hw.h"
#include <errno.h>

static void replace_bits(const struct td_gpio_io *io, uint32_t offset, uint32_t mask,
                         uint32_t value)
{
    uint32_t old = io->read(io->context, offset);
    io->write(io->context, offset, (old & ~mask) | (value & mask));
}

void td_gpio_hw_write(const struct td_gpio_io *io, uint16_t mask, uint16_t value)
{
    if (!mask) {
        return;
    }
    uint32_t set = mask & value;
    uint32_t reset = mask & (uint16_t)~value;
    /* One BSRR write changes only the selected output-latch bits. */
    io->write(io->context, TD_BSRR, set | (reset << 16));
}

int td_gpio_hw_configure(const struct td_gpio_io *io, unsigned int pin, enum td_gpio_mode mode,
                         enum td_gpio_pull pull, int initial)
{
    if (pin > 15u || (mode != TD_INPUT && mode != TD_OUTPUT && mode != TD_DISCONNECTED) ||
        pull < TD_NO_PULL || pull > TD_PULL_DOWN || initial < -1 || initial > 1 ||
        (mode != TD_OUTPUT && initial != -1) || (mode == TD_DISCONNECTED && pull != TD_NO_PULL)) {
        return -EINVAL;
    }
    uint32_t bit = 1u << pin;
    uint32_t shift = 2u * pin;
    uint32_t field = 3u << shift;
    if (mode == TD_OUTPUT) {
        if (initial >= 0) {
            /* Preload the latch before changing the pin into an output. */
            td_gpio_hw_write(io, (uint16_t)bit, initial ? (uint16_t)bit : 0);
        }
        replace_bits(io, TD_OTYPER, bit, 0);    /* Push-pull. */
        replace_bits(io, TD_OSPEEDR, field, 0); /* Low output speed. */
    }
    replace_bits(io, TD_PUPDR, field, (uint32_t)pull << shift);
    replace_bits(io, TD_MODER, field, (uint32_t)mode << shift);
    return 0;
}

void td_gpio_hw_toggle(const struct td_gpio_io *io, uint16_t mask)
{
    if (mask) {
        uint16_t old = (uint16_t)io->read(io->context, TD_ODR);
        td_gpio_hw_write(io, mask, (uint16_t)~old);
    }
}

uint16_t td_gpio_hw_read(const struct td_gpio_io *io)
{
    return (uint16_t)io->read(io->context, TD_IDR);
}
