#include <zephyr/kernel.h>
#include <string.h>
#include <stdio.h>
#include <errno.h>
#include <stdint.h>
#include "uart.h"
#include "wifi.h"
#include <limits.h>
#include "debug_log.h"
#define WIFI_UART USART6
#define WIFI_RESPONSE_SIZE  512U
int wifi_send_command(const char *cmd,
                      const char *expected,
                      uint32_t timeout_ms)
{
    char response[WIFI_RESPONSE_SIZE];

    uint8_t data;

    size_t rx_index = 0;

    int ret;

    int64_t start;
    int64_t remaining;

    /* Validate arguments */
    if (cmd == NULL || expected == NULL)
        return -EINVAL;

    if (cmd[0] == '\0' || expected[0] == '\0')
        return -EINVAL;

    response[0] = '\0';

    start = k_uptime_get();

    /* Transmit AT command using custom UART */
    ret = uart_transmit(WIFI_UART,
                        (const uint8_t *)cmd,
                        strlen(cmd));

    if (ret < 0)
        return ret;

    /* Receive response using interrupt-based UART */
    while (1)
    {
        remaining = timeout_ms -
                    (k_uptime_get() - start);

        if (remaining <= 0)
            break;

        ret = uart6_receive_interrupt(
                    &data, (uint32_t)remaining);

        if (ret == -ETIMEDOUT)
            break;

        if (ret < 0)
        {
            debug_log("UART receive error: %d\n", ret);

            return ret;
        }

        /* Check response buffer capacity */
        if (rx_index >= sizeof(response) - 1)
        {
            debug_log("WiFi response buffer full\n");

            return -ENOSPC;
        }

        /* Store received byte */
        response[rx_index++] = (char)data;

        response[rx_index] = '\0';

        /* Handle AT+CIPSEND prompt */
        if (strcmp(expected, ">") == 0 && data == '>')
        {
            debug_log("Response:\n%s\n", response);

            return 0;
        }

        /* Process complete response lines */
        if (data == '\n')
        {
            /* Check ESP8266 errors */
            if (strstr(response, "\r\nERROR\r\n") ||
                strstr(response, "\r\nFAIL\r\n"))
            {
                debug_log("ESP8266 error:\n%s\n", response);

                return -EIO;
            }

            /* Check ESP8266 busy status */
            if (strstr(response, "busy p...") ||
                strstr(response, "busy s..."))
            {
                debug_log("ESP8266 is busy\n");

                return -EBUSY;
            }

            /* Check expected response */
            if (strstr(response, expected))
            {
                debug_log("Response:\n%s\n", response);

                return 0;
            }
        }
    }

    /* Timeout handling */
    debug_log("Response timeout\n");

    debug_log("Received bytes: %u\n",
           (unsigned int)rx_index);

    debug_log("Partial response:\n%s\n", response);

    return -ETIMEDOUT;
}
/* Initialize ESP8266 */
int wifi_init(void)
{
    int ret;

    debug_log("Sending AT command\n");

    ret = wifi_send_command("AT\r\n",
                            "\r\nOK\r\n", 2000);

    if (ret < 0)
        return ret;

    debug_log("Disabling command echo\n");

    ret = wifi_send_command("ATE0\r\n",
                            "\r\nOK\r\n", 2000);

    if (ret < 0)
        return ret;

    debug_log("Configuring station mode\n");

    ret = wifi_send_command("AT+CWMODE=1\r\n",
                            "\r\nOK\r\n", 3000);

    if (ret < 0)
        return ret;

    debug_log("WiFi initialization successful\n");

    return 0;
}


/* Connect to WiFi network */
int wifi_connect(const char *ssid,
                 const char *password)
{
    char cmd[160];

    int len;

    if (ssid == NULL || password == NULL)
        return -EINVAL;

    len = snprintf(cmd, sizeof(cmd),
                   "AT+CWJAP=\"%s\",\"%s\"\r\n",
                   ssid, password);

    if (len < 0 || (size_t)len >= sizeof(cmd))
        return -EINVAL;

    return wifi_send_command(cmd,
                             "\r\nOK\r\n", 60000);
}


/* Query station IP address */
int wifi_get_ip(void)
{
    return wifi_send_command("AT+CIFSR\r\n",
                             "\r\nOK\r\n", 6000);
}
int wifi_tcp_connect(const char *ip, uint16_t port)
{
    char cmd[128];
    int ret;

    if (ip == NULL || port == 0)
        return -EINVAL;

    /* Configure single connection mode */
    ret = wifi_send_command("AT+CIPMUX=0\r\n",
                            "\r\nOK\r\n",
                            3000);

    if (ret < 0)
        return ret;

    /* Prepare TCP connection command */
    ret = snprintf(cmd, sizeof(cmd),
                   "AT+CIPSTART=\"TCP\",\"%s\",%u\r\n",
                   ip, (unsigned int)port);

    if (ret < 0 || ret >= sizeof(cmd))
        return -EINVAL;

    /* Establish TCP connection */
    return wifi_send_command(cmd,
                             "\r\nOK\r\n",
                             15000);
}

/* Disconnect from WiFi network */
int wifi_disconnect(void)
{
    return wifi_send_command("AT+CWQAP\r\n",
                             "\r\nOK\r\n", 5000);
}

static int wifi_send_payload(const uint8_t *data,
                             size_t len,
                             uint32_t timeout_ms)
{
    char response[512];

    uint8_t ch;

    size_t index = 0;

    int ret;

    int64_t start;
    int64_t remaining;

    response[0] = '\0';

    start = k_uptime_get();

    ret = uart_transmit(WIFI_UART, data, len);

    if (ret < 0)
        return ret;

    while (1)
    {
        remaining = timeout_ms -
                    (k_uptime_get() - start);

        if (remaining <= 0)
            return -ETIMEDOUT;

        ret = uart6_receive_interrupt(
                    &ch, (uint32_t)remaining);

        if (ret < 0)
            return ret;

        if (index >= sizeof(response) - 1)
            return -ENOSPC;

        response[index++] = (char)ch;
        response[index] = '\0';

        if (ch == '\n')
        {
            if (strstr(response, "SEND FAIL") ||
                strstr(response, "\r\nERROR\r\n"))
                return -EIO;

            if (strstr(response, "\r\nSEND OK\r\n"))
            {
                debug_log("Response:\n%s\n", response);
                return 0;
            }
        }
    }
}


int wifi_tcp_send(const uint8_t *data, size_t len)
{
    char cmd[64];

    int ret;

    if (data == NULL || len == 0 || len > 2048)
        return -EINVAL;

    /* Prepare AT command */
    ret = snprintf(cmd, sizeof(cmd),
                   "AT+CIPSEND=%u\r\n",
                   (unsigned int)len);

    if (ret < 0 || (size_t)ret >= sizeof(cmd))
        return -EINVAL;

    /* Wait for transmission prompt */
    ret = wifi_send_command(cmd, ">", 3000);

    if (ret < 0)
        return ret;

    /* Transmit payload and wait for SEND OK */
    ret = wifi_send_payload(data, len, 5000);

    return ret;
}


int wifi_tcp_receive(uint8_t *buffer,
                     size_t capacity,
                     uint32_t timeout_ms)
{
    const char prefix[] = "+IPD,";

    size_t matched = 0;
    size_t length = 0;
    size_t digits = 0;

    uint8_t data;

    int ret;

    int64_t start;
    int64_t remaining;

    if (buffer == NULL || capacity == 0)
        return -EINVAL;

    start = k_uptime_get();

    /* Search for +IPD, */
    while (matched < sizeof(prefix) - 1)
    {
        remaining = timeout_ms -
                    (k_uptime_get() - start);

        if (remaining <= 0)
            return -ETIMEDOUT;

        ret = uart6_receive_interrupt(
                    &data, (uint32_t)remaining);

        if (ret < 0)
            return ret;

        if (data == prefix[matched])
            matched++;
        else
            matched = (data == '+') ? 1 : 0;
    }

    /* Extract payload length */
    while (1)
    {
        remaining = timeout_ms -
                    (k_uptime_get() - start);

        if (remaining <= 0)
            return -ETIMEDOUT;

        ret = uart6_receive_interrupt(
                    &data, (uint32_t)remaining);

        if (ret < 0)
            return ret;

        if (data == ':')
        {
            if (digits == 0)
                return -EINVAL;

            break;
        }

        if (data < '0' || data > '9')
            return -EINVAL;

        if (length > (SIZE_MAX - (data - '0')) / 10U)
            return -EOVERFLOW;

        length = (length * 10U) + (data - '0');

        digits++;
    }

    /* Receive actual TCP payload */
    for (size_t i = 0; i < length; i++)
    {
        remaining = timeout_ms -
                    (k_uptime_get() - start);

        if (remaining <= 0)
            return -ETIMEDOUT;

        ret = uart6_receive_interrupt(
                    &data, (uint32_t)remaining);

        if (ret < 0)
            return ret;

        if (i < capacity)
            buffer[i] = data;
    }

    /* Oversized payload has been drained */
    if (length > capacity)
        return -ENOSPC;

    if (length > INT_MAX)
        return -EOVERFLOW;

    return (int)length;
}
int wifi_recover(const char *ssid,
                 const char *password)
{
    int ret;

    const char reset_cmd[] = "AT+RST\r\n";

    if (ssid == NULL || password == NULL)
        return -EINVAL;

    debug_log("\n[WIFI] Recovery started\n");

    /* Clear previous UART errors */

    uart6_recover();

    k_msleep(1000);

    uart6_recover();

    /* Verify ESP8266 command communication */

    ret = wifi_send_command("AT\r\n",
                            "\r\nOK\r\n",
                            3000);

    if (ret < 0)
    {
        debug_log("[WIFI] Module not responding: %d\n",
               ret);

        return ret;
    }

    /* Send reset without waiting for boot response */

    debug_log("[WIFI] Resetting ESP8266\n");

    ret = uart_transmit(WIFI_UART,
                        (const uint8_t *)reset_cmd,
                        strlen(reset_cmd));

    if (ret < 0)
        return ret;

    /* Allow ESP8266 to complete booting */

    k_msleep(3000);

    /* Discard boot messages and clear UART errors */

    uart6_recover();

    debug_log("[WIFI] UART recovered after reset\n");

    /* Reinitialize ESP8266 */

    ret = wifi_init();

    if (ret < 0)
    {
        debug_log("[WIFI] Initialization failed: %d\n",
               ret);

        return ret;
    }

    /* Reconnect to hotspot */

    ret = wifi_connect(ssid, password);

    if (ret < 0)
        return ret;

    /* Verify IP response */

    ret = wifi_get_ip();

    if (ret < 0)
        return ret;

    debug_log("[WIFI] Recovery successful\n");

    return 0;
}

int wifi_tcp_close(void)
{
    return wifi_send_command("AT+CIPCLOSE\r\n",
                             "\r\nOK\r\n",
                             5000);
}
