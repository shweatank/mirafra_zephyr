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

#include <errno.h>                     /* Error constants. */
#include <zephyr/drivers/watchdog.h>     /* Hardware watchdog APIs. */

int main(void)
{
    if (boot_is_img_confirmed()) { /* Demonstrate the failure only on a trial. */
        printk("Already accepted; skipping intentional watchdog failure\n");
    } else {
        const struct device *wdt = DEVICE_DT_GET(DT_ALIAS(watchdog0));
        if (!device_is_ready(wdt)) { return -ENODEV; }
        struct wdt_timeout_cfg timeout = {
            .window = { .min = 0, .max = 5000 }, /* Nominal 5-second timeout. */
            .callback = NULL,                  /* Hardware reset, no callback. */
            .flags = WDT_FLAG_RESET_SOC,        /* Request SoC reset. */
        };
        int channel = wdt_install_timeout(wdt, &timeout);
        if (channel < 0) { return channel; }
        int err = wdt_setup(wdt, 0); /* Start the hardware watchdog. */
        if (err != 0) { return err; }
        printk("Trial: not feeding watchdog and not confirming image\n");
        while (1) { k_sleep(K_SECONDS(1)); } /* Simulated stalled application. */
    }
    heartbeat(); /* Continue normal application operation. */
    return 0;
}
