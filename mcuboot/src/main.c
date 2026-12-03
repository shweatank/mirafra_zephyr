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
    printk("APP1 v1.0.0: baseline firmware\n");
    /* Baseline acceptance is deliberate for this teaching image only. */
    int err = boot_write_img_confirmed();
    printk("Baseline confirmation result: %d\n", err);
    heartbeat(); /* Continue normal application operation. */
    return 0;
}
