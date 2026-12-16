#include <zephyr/kernel.h>
#include <stdint.h>
#include <string.h>
#include <stdio.h>
#include <errno.h>
#include <limits.h>

#include "uart.h"
#include "wifi.h"

#define WIFI_UART USART6
#define WIFI_RESPONSE_SIZE 512U
#define WIFI_OK "\r\nOK\r\n"


/* Common response checking function */

static int wifi_wait_response(const char *expected, uint32_t timeout_ms)
{
    char response[WIFI_RESPONSE_SIZE];

    uint8_t data;

    size_t i = 0;

    int ret;

    int64_t start = k_uptime_get();
    int64_t remaining;

    if (!expected || expected[0] == '\0')
        return -EINVAL;

    while (i < sizeof(response) - 1)
    {
        remaining = timeout_ms -(k_uptime_get() - start);

        if (remaining <= 0)
            return -ETIMEDOUT;

        ret = uart_receive(WIFI_UART,&data,(uint32_t)remaining);

        if (ret < 0)
            return ret;

        response[i++] = (char)data;

        response[i] = '\0';

        /* Check ESP8266 errors */

        if (strstr(response, "ERROR\r\n") ||  strstr(response, "FAIL\r\n"))
        {
            return -EIO;
        }

        /* Check module busy condition */

        if (strstr(response, "busy p...") || strstr(response, "busy s..."))
        {
            return -EBUSY;
        }

        /* Check expected response */

        if (strstr(response, expected))
        {
            return 0;
        }
    }

    return -ENOSPC;
}


/* Send AT command and check response */

int wifi_send_command(const char *cmd,const char *expected,uint32_t timeout_ms)
{
    int ret;

    if (!cmd || !expected ||
        cmd[0] == '\0' || expected[0] == '\0')
    {
        return -EINVAL;
    }

    ret = uart_transmit(WIFI_UART,(const uint8_t *)cmd,strlen(cmd));

    if (ret < 0)
        return ret;

    return wifi_wait_response(expected, timeout_ms);
}


/* Initialize Wi-Fi module */

int wifi_init(void)
{
    int ret;

    /* Check ESP8266 communication */

    ret = wifi_send_command("AT\r\n",WIFI_OK, 2000);

    if (ret < 0)
        return ret;


    /* Disable command echo */

    ret = wifi_send_command("ATE0\r\n",WIFI_OK, 2000);

    if (ret < 0)
        return ret;


    /* Configure station mode */

    ret = wifi_send_command("AT+CWMODE=1\r\n",WIFI_OK, 3000);

    if (ret < 0)
        return ret;


    /* Configure single TCP connection */

    ret = wifi_send_command("AT+CIPMUX=0\r\n",WIFI_OK, 3000);

    if (ret < 0)
        return ret;


    return 0;
}


/* Connect to Wi-Fi network */

int wifi_connect(const char *ssid,const char *password)
{
    char cmd[160];

    int ret;

    if (!ssid || !password)
        return -EINVAL;

    ret = snprintf(cmd, sizeof(cmd),"AT+CWJAP=\"%s\",\"%s\"\r\n",ssid, password);

    if (ret < 0 || (size_t)ret >= sizeof(cmd))
        return -EINVAL;

    return wifi_send_command(cmd,WIFI_OK, 60000);
}


/* Query IP address */

int wifi_get_ip(void)
{
    return wifi_send_command("AT+CIFSR\r\n",WIFI_OK, 6000);
}


/* Establish TCP connection */

int wifi_tcp_connect(const char *ip, uint16_t port)
{
    char cmd[128];

    int ret;

    if (!ip || port == 0)
        return -EINVAL;

    ret = snprintf(cmd, sizeof(cmd),"AT+CIPSTART=\"TCP\",\"%s\",%u\r\n",ip, (unsigned int)port);

    if (ret < 0 || (size_t)ret >= sizeof(cmd))
        return -EINVAL;

    return wifi_send_command(cmd,WIFI_OK, 15000);
}


/* Send data to TCP server */

int wifi_tcp_send(const uint8_t *data, size_t len)
{
    char cmd[64];

    int ret;

    if (!data || len == 0 || len > 2048)
        return -EINVAL;


    /* Prepare CIPSEND command */

    ret = snprintf(cmd, sizeof(cmd),"AT+CIPSEND=%u\r\n",(unsigned int)len);

    if (ret < 0 || (size_t)ret >= sizeof(cmd))
        return -EINVAL;


    /* Send length and wait for prompt */

    ret = wifi_send_command(cmd, ">", 3000);

    if (ret < 0)
        return ret;


    /* Send actual data */

    ret = uart_transmit(WIFI_UART, data, len);

    if (ret < 0)
        return ret;


    /* Wait for transmission confirmation */

    return wifi_wait_response("\r\nSEND OK\r\n",5000);
}


/* Receive one byte within an overall deadline */

static int wifi_read_byte(uint8_t *data,int64_t deadline)
{
    int64_t remaining;

    remaining = deadline - k_uptime_get();

    if (remaining <= 0)
        return -ETIMEDOUT;

    return uart_receive(WIFI_UART,data,(uint32_t)remaining);
}


/* Receive data from TCP server */

int wifi_tcp_receive(uint8_t *buffer,size_t capacity,uint32_t timeout_ms)
{
    const char prefix[] = "+IPD,";

    size_t matched = 0;
    size_t length = 0;
    size_t digits = 0;

    uint8_t data;

    int ret;

    int64_t deadline = k_uptime_get() + timeout_ms;

    if (!buffer || capacity == 0)
        return -EINVAL;


    /* Search for +IPD, */

    while (matched < sizeof(prefix) - 1)
    {
        ret = wifi_read_byte(&data, deadline);

        if (ret < 0)
            return ret;

        if (data == prefix[matched])
        {
            matched++;
        }
        else
        {
            matched = (data == '+') ? 1 : 0;
        }
    }


    /* Extract payload length */

    while (1)
    {
        ret = wifi_read_byte(&data, deadline);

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


    /* Receive actual payload */

    for (size_t i = 0; i < length; i++)
    {
        ret = wifi_read_byte(&data, deadline);

        if (ret < 0)
            return ret;

        if (i < capacity)
        {
            buffer[i] = data;
        }
    }

    if (length > capacity)
        return -ENOSPC;

    if (length > INT_MAX)
        return -EOVERFLOW;

    return (int)length;
}


/* Close TCP connection */

int wifi_tcp_close(void)
{
    return wifi_send_command("AT+CIPCLOSE\r\n",WIFI_OK, 5000);
}


/* Wi-Fi fault recovery */

int wifi_recover(const char *ssid,const char *password)
{
    int ret;

    const char reset_cmd[] = "AT+RST\r\n";

    if (!ssid || !password)
        return -EINVAL;


    /* Clear previous UART errors */

    uart_recover(WIFI_UART);

    k_msleep(1000);

    uart_recover(WIFI_UART);


    /* Check ESP8266 communication */

    ret = wifi_send_command("AT\r\n",WIFI_OK, 3000);

    if (ret < 0)
        return ret;


    /* Reset ESP8266 */

    ret = uart_transmit(WIFI_UART,(const uint8_t *)reset_cmd,strlen(reset_cmd));

    if (ret < 0)
        return ret;


    /* Wait for ESP8266 boot completion */

    k_msleep(3000);


    /* Clear boot messages and UART errors */

    uart_recover(WIFI_UART);


    /* Reinitialize Wi-Fi module */

    ret = wifi_init();

    if (ret < 0)
        return ret;


    /* Reconnect to Wi-Fi network */

    ret = wifi_connect(ssid, password);

    if (ret < 0)
        return ret;


    /* Query IP address */

    ret = wifi_get_ip();

    if (ret < 0)
        return ret;

    return 0;
}
