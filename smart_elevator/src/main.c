#include <zephyr/drivers/sensor.h>
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/adc.h>
#include <zephyr/drivers/pwm.h>
#include <zephyr/sys/printk.h>
#include <stdint.h>

/* Device Tree node */
#define USER_NODE DT_PATH(zephyr_user)

/* Rotary encoder GPIO specifications */
static const struct gpio_dt_spec encoder_clk =
    GPIO_DT_SPEC_GET(USER_NODE, encoder_a_gpios);

static const struct gpio_dt_spec encoder_dt =
    GPIO_DT_SPEC_GET(USER_NODE, encoder_b_gpios);

static const struct gpio_dt_spec encoder_sw =
    GPIO_DT_SPEC_GET(USER_NODE, encoder_sw_gpios);

/* LM35 ADC specification */
static const struct adc_dt_spec lm35_adc =
    ADC_DT_SPEC_GET_BY_IDX(USER_NODE, 0);

/* ADXL345 accelerometer */
static const struct device *const adxl =
    DEVICE_DT_GET(DT_NODELABEL(adxl345));

/* SG90 Servo PWM specification */
static const struct pwm_dt_spec servo =
    PWM_DT_SPEC_GET(USER_NODE);

/* Servo position limits */
#define SERVO_MIN_ANGLE  0
#define SERVO_MAX_ANGLE  180
#define SERVO_STEP       10

/* Quadrature encoder transition lookup table */
static const int8_t encoder_table[16] = {
     0, -1,  1,  0,
     1,  0,  0, -1,
    -1,  0,  0,  1,
     0,  1, -1,  0
};

/* Set servo position */
static int servo_set_angle(int angle)
{
    uint32_t pulse;

    if (angle < SERVO_MIN_ANGLE ||
        angle > SERVO_MAX_ANGLE) {
        return -EINVAL;
    }

    /* Map 0-180 degrees to 1000-2000 microseconds */
    pulse = PWM_USEC(1000 + (angle * 1000) / 180);

    return pwm_set_pulse_dt(&servo, pulse);
}

int main(void)
{
    int ret;
    int clk_value;
    int dt_value;
    int sw_state;

    int previous_sw_state = 1;

    /* Encoder variables */
    int previous_encoder_state;
    int current_encoder_state;
    int encoder_position = 0;
    int encoder_transition_count = 0;

    /* Servo door position */
    int door_angle = 90;

    int16_t adc_raw;

    struct adc_sequence sequence = {
        .buffer = &adc_raw,
        .buffer_size = sizeof(adc_raw),
    };

    int64_t last_temperature_read = 0;
    int64_t last_accel_read = 0;

    /* Initialize ADXL345 */

    if (!device_is_ready(adxl)) {
        printk("ADXL345 device is not ready!\n");
        return -1;
    }

    printk("ADXL345 initialized successfully!\n");

    /* Initialize rotary encoder */

    if (!gpio_is_ready_dt(&encoder_clk) ||
        !gpio_is_ready_dt(&encoder_dt)) {
        printk("Encoder GPIO device not ready\n");
        return -1;
    }

    ret = gpio_pin_configure_dt(&encoder_clk, GPIO_INPUT);
    if (ret < 0) {
        printk("CLK configuration failed\n");
        return -1;
    }

    ret = gpio_pin_configure_dt(&encoder_dt, GPIO_INPUT);
    if (ret < 0) {
        printk("DT configuration failed\n");
        return -1;
    }

    /* Initialize encoder push button */

    if (!gpio_is_ready_dt(&encoder_sw)) {
        printk("Encoder SW GPIO not ready\n");
        return -1;
    }

    ret = gpio_pin_configure_dt(&encoder_sw, GPIO_INPUT);
    if (ret < 0) {
        printk("SW configuration failed\n");
        return -1;
    }

    clk_value = gpio_pin_get_dt(&encoder_clk);
    dt_value = gpio_pin_get_dt(&encoder_dt);

    if (clk_value < 0 || dt_value < 0) {
        printk("Failed to read initial encoder state\n");
        return -1;
    }

    previous_encoder_state = (clk_value << 1) | dt_value;

    printk("Rotary Encoder Initialized Successfully\n");

    /* Initialize LM35 ADC */

    if (!adc_is_ready_dt(&lm35_adc)) {
        printk("ADC device not ready\n");
        return -1;
    }

    ret = adc_channel_setup_dt(&lm35_adc);
    if (ret < 0) {
        printk("ADC channel setup failed: %d\n", ret);
        return -1;
    }

    ret = adc_sequence_init_dt(&lm35_adc, &sequence);
    if (ret < 0) {
        printk("ADC sequence initialization failed: %d\n", ret);
        return -1;
    }

    printk("LM35 Temperature Sensor Initialized Successfully\n");

    /* Initialize servo PWM */

    if (!pwm_is_ready_dt(&servo)) {
        printk("Servo PWM device not ready\n");
        return -1;
    }

    ret = servo_set_angle(door_angle);

    if (ret < 0) {
        printk("Servo initialization failed: %d\n", ret);
        return -1;
    }

    printk("Servo PWM Initialized Successfully\n");
    printk("Initial Door Position = %d degrees\n", door_angle);

    printk("\nSmart Elevator Monitoring System Started\n");

    /* Main application loop */

    while (1) {

        /* 1. Read encoder push button */

        sw_state = gpio_pin_get_dt(&encoder_sw);

        if (sw_state >= 0) {

            if (previous_sw_state == 1 && sw_state == 0) {

                k_sleep(K_MSEC(30));

                sw_state = gpio_pin_get_dt(&encoder_sw);

                if (sw_state == 0) {
                    printk("Encoder Button Pressed\n");
                }
            }

            previous_sw_state = sw_state;
        }

        /* 2. Rotary encoder position counting */

        clk_value = gpio_pin_get_dt(&encoder_clk);
        dt_value = gpio_pin_get_dt(&encoder_dt);

        if (clk_value >= 0 && dt_value >= 0) {

            current_encoder_state =
                (clk_value << 1) | dt_value;

            if (current_encoder_state != previous_encoder_state) {

                int index =
                    (previous_encoder_state << 2) |
                    current_encoder_state;

                encoder_transition_count += encoder_table[index];

                previous_encoder_state = current_encoder_state;

                /* Clockwise rotation */

                if (encoder_transition_count >= 4) {

                    encoder_position++;

                    if (door_angle < SERVO_MAX_ANGLE) {

                        door_angle += SERVO_STEP;

                        ret = servo_set_angle(door_angle);

                        if (ret == 0) {
                            printk("Door Opening | Angle = %d degrees\n",
                                   door_angle);
                        } else {
                            printk("Servo PWM error: %d\n", ret);
                        }
                    } else {
                        printk("Door Fully Open\n");
                    }

                    encoder_transition_count = 0;
                }

                /* Anticlockwise rotation */

                else if (encoder_transition_count <= -4) {

                    encoder_position--;

                    if (door_angle > SERVO_MIN_ANGLE) {

                        door_angle -= SERVO_STEP;

                        ret = servo_set_angle(door_angle);

                        if (ret == 0) {
                            printk("Door Closing | Angle = %d degrees\n",
                                   door_angle);
                        } else {
                            printk("Servo PWM error: %d\n", ret);
                        }
                    } else {
                        printk("Door Fully Closed\n");
                    }

                    encoder_transition_count = 0;
                }
            }
        }

        /* 3. Read ADXL345 every 100 ms */

        if ((k_uptime_get() - last_accel_read) >= 100) {

            struct sensor_value accel[3];

            ret = sensor_sample_fetch(adxl);

            if (ret == 0) {

                ret = sensor_channel_get(
                    adxl, SENSOR_CHAN_ACCEL_XYZ, accel);

                if (ret == 0) {

                    printk("X: %d.%06d m/s2 | "
                           "Y: %d.%06d m/s2 | "
                           "Z: %d.%06d m/s2\n",
                           accel[0].val1, accel[0].val2,
                           accel[1].val1, accel[1].val2,
                           accel[2].val1, accel[2].val2);

                } else {
                    printk("Acceleration read error: %d\n", ret);
                }

            } else {
                printk("ADXL345 fetch error: %d\n", ret);
            }

            last_accel_read = k_uptime_get();
        }

        /* 4. Read LM35 every 2 seconds */

        if ((k_uptime_get() - last_temperature_read) >= 2000) {

            int32_t adc_sum = 0;
            int32_t adc_average;
            int sample_count = 0;

            for (int i = 0; i < 10; i++) {

                ret = adc_read(lm35_adc.dev, &sequence);

                if (ret < 0) {
                    printk("ADC read failed: %d\n", ret);
                    break;
                }

                adc_sum += adc_raw;
                sample_count++;

                k_sleep(K_MSEC(10));
            }

            if (sample_count == 10) {

                adc_average = adc_sum / sample_count;

                int32_t millivolts = adc_average;

                ret = adc_raw_to_millivolts_dt(
                    &lm35_adc, &millivolts);

                if (ret == 0) {

                    printk("Average ADC = %d | Voltage = %d mV | "
                           "Temperature = %d.%d C\n",
                           adc_average,
                           millivolts,
                           millivolts / 10,
                           millivolts % 10);

                } else {
                    printk("ADC conversion failed: %d\n", ret);
                }
            }

            last_temperature_read = k_uptime_get();
        }

        /* Encoder polling interval */

        k_sleep(K_MSEC(5));
    }

    return 0;
}
