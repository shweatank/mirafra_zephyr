/* Consumer fragments after adapting the overlay. */
static const struct gpio_dt_spec led = /* Keep fixed configuration in persistent, read-only storage. */
    GPIO_DT_SPEC_GET(DT_ALIAS(training_led), gpios); /* Extract controller, pin and polarity from Devicetree. */
static const struct gpio_dt_spec button = /* Keep fixed configuration in persistent, read-only storage. */
    GPIO_DT_SPEC_GET(DT_ALIAS(training_button), gpios); /* Extract controller, pin and polarity from Devicetree. */
