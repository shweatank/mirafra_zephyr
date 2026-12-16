#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <stm32f4xx.h>

#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <errno.h>
#include <stdbool.h>

#include "gpio.h"
#include "uart.h"
#include "wifi.h"
#include "rfid.h"


/* Wi-Fi configuration */

#define WIFI_SSID       "Jaggu"
#define WIFI_PASSWORD   "12345678"

#define SERVER_IP       "10.117.54.115"
#define SERVER_PORT     5000


/* LED configuration */

#define LED_PORT        GPIOB
#define RED_LED_PIN     13
#define GREEN_LED_PIN   14

#define LED_ON          0U
#define LED_OFF         1U

#define LED_DURATION_MS     2000U
#define RFID_POLL_MS        200U
#define RFID_SCAN_DELAY_MS  2000U


/* Thread configuration */

#define CARD_STACK_SIZE     2048
#define AUTH_STACK_SIZE     4096
#define LED_STACK_SIZE      1024

#define CARD_PRIORITY       2
#define AUTH_PRIORITY       3
#define LED_PRIORITY        4

#define QUEUE_SIZE          5
#define THREAD_WAIT_MS      1000U


/* Card event */

typedef struct
{
    char uid[16];

} card_event_t;


/* Authentication event */

typedef struct
{
    char uid[16];
    int result;

} auth_event_t;


/* Message queues */

K_MSGQ_DEFINE(card_msgq,
              sizeof(card_event_t),
              QUEUE_SIZE,
              4);

K_MSGQ_DEFINE(auth_msgq,
              sizeof(auth_event_t),
              QUEUE_SIZE,
              4);


/* USART6 configuration */

static const uart_config_t wifi_config =
{
    .uart = USART6,

    .tx_port = GPIOC,
    .rx_port = GPIOC,

    .tx_pin = 6,
    .rx_pin = 7,

    .tx_af = 8,
    .rx_af = 8,

    .baudrate = 115200
};


/* LED initialization */

static int access_gpio_init(void)
{
    int ret;

    ret = gpio_port_init(LED_PORT);

    if (ret < 0)
        return ret;

    gpio_write(LED_PORT, RED_LED_PIN, LED_OFF);
    gpio_write(LED_PORT, GREEN_LED_PIN, LED_OFF);

    ret = gpio_set_mode(LED_PORT,
                        RED_LED_PIN,
                        CUSTOM_GPIO_MODE_OUTPUT);

    if (ret < 0)
        return ret;

    ret = gpio_set_mode(LED_PORT,
                        GREEN_LED_PIN,
                        CUSTOM_GPIO_MODE_OUTPUT);

    if (ret < 0)
        return ret;

    gpio_write(LED_PORT, RED_LED_PIN, LED_OFF);
    gpio_write(LED_PORT, GREEN_LED_PIN, LED_OFF);

    return 0;
}


/* RFID authentication */

static int authenticate_card(const char *uid)
{
    char request[64];
    char response[64];

    size_t received = 0;

    int ret;
    int result;
    int close_ret;

    int64_t deadline;
    int64_t remaining;

    if (!uid)
        return -EINVAL;


    /* Prepare request */

    ret = snprintf(request,
                   sizeof(request),
                   "UID:%s\n",
                   uid);

    if (ret < 0 || (size_t)ret >= sizeof(request))
        return -EINVAL;


    /* Connect to TCP server */

    ret = wifi_tcp_connect(SERVER_IP, SERVER_PORT);

    if (ret < 0)
    {
        printk("TCP connection failed: %d\n", ret);
        return ret;
    }


    /* Send RFID UID */

    ret = wifi_tcp_send((const uint8_t *)request,
                        strlen(request));

    if (ret < 0)
    {
        printk("TCP send failed: %d\n", ret);
        return ret;
    }


    /* Receive server response */

    deadline = k_uptime_get() + 5000;

    response[0] = '\0';

    result = -ETIMEDOUT;

    while (received < sizeof(response) - 1)
    {
        remaining = deadline - k_uptime_get();

        if (remaining <= 0)
            break;

        ret = wifi_tcp_receive(
                    (uint8_t *)&response[received],
                    sizeof(response) - 1 - received,
                    (uint32_t)remaining);

        if (ret < 0)
        {
            printk("TCP receive failed: %d\n", ret);

            if (ret == -EIO)
                return ret;

            result = ret;
            break;
        }

        received += (size_t)ret;

        response[received] = '\0';


        /* Check complete response */

        if (strchr(response, '\n') != NULL)
        {
            if (strcmp(response,
                       "ACCESS_GRANTED\n") == 0)
            {
                result = 0;
            }
            else if (strcmp(response,
                            "ACCESS_DENIED\n") == 0)
            {
                result = -EACCES;
            }
            else
            {
                result = -EBADMSG;
            }

            break;
        }
    }

    if (received == sizeof(response) - 1 &&
        strchr(response, '\n') == NULL)
    {
        result = -ENOSPC;
    }

    printk("Server response: %s\n", response);


    /* Close TCP connection */

    close_ret = wifi_tcp_close();

    if (close_ret < 0)
    {
        printk("TCP close failed: %d\n", close_ret);
        return close_ret;
    }

    return result;
}


/* LED indication */

static void access_indication(int result)
{
    gpio_write(LED_PORT, RED_LED_PIN, LED_OFF);
    gpio_write(LED_PORT, GREEN_LED_PIN, LED_OFF);

    if (result == 0)
    {
        printk("ACCESS GRANTED\n");

        gpio_write(LED_PORT,
                   GREEN_LED_PIN,
                   LED_ON);
    }
    else
    {
        if (result == -EACCES)
        {
            printk("ACCESS DENIED\n");
        }
        else
        {
            printk("Communication error: %d\n", result);
        }

        gpio_write(LED_PORT,
                   RED_LED_PIN,
                   LED_ON);
    }

    k_msleep(LED_DURATION_MS);

    gpio_write(LED_PORT, RED_LED_PIN, LED_OFF);
    gpio_write(LED_PORT, GREEN_LED_PIN, LED_OFF);
}


/* RFID card detection thread */

static void card_thread(void *p1,
                        void *p2,
                        void *p3)
{
    card_event_t event;

    uint8_t atqa[RFID_ATQA_SIZE];
    uint8_t uid[RFID_UID_SIZE];

    int ret;

    ARG_UNUSED(p1);
    ARG_UNUSED(p2);
    ARG_UNUSED(p3);

    printk("Card thread started\n");

    while (1)
    {
        ret = rfid_detect_card(atqa);

        if (ret != 0)
        {
            k_msleep(RFID_POLL_MS);
            continue;
        }

        ret = rfid_read_uid(uid);

        if (ret != 0)
        {
            printk("UID read failed: %d\n", ret);

            k_msleep(RFID_POLL_MS);
            continue;
        }


        /* Convert UID into hexadecimal string */

        snprintf(event.uid,
                 sizeof(event.uid),
                 "%02X%02X%02X%02X",
                 (unsigned int)uid[0],
                 (unsigned int)uid[1],
                 (unsigned int)uid[2],
                 (unsigned int)uid[3]);

        printk("Card detected: %s\n", event.uid);


        /* Send UID to authentication thread */

        ret = k_msgq_put(&card_msgq,
                         &event,
                         K_NO_WAIT);

        if (ret < 0)
            printk("Card queue full\n");

        k_msleep(RFID_SCAN_DELAY_MS);
    }
}


/* Authentication thread */

static void auth_thread(void *p1,
                        void *p2,
                        void *p3)
{
    card_event_t card_event;
    auth_event_t auth_event;

    bool recovery_required = false;

    int ret;

    ARG_UNUSED(p1);
    ARG_UNUSED(p2);
    ARG_UNUSED(p3);

    printk("Authentication thread started\n");

    while (1)
    {
        ret = k_msgq_get(&card_msgq,
                         &card_event,
                         K_FOREVER);

        if (ret != 0)
            continue;

        snprintf(auth_event.uid,
                 sizeof(auth_event.uid),
                 "%s",
                 card_event.uid);


        /* Retry previous failed recovery */

        if (recovery_required)
        {
            ret = wifi_recover(WIFI_SSID,
                               WIFI_PASSWORD);

            if (ret < 0)
            {
                printk("WiFi recovery failed: %d\n", ret);

                auth_event.result = ret;

                ret = k_msgq_put(
                            &auth_msgq,
                            &auth_event,
                            K_MSEC(THREAD_WAIT_MS));

                if (ret < 0)
                    printk("Result queue full\n");

                continue;
            }

            recovery_required = false;
        }


        /* Authenticate RFID card */

        printk("Authenticating UID: %s\n",
               card_event.uid);

        auth_event.result =
            authenticate_card(card_event.uid);


        /* Send authentication result */

        ret = k_msgq_put(&auth_msgq,
                         &auth_event,
                         K_MSEC(THREAD_WAIT_MS));

        if (ret < 0)
            printk("Result queue full\n");


        /* Recover from communication failure */

        if (auth_event.result < 0 &&
            auth_event.result != -EACCES)
        {
            printk("WiFi recovery started\n");

            ret = wifi_recover(WIFI_SSID,
                               WIFI_PASSWORD);

            recovery_required = (ret < 0);

            if (recovery_required)
            {
                printk("Recovery failed: %d\n", ret);
            }
            else
            {
                printk("Recovery successful\n");
            }
        }
    }
}


/* LED indication thread */

static void indication_thread(void *p1,
                              void *p2,
                              void *p3)
{
    auth_event_t event;

    int ret;

    ARG_UNUSED(p1);
    ARG_UNUSED(p2);
    ARG_UNUSED(p3);

    printk("LED thread started\n");

    while (1)
    {
        ret = k_msgq_get(&auth_msgq,
                         &event,
                         K_FOREVER);

        if (ret != 0)
            continue;

        access_indication(event.result);
    }
}


/* Static thread definitions */

K_THREAD_DEFINE(card_tid,
                CARD_STACK_SIZE,
                card_thread,
                NULL, NULL, NULL,
                CARD_PRIORITY,
                0,
                SYS_FOREVER_MS);


K_THREAD_DEFINE(auth_tid,
                AUTH_STACK_SIZE,
                auth_thread,
                NULL, NULL, NULL,
                AUTH_PRIORITY,
                0,
                SYS_FOREVER_MS);


K_THREAD_DEFINE(led_tid,
                LED_STACK_SIZE,
                indication_thread,
                NULL, NULL, NULL,
                LED_PRIORITY,
                0,
                SYS_FOREVER_MS);


/* Main function */

int main(void)
{
    int ret;

    printk("Industrial Access Control System\n");


    /* Initialize GPIO */

    ret = access_gpio_init();

    printk("GPIO init result: %d\n", ret);

    if (ret < 0)
        return ret;


    /* Initialize UART */

    ret = uart_init(&wifi_config);

    printk("UART init result: %d\n", ret);

    if (ret < 0)
        return ret;

    k_msleep(3000);

    uart_recover(USART6);


    /* Initialize WiFi */

    printk("Initializing WiFi...\n");

    ret = wifi_init();

    printk("WiFi init result: %d\n", ret);

    if (ret < 0)
        return ret;


    /* Connect to WiFi */

    printk("Connecting to WiFi...\n");

    ret = wifi_connect(WIFI_SSID, WIFI_PASSWORD);

    printk("WiFi connect result: %d\n", ret);

    if (ret < 0)
        return ret;

    printk("WiFi connected successfully\n");


    /* Initialize RFID */

    printk("Initializing RFID...\n");

    ret = rfid_init();

    printk("RFID init result: %d\n", ret);

    if (ret < 0)
        return ret;


    /* Start application threads */

    k_thread_start(card_tid);
    k_thread_start(auth_tid);
    k_thread_start(led_tid);

    printk("System ready\n");
    printk("Waiting for RFID card\n");

    return 0;
}
