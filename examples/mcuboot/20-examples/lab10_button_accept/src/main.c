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

#include <errno.h>                   /* Error constants. */
#include <zephyr/drivers/gpio.h>       /* Button GPIO access. */
static const struct gpio_dt_spec button = GPIO_DT_SPEC_GET(DT_ALIAS(sw0), gpios);

int main(void)
{
    if (!boot_is_img_confirmed()) {
        if (!gpio_is_ready_dt(&button)) { return -ENODEV; }
        int err = gpio_pin_configure_dt(&button, GPIO_INPUT);
        if (err != 0) { return err; }
        bool approved = false;
        int64_t deadline = k_uptime_get() + 15000; /* 15-second approval window. */
        printk("Press sw0 to accept trial firmware\n");
        while (k_uptime_get() < deadline) {
            int pressed = gpio_pin_get_dt(&button); /* Logical, honors ACTIVE_LOW. */
            if (pressed < 0) { break; }             /* Treat read error as rejection. */
            if (pressed > 0) { approved = true; break; }
            k_sleep(K_MSEC(20));                    /* Poll without busy-waiting. */
        }
        if (approved) {
            err = boot_write_img_confirmed();      /* Persist acceptance. */
            if (err == 0) { printk("Trial accepted\n"); }
            else { sys_reboot(SYS_REBOOT_COLD); }
        } else {
            sys_reboot(SYS_REBOOT_COLD);            /* Timeout/error: revert. */
        }
    }
    heartbeat(); /* Continue normal application operation. */
    return 0;
}
