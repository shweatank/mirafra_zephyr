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
    printk("APP2: deliberate health-check failure\n");
    if (!boot_is_img_confirmed()) { /* Fail only the trial, not accepted boots. */
        k_sleep(K_SECONDS(3));
        printk("Resetting WITHOUT confirmation\n");
        sys_reboot(SYS_REBOOT_COLD); /* MCUboot restores confirmed App1. */
    }
    heartbeat(); /* Continue normal application operation. */
    return 0;
}
