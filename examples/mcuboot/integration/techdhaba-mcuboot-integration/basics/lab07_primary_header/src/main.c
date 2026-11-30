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

#include <zephyr/storage/flash_map.h> /* Partition-ID macros. */

int main(void)
{
    struct mcuboot_img_header header; /* MCUboot parsed-header representation. */
    int err = boot_read_bank_header(FIXED_PARTITION_ID(slot0_partition),
                                   &header, sizeof(header));
    if (err == 0 && header.mcuboot_version == 1) {
        printk("Primary version %u.%u.%u+%u\n",
               (unsigned)header.h.v1.sem_ver.major,
               (unsigned)header.h.v1.sem_ver.minor,
               (unsigned)header.h.v1.sem_ver.revision,
               (unsigned)header.h.v1.sem_ver.build_num);
    } else {
        printk("Header read error=%d, or unsupported format\n", err);
    }
    heartbeat(); /* Continue normal application operation. */
    return 0;
}
