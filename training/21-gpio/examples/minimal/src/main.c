#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/sys/printk.h>
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);
int main(void)
{
    if (!gpio_is_ready_dt(&led)) { printk("GPIO unavailable\n"); return 0; }
    int rc = gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
    if (rc < 0) { printk("configure: %d\n", rc); return 0; }
    while (1) {
        rc = gpio_pin_toggle_dt(&led); /* Respect board polarity. */
        if (rc < 0) { printk("toggle: %d\n", rc); return 0; }
        k_sleep(K_MSEC(500));
    }
}
