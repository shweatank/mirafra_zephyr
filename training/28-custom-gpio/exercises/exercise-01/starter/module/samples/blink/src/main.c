/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>

static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);
volatile int td_gpio_error; /* Inspect in GDB if the LED does not blink. */

int main(void)
{
    if (!gpio_is_ready_dt(&led)) {
        td_gpio_error = -ENODEV;
        return 0;
    }
    td_gpio_error = gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
    if (td_gpio_error) {
        return 0;
    }
    for (;;) {
        td_gpio_error = gpio_pin_toggle_dt(&led);
        if (td_gpio_error) {
            return 0;
        }
        k_msleep(500);
    }
}
