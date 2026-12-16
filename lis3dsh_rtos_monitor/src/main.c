
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/drivers/watchdog.h>
#include <zephyr/logging/log.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/util.h>
#include <zephyr/sys/atomic.h>

#include <stdint.h>
#include <stdbool.h>

#include "app_config.h"
#include "lis3dsh.h"

LOG_MODULE_REGISTER(app, LOG_LEVEL_INF);

/*
 * Initial motion threshold.
 * Tune this after observing stationary and moving readings.
 */
#ifndef APP_MOTION_THRESHOLD
#define APP_MOTION_THRESHOLD 2000U
#endif

/* ---------------------------------------------------------
 * Data structures
 * --------------------------------------------------------- */

struct raw_sample {
    uint32_t sequence;
    uint32_t timestamp_ms;

    int16_t x;
    int16_t y;
    int16_t z;
};

enum direction {
    DIRECTION_STABLE = 0,
    DIRECTION_X,
    DIRECTION_Y,
    DIRECTION_Z
};

struct processed_sample {
    uint32_t sequence;
    uint32_t timestamp_ms;

    int16_t x;
    int16_t y;
    int16_t z;

    uint32_t magnitude;
    uint32_t motion_score;

    enum direction direction;
    bool motion_detected;
};

/* ---------------------------------------------------------
 * Message queues
 * --------------------------------------------------------- */

K_MSGQ_DEFINE(raw_msgq,
              sizeof(struct raw_sample),
              APP_QUEUE_DEPTH,
              4);

K_MSGQ_DEFINE(processed_msgq,
              sizeof(struct processed_sample),
              APP_QUEUE_DEPTH,
              4);

/* ---------------------------------------------------------
 * LED configuration
 * --------------------------------------------------------- */

#define LED_GREEN_NODE  DT_ALIAS(led0)
#define LED_ORANGE_NODE DT_ALIAS(led1)
#define LED_RED_NODE    DT_ALIAS(led2)
#define LED_BLUE_NODE   DT_ALIAS(led3)

static const struct gpio_dt_spec leds[] = {
    GPIO_DT_SPEC_GET(LED_GREEN_NODE, gpios),
    GPIO_DT_SPEC_GET(LED_ORANGE_NODE, gpios),
    GPIO_DT_SPEC_GET(LED_RED_NODE, gpios),
    GPIO_DT_SPEC_GET(LED_BLUE_NODE, gpios)
};

#define LED_COUNT ARRAY_SIZE(leds)

/*
 * Green  : Stable
 * Orange : X-axis dominant
 * Red    : Y-axis dominant
 * Blue   : Z-axis dominant
 */

static int leds_init(void)
{
    for (size_t i = 0; i < LED_COUNT; i++) {

        if (!gpio_is_ready_dt(&leds[i])) {
            LOG_ERR("LED %u GPIO not ready", (unsigned int)i);
            return -ENODEV;
        }

        int ret = gpio_pin_configure_dt(&leds[i],
                                        GPIO_OUTPUT_INACTIVE);

        if (ret != 0) {
            LOG_ERR("LED %u configuration failed: %d",
                    (unsigned int)i, ret);
            return ret;
        }
    }

    LOG_INF("Four onboard LEDs initialized");

    return 0;
}

static void all_leds_off(void)
{
    for (size_t i = 0; i < LED_COUNT; i++) {
        gpio_pin_set_dt(&leds[i], 0);
    }
}

static void update_led_status(enum direction direction)
{
    all_leds_off();

    switch (direction) {

    case DIRECTION_STABLE:
        gpio_pin_set_dt(&leds[0], 1);
        break;

    case DIRECTION_X:
        gpio_pin_set_dt(&leds[1], 1);
        break;

    case DIRECTION_Y:
        gpio_pin_set_dt(&leds[2], 1);
        break;

    case DIRECTION_Z:
        gpio_pin_set_dt(&leds[3], 1);
        break;

    default:
        break;
    }
}

/* ---------------------------------------------------------
 * UART configuration
 * --------------------------------------------------------- */

static const struct device *uart_dev =
    DEVICE_DT_GET(DT_NODELABEL(usart2));

static bool uart_ready;

K_MUTEX_DEFINE(uart_tx_mutex);

static int uart_comm_init(void)
{
    if (!device_is_ready(uart_dev)) {
        LOG_WRN("USART2 is not ready; UART transmission disabled");
        uart_ready = false;
        return -ENODEV;
    }

    uart_ready = true;

    LOG_INF("USART2 ready for data transmission");

    return 0;
}

static void uart_send_string(const char *data)
{
    if (!uart_ready) {
        return;
    }

    k_mutex_lock(&uart_tx_mutex, K_FOREVER);

    while (*data != '\0') {
        uart_poll_out(uart_dev, (unsigned char)*data);
        data++;
    }

    k_mutex_unlock(&uart_tx_mutex);
}

static const char *direction_to_string(enum direction direction)
{
    switch (direction) {

    case DIRECTION_STABLE:
        return "STABLE";

    case DIRECTION_X:
        return "X_AXIS";

    case DIRECTION_Y:
        return "Y_AXIS";

    case DIRECTION_Z:
        return "Z_AXIS";

    default:
        return "UNKNOWN";
    }
}

static const char *motion_to_string(bool motion_detected)
{
    return motion_detected ? "DETECTED" : "STATIONARY";
}

/* ---------------------------------------------------------
 * Watchdog configuration
 * --------------------------------------------------------- */

static const struct device *wdt_dev =
    DEVICE_DT_GET(DT_NODELABEL(iwdg));

static int watchdog_channel_id = -1;

static int watchdog_init(void)
{
    if (!device_is_ready(wdt_dev)) {
        LOG_ERR("IWDG device is not ready");
        return -ENODEV;
    }

    struct wdt_timeout_cfg wdt_config = {
        .flags = WDT_FLAG_RESET_SOC,

        .window = {
            .min = 0U,
            .max = APP_WATCHDOG_TIMEOUT_MS,
        },

        .callback = NULL,
    };

    watchdog_channel_id =
        wdt_install_timeout(wdt_dev, &wdt_config);

    if (watchdog_channel_id < 0) {
        LOG_ERR("Watchdog timeout installation failed: %d",
                watchdog_channel_id);
        return watchdog_channel_id;
    }

    int ret = wdt_setup(wdt_dev, 0);

    if (ret != 0) {
        LOG_ERR("Watchdog setup failed: %d", ret);
        return ret;
    }

    LOG_INF("IWDG started with timeout %d ms",
            APP_WATCHDOG_TIMEOUT_MS);

    return 0;
}

static int watchdog_feed(void)
{
    if (watchdog_channel_id < 0) {
        return -EINVAL;
    }

    return wdt_feed(wdt_dev, watchdog_channel_id);
}

/* ---------------------------------------------------------
 * Utility: Integer square root
 * --------------------------------------------------------- */

static uint32_t integer_sqrt(uint64_t value)
{
    uint64_t result = 0;
    uint64_t bit = 1ULL << 62;

    while (bit > value) {
        bit >>= 2;
    }

    while (bit != 0) {

        if (value >= result + bit) {
            value -= result + bit;
            result = (result >> 1) + bit;
        } else {
            result >>= 1;
        }

        bit >>= 2;
    }

    return (uint32_t)result;
}

/* ---------------------------------------------------------
 * Direction detection
 * --------------------------------------------------------- */

static enum direction detect_direction(int16_t x,
                                       int16_t y,
                                       int16_t z)
{
    int32_t abs_x = (x < 0) ? -(int32_t)x : x;
    int32_t abs_y = (y < 0) ? -(int32_t)y : y;
    int32_t abs_z = (z < 0) ? -(int32_t)z : z;

    if (abs_x < APP_TILT_THRESHOLD &&
        abs_y < APP_TILT_THRESHOLD &&
        abs_z < APP_TILT_THRESHOLD) {

        return DIRECTION_STABLE;
    }

    if (abs_x >= abs_y && abs_x >= abs_z) {
        return DIRECTION_X;
    }

    if (abs_y >= abs_x && abs_y >= abs_z) {
        return DIRECTION_Y;
    }

    return DIRECTION_Z;
}

/* ---------------------------------------------------------
 * Motion detection
 * --------------------------------------------------------- */

static uint32_t calculate_motion_score(const struct raw_sample *current,
                                       const struct raw_sample *previous)
{
    int32_t dx = (int32_t)current->x - previous->x;
    int32_t dy = (int32_t)current->y - previous->y;
    int32_t dz = (int32_t)current->z - previous->z;

    uint32_t abs_dx = (dx < 0) ? (uint32_t)(-dx) : (uint32_t)dx;
    uint32_t abs_dy = (dy < 0) ? (uint32_t)(-dy) : (uint32_t)dy;
    uint32_t abs_dz = (dz < 0) ? (uint32_t)(-dz) : (uint32_t)dz;

    return abs_dx + abs_dy + abs_dz;
}

/* ---------------------------------------------------------
 * Sample processing
 * --------------------------------------------------------- */

static void process_sample(const struct raw_sample *raw,
                           const struct raw_sample *previous,
                           bool previous_valid,
                           struct processed_sample *processed)
{
    int64_t x = raw->x;
    int64_t y = raw->y;
    int64_t z = raw->z;

    uint64_t magnitude_squared =
        (uint64_t)(x * x) +
        (uint64_t)(y * y) +
        (uint64_t)(z * z);

    processed->sequence = raw->sequence;
    processed->timestamp_ms = raw->timestamp_ms;

    processed->x = raw->x;
    processed->y = raw->y;
    processed->z = raw->z;

    processed->magnitude = integer_sqrt(magnitude_squared);

    processed->direction =
        detect_direction(raw->x, raw->y, raw->z);

    /*
     * The first sample is the baseline.
     * Motion comparison starts from the second sample.
     */

    if (previous_valid) {

        processed->motion_score =
            calculate_motion_score(raw, previous);

        processed->motion_detected =
            (processed->motion_score >= APP_MOTION_THRESHOLD);

    } else {

        processed->motion_score = 0U;
        processed->motion_detected = false;
    }
}

/* ---------------------------------------------------------
 * Thread declarations
 * --------------------------------------------------------- */

static void sensor_acquisition_thread(void *arg1,
                                      void *arg2,
                                      void *arg3);

static void data_processing_thread(void *arg1,
                                   void *arg2,
                                   void *arg3);

static void uart_transmission_thread(void *arg1,
                                     void *arg2,
                                     void *arg3);

/* ---------------------------------------------------------
 * Thread stacks and control blocks
 * --------------------------------------------------------- */

K_THREAD_STACK_DEFINE(sensor_stack,
                      APP_SENSOR_STACK_SIZE);

K_THREAD_STACK_DEFINE(process_stack,
                      APP_PROCESS_STACK_SIZE);

K_THREAD_STACK_DEFINE(uart_stack,
                      APP_UART_STACK_SIZE);

static struct k_thread sensor_thread;
static struct k_thread process_thread;
static struct k_thread uart_thread;

/* ---------------------------------------------------------
 * Statistics
 * --------------------------------------------------------- */

static atomic_t sensor_error_count;
static atomic_t raw_queue_drop_count;
static atomic_t processed_queue_drop_count;

/* ---------------------------------------------------------
 * Thread heartbeat counters
 * --------------------------------------------------------- */

static atomic_t sensor_heartbeat;
static atomic_t process_heartbeat;
static atomic_t uart_heartbeat;

/* ---------------------------------------------------------
 * Thread 1: Sensor acquisition
 * --------------------------------------------------------- */

static void sensor_acquisition_thread(void *arg1,
                                      void *arg2,
                                      void *arg3)
{
    ARG_UNUSED(arg1);
    ARG_UNUSED(arg2);
    ARG_UNUSED(arg3);

    struct raw_sample sample = {0};

    uint32_t sequence = 0;

    LOG_INF("Sensor acquisition thread started");

    while (1) {

        int ret = 0;

#if APP_SIMULATION_MODE

        switch ((sequence / 20U) % 3U) {

        case 0:
            sample.x = 9000;
            sample.y = 1000;
            sample.z = 12000;
            break;

        case 1:
            sample.x = 1000;
            sample.y = 9000;
            sample.z = 12000;
            break;

        default:
            sample.x = 1000;
            sample.y = 1000;
            sample.z = 16000;
            break;
        }

#else

        ret = lis3dsh_read_xyz(&sample.x,
                               &sample.y,
                               &sample.z);

        if (ret != 0) {

            atomic_inc(&sensor_error_count);
            LOG_ERR("Sensor read failed: %d", ret);

            atomic_inc(&sensor_heartbeat);

            k_msleep(APP_SAMPLE_PERIOD_MS);

            continue;
        }

#endif

        sample.sequence = sequence++;
        sample.timestamp_ms = k_uptime_get_32();

        ret = k_msgq_put(&raw_msgq, &sample, K_NO_WAIT);

        if (ret != 0) {

            atomic_inc(&raw_queue_drop_count);

            LOG_WRN("Raw message queue full");
        }

        atomic_inc(&sensor_heartbeat);

        k_msleep(APP_SAMPLE_PERIOD_MS);
    }
}

/* ---------------------------------------------------------
 * Thread 2: Data processing
 * --------------------------------------------------------- */

static void data_processing_thread(void *arg1,
                                   void *arg2,
                                   void *arg3)
{
    ARG_UNUSED(arg1);
    ARG_UNUSED(arg2);
    ARG_UNUSED(arg3);

    struct raw_sample raw;
    struct raw_sample previous = {0};

    struct processed_sample processed;

    bool previous_valid = false;

    LOG_INF("Data processing thread started");

    while (1) {

        int ret = k_msgq_get(&raw_msgq,
                             &raw,
                             K_MSEC(APP_THREAD_WAIT_TIMEOUT_MS));

        if (ret == -ENOMSG) {

            atomic_inc(&process_heartbeat);

            continue;
        }

        if (ret != 0) {
            LOG_ERR("Raw queue receive failed: %d", ret);
            continue;
        }

        process_sample(&raw,
                       &previous,
                       previous_valid,
                       &processed);

        /*
         * Save the current sample for comparison
         * with the next sensor sample.
         */

        previous = raw;
        previous_valid = true;

        update_led_status(processed.direction);

        ret = k_msgq_put(&processed_msgq,
                         &processed,
                         K_NO_WAIT);

        if (ret != 0) {

            atomic_inc(&processed_queue_drop_count);

            LOG_WRN("Processed message queue full");
        }

        atomic_inc(&process_heartbeat);
    }
}

/* ---------------------------------------------------------
 * Thread 3: UART transmission
 * --------------------------------------------------------- */

static void uart_transmission_thread(void *arg1,
                                     void *arg2,
                                     void *arg3)
{
    ARG_UNUSED(arg1);
    ARG_UNUSED(arg2);
    ARG_UNUSED(arg3);

    struct processed_sample sample;

    char uart_buffer[192];

    LOG_INF("UART transmission thread started");

    while (1) {

        int ret = k_msgq_get(&processed_msgq,
                             &sample,
                             K_MSEC(APP_THREAD_WAIT_TIMEOUT_MS));

        if (ret == -ENOMSG) {

            atomic_inc(&uart_heartbeat);

            continue;
        }

        if (ret != 0) {
            LOG_ERR("Processed queue receive failed: %d", ret);
            continue;
        }

        snprintk(uart_buffer,
                 sizeof(uart_buffer),
                 "SEQ=%u TIME=%u X=%d Y=%d Z=%d MAG=%u DIR=%s MOTION=%s SCORE=%u\r\n",
                 (unsigned int)sample.sequence,
                 (unsigned int)sample.timestamp_ms,
                 sample.x,
                 sample.y,
                 sample.z,
                 (unsigned int)sample.magnitude,
                 direction_to_string(sample.direction),
                 motion_to_string(sample.motion_detected),
                 (unsigned int)sample.motion_score);

        uart_send_string(uart_buffer);

        LOG_INF("Sample %u: DIR=%s MOTION=%s SCORE=%u",
                (unsigned int)sample.sequence,
                direction_to_string(sample.direction),
                motion_to_string(sample.motion_detected),
                (unsigned int)sample.motion_score);

        atomic_inc(&uart_heartbeat);
    }
}

/* ---------------------------------------------------------
 * Main application
 * --------------------------------------------------------- */

int main(void)
{
    int ret;

    LOG_INF("====================================");
    LOG_INF("LIS3DSH RTOS Motion Monitoring System");
    LOG_INF("====================================");

    LOG_INF("Motion threshold: %u",
            (unsigned int)APP_MOTION_THRESHOLD);

    /* Initialize onboard LEDs. */

    ret = leds_init();

    if (ret != 0) {
        LOG_ERR("LED initialization failed");
        return ret;
    }

    /* Initialize UART. */

    ret = uart_comm_init();

    if (ret != 0) {
        LOG_WRN("Continuing without UART output");
    }

#if APP_SIMULATION_MODE

    LOG_WRN("SIMULATION MODE ENABLED");

#else

    /* Initialize real LIS3DSH sensor over SPI. */

    ret = lis3dsh_init();

    if (ret != 0) {
        LOG_ERR("LIS3DSH initialization failed");
        return ret;
    }

#endif

    /*
     * Start downstream threads first.
     * Start sensor acquisition last.
     */

    k_thread_create(&uart_thread,
                    uart_stack,
                    K_THREAD_STACK_SIZEOF(uart_stack),
                    uart_transmission_thread,
                    NULL,
                    NULL,
                    NULL,
                    APP_UART_PRIORITY,
                    0,
                    K_NO_WAIT);

    k_thread_name_set(&uart_thread, "uart_tx");

    k_thread_create(&process_thread,
                    process_stack,
                    K_THREAD_STACK_SIZEOF(process_stack),
                    data_processing_thread,
                    NULL,
                    NULL,
                    NULL,
                    APP_PROCESS_PRIORITY,
                    0,
                    K_NO_WAIT);

    k_thread_name_set(&process_thread, "data_process");

    k_thread_create(&sensor_thread,
                    sensor_stack,
                    K_THREAD_STACK_SIZEOF(sensor_stack),
                    sensor_acquisition_thread,
                    NULL,
                    NULL,
                    NULL,
                    APP_SENSOR_PRIORITY,
                    0,
                    K_NO_WAIT);

    k_thread_name_set(&sensor_thread, "sensor_acq");

    LOG_INF("All three application threads started");

    /*
     * Initialize the hardware watchdog after
     * application initialization and thread creation.
     */

    ret = watchdog_init();

    if (ret != 0) {
        LOG_ERR("Watchdog initialization failed");
        return ret;
    }

    atomic_val_t previous_sensor =
        atomic_get(&sensor_heartbeat);

    atomic_val_t previous_process =
        atomic_get(&process_heartbeat);

    atomic_val_t previous_uart =
        atomic_get(&uart_heartbeat);

    LOG_INF("Watchdog supervisor started");

    while (1) {

        k_msleep(APP_WATCHDOG_CHECK_PERIOD_MS);

        atomic_val_t current_sensor =
            atomic_get(&sensor_heartbeat);

        atomic_val_t current_process =
            atomic_get(&process_heartbeat);

        atomic_val_t current_uart =
            atomic_get(&uart_heartbeat);

        bool sensor_alive =
            (current_sensor != previous_sensor);

        bool process_alive =
            (current_process != previous_process);

        bool uart_alive =
            (current_uart != previous_uart);

        previous_sensor = current_sensor;
        previous_process = current_process;
        previous_uart = current_uart;

        LOG_INF("Statistics: sensor_errors=%d raw_drops=%d processed_drops=%d",
                (int)atomic_get(&sensor_error_count),
                (int)atomic_get(&raw_queue_drop_count),
                (int)atomic_get(&processed_queue_drop_count));

        if (sensor_alive && process_alive && uart_alive) {

            ret = watchdog_feed();

            if (ret == 0) {
                LOG_INF("Watchdog fed successfully");
                uart_send_string("WDT_FEED_OK\r\n");
            } else {
                LOG_ERR("Watchdog feed failed: %d", ret);
            }

        } else {

            LOG_ERR("Thread health check failed: sensor=%d process=%d uart=%d",
                    sensor_alive,
                    process_alive,
                    uart_alive);

            LOG_ERR("Watchdog feed skipped; system reset expected");
        }
    }

    return 0;
}

