#include <zephyr/kernel.h> /* Timing and utility definitions. */
#include <zephyr/dfu/mcuboot.h> /* Image state and confirmation APIs. */
#include <zephyr/sys/printk.h> /* Console trace. */
static bool health_check(void) /* Replace with real product checks. */
{
    k_sleep(K_SECONDS(3)); /* Simulated initialization window. */
    return true; /* Teaching stub: validates no actual peripheral. */
}
int main(void) /* The application runs after MCUboot validation. */
{
    printk("application started\n"); /* Separate app/bootloader traces. */
    if (!health_check()) { /* Product-specific boot acceptance gate. */
        printk("health failed: remain unconfirmed\n"); /* Allow recovery. */
        return 0; /* A later reset is required to exercise test revert. */
    }
    if (!boot_is_img_confirmed()) { /* Only mark an unconfirmed image. */
        int rc = boot_write_img_confirmed(); /* Persist boot acceptance. */
        if (rc != 0) { printk("confirm %d\n", rc); return 0; } /* Failure. */
    }
    printk("image confirmed\n"); /* Health and confirmation completed. */
    return 0; /* Background work is absent in this minimal app. */
}
