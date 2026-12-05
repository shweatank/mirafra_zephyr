/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/ztest.h>
#include <errno.h>
#include <string.h>
#include "td_gpio_hw.h"

struct access {
    uint32_t offset;
    uint32_t value;
    bool write;
};
static struct {
    uint32_t reg[7];
    struct access log[24];
    unsigned int count;
} fake;

static uint32_t model_read(void *context, uint32_t offset)
{
    ARG_UNUSED(context);
    zassert_true(fake.count < ARRAY_SIZE(fake.log));
    fake.log[fake.count++] = (struct access){offset, fake.reg[offset / 4], false};
    return fake.reg[offset / 4];
}

static void model_write(void *context, uint32_t offset, uint32_t value)
{
    ARG_UNUSED(context);
    zassert_true(fake.count < ARRAY_SIZE(fake.log));
    fake.log[fake.count++] = (struct access){offset, value, true};
    if (offset == TD_BSRR) {
        /* Model BSRR's effect on ODR. Reading IDR remains a separate input. */
        fake.reg[TD_ODR / 4] = (fake.reg[TD_ODR / 4] & ~(value >> 16)) | (value & 0xffffu);
    } else {
        fake.reg[offset / 4] = value;
    }
}

static const struct td_gpio_io io = {model_read, model_write, NULL};

static void before(void *fixture)
{
    ARG_UNUSED(fixture);
    memset(&fake, 0, sizeof(fake));
}

ZTEST(gpio_core, test_set_pd12_preserves_other_outputs)
{
    fake.reg[TD_ODR / 4] = 0x00a5;
    td_gpio_hw_write(&io, BIT(12), BIT(12));
    zassert_equal(fake.count, 1);
    zassert_equal(fake.log[0].offset, TD_BSRR);
    zassert_equal(fake.log[0].value, 0x00001000);
    zassert_equal(fake.reg[TD_ODR / 4], 0x10a5);
}

ZTEST(gpio_core, test_clear_pd12_preserves_other_outputs)
{
    fake.reg[TD_ODR / 4] = 0xffff;
    td_gpio_hw_write(&io, BIT(12), 0);
    zassert_equal(fake.log[0].value, 0x10000000);
    zassert_equal(fake.reg[TD_ODR / 4], 0xefff);
}

ZTEST(gpio_core, test_masked_write_sets_and_clears_in_one_access)
{
    fake.reg[TD_ODR / 4] = BIT(13) | BIT(2);
    td_gpio_hw_write(&io, BIT(12) | BIT(13), BIT(12) | BIT(15));
    zassert_equal(fake.count, 1);
    zassert_equal(fake.log[0].value, 0x20001000);
    zassert_equal(fake.reg[TD_ODR / 4], BIT(12) | BIT(2));
}

ZTEST(gpio_core, test_zero_mask_does_not_access_hardware)
{
    td_gpio_hw_write(&io, 0, 0xffff);
    td_gpio_hw_toggle(&io, 0);
    zassert_equal(fake.count, 0);
}

ZTEST(gpio_core, test_toggle_changes_only_the_selected_pin)
{
    fake.reg[TD_ODR / 4] = BIT(12) | BIT(4);
    td_gpio_hw_toggle(&io, BIT(12));
    zassert_equal(fake.log[0].offset, TD_ODR);
    zassert_equal(fake.log[1].offset, TD_BSRR);
    zassert_equal(fake.reg[TD_ODR / 4], BIT(4));
    td_gpio_hw_toggle(&io, BIT(12));
    zassert_equal(fake.reg[TD_ODR / 4], BIT(12) | BIT(4));
}

ZTEST(gpio_core, test_read_uses_idr)
{
    fake.reg[TD_IDR / 4] = 1;
    fake.reg[TD_ODR / 4] = 0x1000;
    zassert_equal(td_gpio_hw_read(&io), 1);
    zassert_equal(fake.log[0].offset, TD_IDR);
}

ZTEST(gpio_core, test_output_preloads_latch_before_mode)
{
    zassert_ok(td_gpio_hw_configure(&io, 12, TD_OUTPUT, TD_NO_PULL, 1));
    zassert_equal(fake.log[0].offset, TD_BSRR);
    zassert_equal(fake.log[0].value, BIT(12));
    zassert_equal(fake.log[fake.count - 1].offset, TD_MODER);
    zassert_true(fake.log[fake.count - 1].write);
    zassert_equal(fake.reg[TD_MODER / 4] & (3u << 24), 1u << 24);
}

ZTEST(gpio_core, test_input_configuration_preserves_neighbor_pins)
{
    fake.reg[TD_MODER / 4] = 0xa5a5a5a5;
    fake.reg[TD_PUPDR / 4] = 0x5a5a5a5a;
    zassert_ok(td_gpio_hw_configure(&io, 0, TD_INPUT, TD_PULL_DOWN, -1));
    zassert_equal(fake.reg[TD_MODER / 4], 0xa5a5a5a4);
    zassert_equal(fake.reg[TD_PUPDR / 4], 0x5a5a5a5a);
}

ZTEST(gpio_core, test_output_type_and_speed_affect_only_its_fields)
{
    fake.reg[TD_OTYPER / 4] = 0xffff;
    fake.reg[TD_OSPEEDR / 4] = 0xffffffff;
    zassert_ok(td_gpio_hw_configure(&io, 12, TD_OUTPUT, TD_NO_PULL, -1));
    zassert_equal(fake.reg[TD_OTYPER / 4], 0xefff);
    zassert_equal(fake.reg[TD_OSPEEDR / 4], 0xfcffffff);
}

ZTEST(gpio_core, test_invalid_pin_has_no_side_effect)
{
    zassert_equal(td_gpio_hw_configure(&io, 16, TD_OUTPUT, TD_NO_PULL, 0), -EINVAL);
    zassert_equal(fake.count, 0);
}

ZTEST(gpio_core, test_invalid_configuration_has_no_side_effect)
{
    zassert_equal(td_gpio_hw_configure(&io, 0, TD_INPUT, TD_PULL_UP, 1), -EINVAL);
    zassert_equal(td_gpio_hw_configure(&io, 0, 2, TD_NO_PULL, -1), -EINVAL);
    zassert_equal(td_gpio_hw_configure(&io, 0, TD_OUTPUT, 3, -1), -EINVAL);
    zassert_equal(fake.count, 0);
}

ZTEST(gpio_core, test_disconnect_selects_analog_and_no_pull)
{
    fake.reg[TD_MODER / 4] = 0;
    fake.reg[TD_PUPDR / 4] = 0xffffffff;
    zassert_ok(td_gpio_hw_configure(&io, 0, TD_DISCONNECTED, TD_NO_PULL, -1));
    zassert_equal(fake.reg[TD_MODER / 4], 3);
    zassert_equal(fake.reg[TD_PUPDR / 4], 0xfffffffc);
}

ZTEST_SUITE(gpio_core, NULL, NULL, before, NULL, NULL);
