#include <errno.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/sys/printk.h>

static const struct gpio_dt_spec led =
    GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);

int main(void)
{
    if (!gpio_is_ready_dt(&led)) {
        printk("LED GPIO controller is unavailable\n");
        return -ENODEV;
    }
    int rc = gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
    if (rc < 0) {
        printk("LED configuration failed: %d\n", rc);
        return rc;
    }
    for (;;) {
        rc = gpio_pin_toggle_dt(&led);
        if (rc < 0) {
            printk("LED toggle failed: %d\n", rc);
            return rc;
        }
        k_msleep(500);
    }
    return 0;
}
