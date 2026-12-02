/* SPDX-License-Identifier: Apache-2.0 */
#include <techdhaba/td_uart.h>
#include <errno.h>

/* Board lab: wire PA2 directly to PA3, with no other transmitter on PA3.
 * No banner is sent: that would feed unwanted bytes into this loopback test.
 * Inspect these globals in GDB; there is no serial console.
 */
volatile int td_loopback_result = -EINPROGRESS;
volatile uint32_t td_loopback_rounds;
volatile uint32_t td_loopback_index;

int main(void)
{
    const struct device *dev = DEVICE_DT_GET(DT_ALIAS(td_uart));
    if (!device_is_ready(dev)) {
        td_loopback_result = -ENODEV;
        return 0;
    }
    uint8_t tx[64];
    for (unsigned int round = 0; round < 8; round++) {
        for (size_t i = 0; i < sizeof(tx); i++) {
            tx[i] = (uint8_t)(i * 37u + round); /* Includes nonprintable bytes. */
        }
        size_t sent;
        int rc = td_uart_write(dev, tx, sizeof(tx), 500, &sent);
        if (rc || sent != sizeof(tx)) {
            td_loopback_result = rc ? rc : -EIO;
            return 0;
        }
        for (size_t i = 0; i < sizeof(tx); i++) {
            uint8_t byte;
            td_loopback_index = i;
            rc = td_uart_read(dev, &byte, K_MSEC(100));
            if (rc || byte != tx[i]) {
                td_loopback_result = rc ? rc : -EBADMSG;
                return 0;
            }
        }
        td_loopback_rounds++;
    }
    struct td_uart_stats stats;
    int rc = td_uart_get_stats(dev, &stats);
    td_loopback_result = rc ? rc
                            : ((stats.rx_dropped || stats.overruns || stats.framing_errors ||
                                stats.noise_errors || stats.parity_errors)
                                   ? -EIO
                                   : 0);
    return 0;
}
