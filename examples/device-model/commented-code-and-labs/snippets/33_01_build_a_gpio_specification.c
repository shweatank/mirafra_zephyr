#include <zephyr/kernel.h> /* Import zephyr/kernel.h declarations. */
#include <zephyr/device.h> /* Import zephyr/device.h declarations. */
#include <zephyr/devicetree.h> /* Import zephyr/devicetree.h declarations. */
#include <zephyr/drivers/gpio.h> /* Import zephyr/drivers/gpio.h declarations. */
#include <errno.h> /* Import errno.h declarations. */

static const struct gpio_dt_spec led = /* Keep fixed configuration in persistent, read-only storage. */
    GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios); /* Extract controller, pin and polarity from Devicetree. */
static const struct gpio_dt_spec button = /* Keep fixed configuration in persistent, read-only storage. */
    GPIO_DT_SPEC_GET(DT_ALIAS(sw0), gpios); /* Extract controller, pin and polarity from Devicetree. */
