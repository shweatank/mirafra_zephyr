#include <zephyr/kernel.h> /* Import zephyr/kernel.h declarations. */
#include <zephyr/drivers/gpio.h> /* Import zephyr/drivers/gpio.h declarations. */
#include <zephyr/sys/printk.h> /* Import zephyr/sys/printk.h declarations. */

static const struct gpio_dt_spec led = /* Keep fixed configuration in persistent, read-only storage. */
    GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios); /* Extract controller, pin and polarity from Devicetree. */
static const struct gpio_dt_spec button = /* Keep fixed configuration in persistent, read-only storage. */
    GPIO_DT_SPEC_GET(DT_ALIAS(sw0), gpios); /* Extract controller, pin and polarity from Devicetree. */

int main(void) /* Declare the local value, buffer or state used below. */
{ /* Begin the function or control-flow body. */
    if (!gpio_is_ready_dt(&led) || !gpio_is_ready_dt(&button)) { /* Check the GPIO controller before using the pin. */
        printk("GPIO controller not ready\n"); /* Print the diagnostic or measurement in thread context. */
        return 0; /* Return the result to the caller without hiding errors. */
    } /* Close the current scope or structure definition. */
    int ret = gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE); /* Apply pin direction and combine Devicetree flags. */
    if (ret == 0) ret = gpio_pin_configure_dt(&button, GPIO_INPUT); /* Apply pin direction and combine Devicetree flags. */
    if (ret < 0) { printk("configure: %d\n", ret); return 0; } /* Print the diagnostic or measurement in thread context. */
    int previous = gpio_pin_get_dt(&button); /* Read logical input state, accounting for polarity. */
    if (previous < 0) return 0; /* Handle the negative error before using the result. */
    for (;;) { /* Repeat the bounded work or application service loop. */
        int now = gpio_pin_get_dt(&button); /* Read logical input state, accounting for polarity. */
        if (now < 0) { printk("read: %d\n", now); return 0; } /* Print the diagnostic or measurement in thread context. */
        if (now == 1 && previous == 0) { /* Check this condition before taking the following path. */
            ret = gpio_pin_toggle_dt(&led); /* Toggle the selected output and preserve its error status. */
            if (ret < 0) { printk("toggle: %d\n", ret); return 0; } /* Print the diagnostic or measurement in thread context. */
        } /* Close the current scope or structure definition. */
        previous = now; /* Complete the current declaration or update the shown state. */
        k_msleep(10); /* Sleep in thread context and let other threads run. */
    } /* Close the current scope or structure definition. */
} /* Close the current scope or structure definition. */
