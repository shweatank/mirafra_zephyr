/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/ztest.h>
#include "td_uart_hw.h"
#include <errno.h>
#include <string.h>

struct access {
    bool write;
    uint32_t offset;
    uint32_t value;
};
struct fake_uart {
    uint32_t registers[6];
    struct access accesses[32];
    size_t count;
    bool sr_seen;
};
static struct fake_uart fake;

static void record(bool write, uint32_t offset, uint32_t value)
{
    zassert_true(fake.count < ARRAY_SIZE(fake.accesses));
    fake.accesses[fake.count++] = (struct access){write, offset, value};
}

static uint32_t fake_read(void *context, uint32_t offset)
{
    struct fake_uart *hw = context;
    uint32_t value = hw->registers[offset / 4];
    record(false, offset, value);
    if (offset == TD_SR) {
        hw->sr_seen = true;
    } else if (offset == TD_DR) {
        /* RXNE clears on DR read. Errors clear only for the SR->DR sequence. */
        hw->registers[TD_SR / 4] &= ~TD_SR_RXNE;
        if (hw->sr_seen) {
            hw->registers[TD_SR / 4] &= ~TD_SR_ERRORS;
        }
        hw->sr_seen = false;
    }
    return value;
}

static void fake_write(void *context, uint32_t offset, uint32_t value)
{
    struct fake_uart *hw = context;
    record(true, offset, value);
    hw->registers[offset / 4] = value;
    if (offset == TD_DR) {
        hw->registers[TD_SR / 4] &= ~(TD_SR_TXE | TD_SR_TC);
    }
}

static const struct td_uart_io io = {
    .read = fake_read,
    .write = fake_write,
    .context = &fake,
};

static void before(void *fixture)
{
    ARG_UNUSED(fixture);
    memset(&fake, 0, sizeof(fake));
}

ZTEST(uart_core, test_42mhz_115200)
{
    struct td_uart_baud baud;
    zassert_ok(td_uart_baud_calculate(42000000, 115200, 20000, &baud));
    zassert_equal(baud.brr, 0x16d);
    zassert_equal(baud.actual_baud, 115068);
    zassert_equal(baud.error_ppm, 1142);
}

ZTEST(uart_core, test_16mhz_9600_rounding)
{
    struct td_uart_baud baud;
    zassert_ok(td_uart_baud_calculate(16000000, 9600, 20000, &baud));
    zassert_equal(baud.brr, 1667);
    zassert_equal(baud.actual_baud, 9598);
}

ZTEST(uart_core, test_baud_rejection_preserves_output)
{
    struct td_uart_baud baud = {.brr = 123, .actual_baud = 456, .error_ppm = 789};
    zassert_equal(td_uart_baud_calculate(42000000, 115200, 100, &baud), -ERANGE);
    zassert_equal(baud.brr, 123);
    zassert_equal(baud.actual_baud, 456);
    zassert_equal(baud.error_ppm, 789);
}

ZTEST(uart_core, test_invalid_baud_arguments)
{
    struct td_uart_baud baud;
    zassert_equal(td_uart_baud_calculate(0, 9600, 20000, &baud), -EINVAL);
    zassert_equal(td_uart_baud_calculate(42000000, 0, 20000, &baud), -EINVAL);
    zassert_equal(td_uart_baud_calculate(42000000, 9600, 1000001, &baud), -EINVAL);
    zassert_equal(td_uart_baud_calculate(42000000, 9600, 20000, NULL), -EINVAL);
}

ZTEST(uart_core, test_oversampling_and_brr_limits)
{
    struct td_uart_baud baud;
    zassert_equal(td_uart_baud_calculate(42000000, 4000000, 1000000, &baud), -ERANGE);
    zassert_equal(td_uart_baud_calculate(42000000, 100, 1000000, &baud), -ERANGE);
    zassert_ok(td_uart_baud_calculate(UINT32_MAX, UINT32_MAX / 16, 20000, &baud));
    zassert_equal(baud.brr, 16);
}

ZTEST(uart_core, test_start_disables_before_brr_and_enables_last)
{
    fake.registers[TD_SR / 4] = TD_SR_ORE | TD_SR_RXNE;
    zassert_ok(td_uart_hw_start(&io, 365));
    zassert_equal(fake.accesses[0].offset, TD_CR1);
    zassert_equal(fake.accesses[0].value, 0);
    zassert_true(fake.accesses[0].write);
    zassert_equal(fake.accesses[3].offset, TD_SR);
    zassert_false(fake.accesses[3].write);
    zassert_equal(fake.accesses[4].offset, TD_DR);
    zassert_false(fake.accesses[4].write);
    zassert_equal(fake.accesses[5].offset, TD_BRR);
    zassert_equal(fake.registers[TD_SR / 4] & TD_SR_ERRORS, 0);
    zassert_equal(fake.registers[TD_CR1 / 4],
                  TD_CR1_UE | TD_CR1_TE | TD_CR1_RE | TD_CR1_RXNEIE | TD_CR1_PEIE);
    zassert_equal(fake.registers[TD_CR2 / 4], 0);
    zassert_equal(fake.registers[TD_CR3 / 4], TD_CR3_EIE);
    zassert_equal(fake.accesses[fake.count - 1].offset, TD_CR1);
}

ZTEST(uart_core, test_invalid_start_does_not_touch_hardware)
{
    zassert_equal(td_uart_hw_start(&io, 15), -EINVAL);
    zassert_equal(td_uart_hw_start(NULL, 365), -EINVAL);
    zassert_equal(fake.count, 0);
}

ZTEST(uart_core, test_tx_wait_does_not_write_or_read_dr)
{
    fake.registers[TD_SR / 4] = TD_SR_RXNE;
    zassert_equal(td_uart_hw_try_tx(&io, 0xa5), -EAGAIN);
    zassert_equal(fake.count, 1);
    zassert_equal(fake.accesses[0].offset, TD_SR);
    zassert_equal(fake.registers[TD_SR / 4] & TD_SR_RXNE, TD_SR_RXNE);
}

ZTEST(uart_core, test_txe_is_distinct_from_wire_completion)
{
    fake.registers[TD_SR / 4] = TD_SR_TXE | TD_SR_TC;
    zassert_ok(td_uart_hw_try_tx(&io, 0x5a));
    zassert_equal(fake.registers[TD_DR / 4], 0x5a);
    zassert_false(td_uart_hw_tx_complete(&io));
    fake.registers[TD_SR / 4] = TD_SR_TXE;
    zassert_false(td_uart_hw_tx_complete(&io));
    fake.registers[TD_SR / 4] |= TD_SR_TC;
    zassert_true(td_uart_hw_tx_complete(&io));
}

ZTEST(uart_core, test_rx_reads_sr_before_dr_and_consumes_once)
{
    fake.registers[TD_SR / 4] = TD_SR_RXNE;
    fake.registers[TD_DR / 4] = 0x42;
    struct td_uart_rx_event event;
    zassert_equal(td_uart_hw_receive(&io, &event), 1);
    zassert_equal(fake.accesses[0].offset, TD_SR);
    zassert_equal(fake.accesses[1].offset, TD_DR);
    zassert_equal(fake.count, 2);
    zassert_true(event.has_byte);
    zassert_false(event.corrupt);
    zassert_equal(event.byte, 0x42);
    zassert_equal(td_uart_hw_receive(&io, &event), 0);
}

ZTEST(uart_core, test_ore_preserves_existing_rdr_byte)
{
    fake.registers[TD_SR / 4] = TD_SR_RXNE | TD_SR_ORE;
    fake.registers[TD_DR / 4] = 0x33;
    struct td_uart_rx_event event;
    zassert_equal(td_uart_hw_receive(&io, &event), 1);
    zassert_true(event.has_byte);
    zassert_false(event.corrupt);
    zassert_equal(event.byte, 0x33);
    zassert_true(event.status & TD_SR_ORE);
    zassert_equal(fake.registers[TD_SR / 4] & TD_SR_ERRORS, 0);
}

ZTEST(uart_core, test_each_corruption_flag_marks_byte_bad)
{
    const uint32_t bits[] = {TD_SR_PE, TD_SR_FE, TD_SR_NF};
    for (size_t i = 0; i < ARRAY_SIZE(bits); i++) {
        fake.registers[TD_SR / 4] = TD_SR_RXNE | bits[i];
        struct td_uart_rx_event event;
        zassert_equal(td_uart_hw_receive(&io, &event), 1);
        zassert_true(event.corrupt);
        zassert_equal(fake.registers[TD_SR / 4] & TD_SR_ERRORS, 0);
    }
}

ZTEST(uart_core, test_error_without_rxne_has_no_byte)
{
    fake.registers[TD_SR / 4] = TD_SR_ORE;
    struct td_uart_rx_event event;
    zassert_equal(td_uart_hw_receive(&io, &event), 1);
    zassert_false(event.has_byte);
    zassert_equal(fake.count, 2);
    zassert_equal(fake.registers[TD_SR / 4], 0);
}

ZTEST(uart_core, test_no_event_preserves_output_and_does_not_read_dr)
{
    struct td_uart_rx_event event = {.status = 123, .byte = 0x55, .has_byte = true};
    fake.registers[TD_SR / 4] = TD_SR_TXE | TD_SR_TC;
    zassert_equal(td_uart_hw_receive(&io, &event), 0);
    zassert_equal(event.status, 123);
    zassert_equal(event.byte, 0x55);
    zassert_true(event.has_byte);
    zassert_equal(fake.count, 1);
    zassert_equal(td_uart_hw_receive(&io, NULL), -EINVAL);
}

ZTEST_SUITE(uart_core, NULL, NULL, before, NULL, NULL);
