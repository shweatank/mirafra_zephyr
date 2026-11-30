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


int main(void)
{
    printk("APP2 v2.0.0: trial firmware\n");
    if (!boot_is_img_confirmed()) { /* Only process an unconfirmed trial. */
        k_sleep(K_SECONDS(3));     /* Simulate initialization time. */
        bool healthy = true;      /* Replace with real subsystem checks. */
        if (healthy) {
            int err = boot_write_img_confirmed(); /* Accept this image. */
            printk("Confirmation returned %d\n", err);
            if (err != 0) {
                sys_reboot(SYS_REBOOT_COLD); /* Revert on confirmation failure. */
            }
        } else {
            sys_reboot(SYS_REBOOT_COLD); /* Reset without confirming. */
        }
    }
    heartbeat(); /* Continue normal application operation. */
    return 0;
}
