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
    printk("Confirmed: %d\n", boot_is_img_confirmed());
    int action = mcuboot_swap_type(); /* Read next action, not last action. */
    switch (action) {
    case BOOT_SWAP_TYPE_NONE: printk("No swap pending\n"); break;
    case BOOT_SWAP_TYPE_TEST: printk("Test upgrade pending\n"); break;
    case BOOT_SWAP_TYPE_PERM: printk("Permanent upgrade pending\n"); break;
    case BOOT_SWAP_TYPE_REVERT: printk("Revert expected on reset\n"); break;
    case BOOT_SWAP_TYPE_FAIL: printk("Swap failure state\n"); break;
    default: printk("Other/error action: %d\n", action); break;
    }
    heartbeat(); /* Continue normal application operation. */
    return 0;
}
