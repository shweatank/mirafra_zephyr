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
    /* Use only after deciding to give up trial-boot rollback for this update. */
    int err = boot_request_upgrade(BOOT_UPGRADE_PERMANENT);
    if (err == 0) {
        sys_reboot(SYS_REBOOT_COLD); /* Ask MCUboot to install permanently. */
    }
    printk("Permanent request failed: %d\n", err);
    heartbeat(); /* Continue normal application operation. */
    return 0;
}
