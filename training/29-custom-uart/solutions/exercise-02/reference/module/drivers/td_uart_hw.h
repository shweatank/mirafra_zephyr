/* SPDX-License-Identifier: Apache-2.0 */
#ifndef TECHDHABA_TD_UART_HW_H
#define TECHDHABA_TD_UART_HW_H

/* STM32F407's legacy SR/DR register layout, RM0090 USART chapter.
 * These offsets must not be reused for STM32 families with ISR/RDR/TDR/ICR.
 */
#include <stdbool.h>
#include <stdint.h>

#define TD_SR 0x00u
#define TD_DR 0x04u
#define TD_BRR 0x08u
#define TD_CR1 0x0cu
#define TD_CR2 0x10u
#define TD_CR3 0x14u

#define TD_SR_PE (1u << 0)
#define TD_SR_FE (1u << 1)
#define TD_SR_NF (1u << 2)
#define TD_SR_ORE (1u << 3)
#define TD_SR_RXNE (1u << 5)
#define TD_SR_TC (1u << 6)
#define TD_SR_TXE (1u << 7)
#define TD_SR_ERRORS (TD_SR_PE | TD_SR_FE | TD_SR_NF | TD_SR_ORE)
#define TD_CR1_RE (1u << 2)
#define TD_CR1_TE (1u << 3)
#define TD_CR1_RXNEIE (1u << 5)
#define TD_CR1_PEIE (1u << 8)
#define TD_CR1_UE (1u << 13)
#define TD_CR3_EIE (1u << 0)

/* The hardware backend uses sys_read32/sys_write32. The test backend models
 * SR/DR side effects and records access order. Both execute this same core.
 */
struct td_uart_io {
    uint32_t (*read)(void *context, uint32_t offset);
    void (*write)(void *context, uint32_t offset, uint32_t value);
    void *context;
};

struct td_uart_baud {
    uint16_t brr;
    uint32_t actual_baud;
    uint32_t error_ppm;
};

struct td_uart_rx_event {
    uint32_t status;
    uint8_t byte;
    bool has_byte;
    bool corrupt;
};

/* All helpers preserve output parameters on a rejected argument. */
int td_uart_baud_calculate(uint32_t pclk, uint32_t baud, uint32_t max_ppm,
                           struct td_uart_baud *out);
int td_uart_hw_start(const struct td_uart_io *io, uint16_t brr);
int td_uart_hw_try_tx(const struct td_uart_io *io, uint8_t byte);
bool td_uart_hw_tx_complete(const struct td_uart_io *io);
/* Returns 1 for a byte/error event, 0 if no relevant status; reads DR once. */
int td_uart_hw_receive(const struct td_uart_io *io, struct td_uart_rx_event *event);

#endif
