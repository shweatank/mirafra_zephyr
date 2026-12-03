#include <zephyr/kernel.h>       /* Thread delays and kernel APIs. */
#include <zephyr/dfu/mcuboot.h>  /* MCUboot state and upgrade APIs. */
#include <zephyr/sys/printk.h>   /* Console output. */
#include <zephyr/sys/reboot.h>   /* Software reset. */

static void heartbeat(void)
{
    while (1) {                         /* Keep the demonstration alive. */
        printk("Application alive\n");   /* Observe which firmware is running. */
        k_sleep(K_SECONDS(5));          /* Yield to other threads. */
    }
}

#include <errno.h>                   /* ENODEV. */
#include <zephyr/drivers/gpio.h>       /* GPIO APIs. */
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);

int main(void)
{
    if (!device_is_ready(led.port)) { /* Validate the GPIO controller. */
        printk("Required GPIO controller unavailable\n");
        if (!boot_is_img_confirmed()) {
            sys_reboot(SYS_REBOOT_COLD); /* Reject an unhealthy trial. */
        }
        return -ENODEV;
    }
    int err = gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
    if (err == 0) {
        err = gpio_pin_set_dt(&led, 1); /* Drive the logical active level. */
    }
    if (err != 0) {
        printk("GPIO operation failed: %d\n", err);
        if (!boot_is_img_confirmed()) { sys_reboot(SYS_REBOOT_COLD); }
        return err;
    }
    if (!boot_is_img_confirmed()) {
        err = boot_write_img_confirmed(); /* Accept only after required checks. */
        if (err != 0) { sys_reboot(SYS_REBOOT_COLD); }
    }
    heartbeat(); /* Continue normal application operation. */
    return 0;
}
