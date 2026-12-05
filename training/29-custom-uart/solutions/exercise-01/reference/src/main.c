/* SPDX-License-Identifier: Apache-2.0 */
#include <techdhaba/td_uart.h>
#include <zephyr/sys/printk.h>
#include <errno.h>
#include <string.h>

#define APP_UART_NODE DT_ALIAS(td_uart)
BUILD_ASSERT(DT_NODE_HAS_STATUS(APP_UART_NODE, okay), "td-uart alias required");
static const struct device *const port = DEVICE_DT_GET(APP_UART_NODE);

/* Inspect this variable in GDB if the driver or a transmission fails.
 * There is deliberately no printk/console use of this custom UART device.
 */
volatile int td_app_error;

static int send_text(const char *text)
{
    size_t sent;
    int rc = td_uart_write(port, (const uint8_t *)text, strlen(text), 500, &sent);
    if (rc) {
        td_app_error = rc;
    }
    return rc;
}

static void execute_command(const char *line)
{
    char reply[256];
    if (strcmp(line, "PING") == 0) {
        (void)send_text("PONG\r\n");
    } else if (strcmp(line, "INFO") == 0) {
        struct td_uart_info info;
        int rc = td_uart_get_info(port, &info);
        if (rc) {
            td_app_error = rc;
            return;
        }
        snprintk(reply, sizeof(reply),
                 "INFO pclk=%u requested=%u actual=%u brr=0x%04x ppm=%u rx_capacity=%u\r\n",
                 info.peripheral_clock_hz, info.requested_baud, info.actual_baud, info.brr,
                 info.baud_error_ppm, info.rx_capacity);
        (void)send_text(reply);
    } else if (strcmp(line, "STATS") == 0) {
        struct td_uart_stats stats;
        int rc = td_uart_get_stats(port, &stats);
        if (rc) {
            td_app_error = rc;
            return;
        }
        snprintk(
            reply, sizeof(reply),
            "STATS rx=%u drop=%u ore=%u fe=%u nf=%u pe=%u tx=%u timeout=%u lock_timeout=%u\r\n",
            stats.rx_bytes, stats.rx_dropped, stats.overruns, stats.framing_errors,
            stats.noise_errors, stats.parity_errors, stats.tx_bytes, stats.tx_timeouts,
            stats.tx_lock_timeouts);
        (void)send_text(reply);
    } else if (strcmp(line, "HELP") == 0) {
        (void)send_text("HELP PING INFO STATS ECHO <text>\r\n");
    } else if (strncmp(line, "ECHO ", 5) == 0) {
        snprintk(reply, sizeof(reply), "ECHO %s\r\n", line + 5);
        (void)send_text(reply);
    } else {
        (void)send_text("ERR unknown command; use HELP\r\n");
    }
}

int main(void)
{
    if (!device_is_ready(port)) {
        td_app_error = -ENODEV;
        return 0;
    }
    if (send_text("TechDhaba exercise custom STM32F407 USART2 ready; send HELP\r\n")) {
        return 0;
    }
    char line[96];
    size_t length = 0;
    bool overflow = false;

    for (;;) {
        uint8_t byte;
        int rc = td_uart_read(port, &byte, K_MSEC(1000));
        if (rc == -EAGAIN || rc == -ENOMSG) {
            continue;
        }
        if (rc) {
            td_app_error = rc;
            return 0;
        }
        if (byte == '\r' || byte == '\n') {
            if (overflow) {
                (void)send_text("ERR line too long\r\n");
            } else if (length) {
                line[length] = '\0';
                execute_command(line);
            }
            length = 0;
            overflow = false;
        } else if (byte >= 0x20 && byte <= 0x7e && !overflow) {
            if (length < sizeof(line) - 1) {
                line[length++] = (char)byte;
            } else {
                overflow = true; /* Drop the remainder until the next delimiter. */
            }
        }
    }
}
