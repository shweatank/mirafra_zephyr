/* Consumer fragment with a valid reset-gpios binding. */
static const struct gpio_dt_spec reset = /* Keep fixed configuration in persistent, read-only storage. */
    GPIO_DT_SPEC_GET(DT_NODELABEL(my_device), reset_gpios); /* Extract controller, pin and polarity from Devicetree. */
