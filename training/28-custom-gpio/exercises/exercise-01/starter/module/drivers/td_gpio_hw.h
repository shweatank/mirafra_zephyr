/* SPDX-License-Identifier: Apache-2.0 */
#ifndef TD_GPIO_HW_H
#define TD_GPIO_HW_H

#include <stdint.h>

#define TD_MODER 0x00u
#define TD_OTYPER 0x04u
#define TD_OSPEEDR 0x08u
#define TD_PUPDR 0x0cu
#define TD_IDR 0x10u
#define TD_ODR 0x14u
#define TD_BSRR 0x18u

enum td_gpio_mode { TD_INPUT = 0, TD_OUTPUT = 1, TD_DISCONNECTED = 3 };
enum td_gpio_pull { TD_NO_PULL = 0, TD_PULL_UP = 1, TD_PULL_DOWN = 2 };

/* Production uses MMIO. Native tests model the same register accesses. */
struct td_gpio_io {
    uint32_t (*read)(void *context, uint32_t offset);
    void (*write)(void *context, uint32_t offset, uint32_t value);
    void *context;
};

/* initial: -1 preserves the latch, 0/1 initializes an output before enabling it.
 * Caller serializes register read-modify-write sequences.
 */
int td_gpio_hw_configure(const struct td_gpio_io *io, unsigned int pin, enum td_gpio_mode mode,
                         enum td_gpio_pull pull, int initial);
void td_gpio_hw_write(const struct td_gpio_io *io, uint16_t mask, uint16_t value);
void td_gpio_hw_toggle(const struct td_gpio_io *io, uint16_t mask);
uint16_t td_gpio_hw_read(const struct td_gpio_io *io);

#endif
