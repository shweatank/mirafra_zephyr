/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>

static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);
static const struct gpio_dt_spec second_led = GPIO_DT_SPEC_GET(DT_ALIAS(led1), gpios);
static const struct gpio_dt_spec button = GPIO_DT_SPEC_GET(DT_ALIAS(sw0), gpios);
volatile int td_gpio_error;

int main(void)
{
    if (!gpio_is_ready_dt(&led) || !gpio_is_ready_dt(&button)) {
        td_gpio_error = -ENODEV;
        return 0;
    }
    td_gpio_error = gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
    if (!td_gpio_error) {
        td_gpio_error = gpio_pin_configure_dt(&button, GPIO_INPUT | GPIO_PULL_DOWN);
    }
    if (td_gpio_error) {
        return 0;
    }
    td_gpio_error=gpio_pin_configure_dt(&second_led,GPIO_OUTPUT_INACTIVE);
    if (td_gpio_error) { return 0; }
    int candidate = 0;
    int stable = 0;
    unsigned int count = 0;
    for (;;) {
        int value = gpio_pin_get_dt(&button);
        if (value < 0) {
            td_gpio_error = value;
            return 0;
        }
        if (value != candidate) {
            candidate = value;
            count = 1;
        } else if (count < 3) {
            count++;
        }
        /* Three equal observations filter short contact changes. */
        if (count == 3 && stable != candidate) {
            stable = candidate;
            td_gpio_error = gpio_pin_set_dt(&led, stable);
            if (!td_gpio_error) { td_gpio_error=gpio_pin_set_dt(&second_led,stable); }
            if (td_gpio_error) {
                return 0;
            }
        }
        k_msleep(10);
    }
}
