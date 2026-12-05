/* SPDX-License-Identifier: Apache-2.0 */
#ifndef TECHDHABA_TD_UART_H
#define TECHDHABA_TD_UART_H

#include <zephyr/device.h>
#include <zephyr/kernel.h>
#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

struct td_uart_info {
    uint32_t peripheral_clock_hz;
    uint32_t requested_baud;
    uint32_t actual_baud;
    uint32_t baud_error_ppm;
    uint16_t brr;
    uint16_t rx_capacity;
};

/* Independent modulo-2^32 counters; a read is not a coherent global snapshot. */
struct td_uart_stats {
    uint32_t rx_bytes;   /* Good bytes observed in RDR, including queue drops. */
    uint32_t rx_dropped; /* Good byte could not enter the full software queue. */
    uint32_t overruns;   /* Hardware ORE events; not an exact lost-byte count. */
    uint32_t framing_errors;
    uint32_t noise_errors;
    uint32_t parity_errors;
    uint32_t tx_bytes; /* Bytes written into TDR, not necessarily on the wire. */
    uint32_t tx_timeouts;
    uint32_t tx_lock_timeouts;
};

struct td_uart_driver_api {
    int (*write)(const struct device *, const uint8_t *, size_t, uint32_t, size_t *);
    int (*read)(const struct device *, uint8_t *, k_timeout_t);
    int (*info)(const struct device *, struct td_uart_info *);
    int (*stats)(const struct device *, struct td_uart_stats *);
};

/**
 * Kernel thread API; dev must be a valid custom UART device.
 * timeout_ms is finite (1..60000), and includes TX mutex wait plus TXE/TC waits.
 * On every return with valid sent, *sent is the number of bytes written to TDR.
 * Return 0 means all bytes have also reached TC (wire completion).
 * On -ETIMEDOUT some bytes may already be transmitted; do not retry the whole
 * buffer blindly. sent can equal length even when the final TC wait times out.
 * A zero-length write is a no-op, not a flush. No calls from ISR/userspace.
 */
static inline int td_uart_write(const struct device *dev, const uint8_t *buffer, size_t length,
                                uint32_t timeout_ms, size_t *sent)
{
    const struct td_uart_driver_api *api = dev->api;
    return api->write(dev, buffer, length, timeout_ms, sent);
}

/** Receive one queued good byte. -EAGAIN means a finite wait expired;
 * -ENOMSG means the queue was empty with K_NO_WAIT.
 * The output byte is preserved on error. Multiple readers split the byte stream;
 * use one application reader when message ordering belongs to one protocol.
 */
static inline int td_uart_read(const struct device *dev, uint8_t *byte, k_timeout_t timeout)
{
    const struct td_uart_driver_api *api = dev->api;
    return api->read(dev, byte, timeout);
}

static inline int td_uart_get_info(const struct device *dev, struct td_uart_info *out)
{
    const struct td_uart_driver_api *api = dev->api;
    return api->info(dev, out);
}

static inline int td_uart_get_stats(const struct device *dev, struct td_uart_stats *out)
{
    const struct td_uart_driver_api *api = dev->api;
    return api->stats(dev, out);
}

#ifdef __cplusplus
}
#endif
#endif
