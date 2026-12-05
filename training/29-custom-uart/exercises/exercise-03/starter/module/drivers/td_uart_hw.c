/* SPDX-License-Identifier: Apache-2.0 */
#include "td_uart_hw.h"
#include <errno.h>
#include <stddef.h>

int td_uart_baud_calculate(uint32_t pclk, uint32_t baud, uint32_t max_ppm, struct td_uart_baud *out)
{
    if (!out || !pclk || !baud || max_ppm > 1000000u) {
        return -EINVAL;
    }

    /* OVER8=0: BRR represents 16*USARTDIV, hence round(PCLK/baud).
     * Use 64-bit math before addition/multiplication to avoid overflow.
     */
    uint64_t divider = ((uint64_t)pclk + baud / 2u) / baud;
    if (divider < 16u || divider > UINT16_MAX) {
        return -ERANGE;
    }
    uint64_t target = divider * baud;
    uint64_t difference = pclk > target ? pclk - target : target - pclk;
    uint64_t scaled = difference * 1000000u;
    if (scaled > (uint64_t)max_ppm * target) {
        return -ERANGE;
    }
    struct td_uart_baud result = {
        .brr = (uint16_t)divider,
        .actual_baud = (uint32_t)(((uint64_t)pclk + divider / 2u) / divider),
        .error_ppm = (uint32_t)((scaled + target / 2u) / target),
    };
    *out = result;
    return 0;
}

int td_uart_hw_start(const struct td_uart_io *io, uint16_t brr)
{
    if (!io || !io->read || !io->write || brr < 16u) {
        return -EINVAL;
    }
    /* Driver owns the entire USART: disable first, fixed 8 data/1 stop/no parity.
     * Clear stale RX/error status by SR then DR; never write SR to clear RX.
     */
    io->write(io->context, TD_CR1, 0u);
    io->write(io->context, TD_CR2, 0u);
    io->write(io->context, TD_CR3, 0u);
    (void)io->read(io->context, TD_SR);
    (void)io->read(io->context, TD_DR);
    io->write(io->context, TD_BRR, brr);
    io->write(io->context, TD_CR3, TD_CR3_EIE);
    io->write(io->context, TD_CR1, TD_CR1_UE | TD_CR1_TE | TD_CR1_RE | TD_CR1_RXNEIE | TD_CR1_PEIE);
    return 0;
}

int td_uart_hw_try_tx(const struct td_uart_io *io, uint8_t byte)
{
    /* TX reads SR but never DR, leaving RX consumption exclusively to the ISR. */
    if (!(io->read(io->context, TD_SR) & TD_SR_TXE)) {
        return -EAGAIN;
    }
    io->write(io->context, TD_DR, byte);
    return 0;
}

bool td_uart_hw_tx_complete(const struct td_uart_io *io)
{
    return (io->read(io->context, TD_SR) & TD_SR_TC) != 0u;
}

int td_uart_hw_receive(const struct td_uart_io *io, struct td_uart_rx_event *event)
{
    if (!io || !io->read || !event) {
        return -EINVAL;
    }
    uint32_t status = io->read(io->context, TD_SR);
    if (!(status & (TD_SR_RXNE | TD_SR_ERRORS))) {
        return 0;
    }
    /* RM0090: read SR, then DR. A DR read consumes RXNE and clears errors.
     * ORE alone does not invalidate the previous byte still stored in RDR.
     */
    uint32_t value = io->read(io->context, TD_DR);
    struct td_uart_rx_event result = {
        .status = status,
        .byte = (uint8_t)value,
        .has_byte = (status & TD_SR_RXNE) != 0u,
        .corrupt = (status & (TD_SR_PE | TD_SR_FE | TD_SR_NF)) != 0u,
    };
    *event = result;
    return 1;
}
