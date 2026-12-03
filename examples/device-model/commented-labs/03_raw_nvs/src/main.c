#include <zephyr/kernel.h> /* Basic utility macros. */
#include <zephyr/device.h> /* Device readiness check. */
#include <zephyr/drivers/flash.h> /* Erase-page information. */
#include <zephyr/storage/flash_map.h> /* Partition metadata. */
#include <zephyr/fs/nvs.h> /* NVS mount, read and write. */
#include <zephyr/sys/printk.h> /* Lab output. */
#include <errno.h> /* Distinguish an absent value. */
#define STORE storage_partition /* Existing board region. */
static struct nvs_fs fs; /* This project exclusively owns the region. */
int main(void)
{
    const struct device *dev = FIXED_PARTITION_DEVICE(STORE); /* Flash. */
    if (!device_is_ready(dev)) { printk("flash unavailable\n"); return 0; }
    struct flash_pages_info page; /* Physical erase-unit geometry. */
    fs.flash_device = dev; /* Bind NVS to the correct flash driver. */
    fs.offset = FIXED_PARTITION_OFFSET(STORE); /* Device-relative offset. */
    int rc = flash_get_page_info_by_offs(dev, fs.offset, &page); /* Query. */
    if (rc != 0) { printk("geometry %d\n", rc); return 0; } /* Stop. */
    fs.sector_size = page.size; /* nRF52840 internal pages are uniform. */
    fs.sector_count = FIXED_PARTITION_SIZE(STORE) / page.size; /* Capacity. */
    if (fs.sector_count < 2) { printk("need two sectors\n"); return 0; }
    rc = nvs_mount(&fs); /* Recover the most recent complete records. */
    if (rc != 0) { printk("mount %d\n", rc); return 0; } /* No writes. */
    uint32_t boots = 0; /* Default for an empty storage region. */
    ssize_t n = nvs_read(&fs, 1, &boots, sizeof(boots)); /* Read ID 1. */
    if (n == -ENOENT) { boots = 0; } /* First boot is expected. */
    else if (n != sizeof(boots)) { /* Reject bad size or other errors. */
        printk("read %d\n", (int)n); return 0; /* Preserve evidence. */
    }
    boots++; /* Count this successfully processed boot. */
    n = nvs_write(&fs, 1, &boots, sizeof(boots)); /* Append new value. */
    if (n < 0) { printk("write %d\n", (int)n); return 0; } /* Failure. */
    printk("boots=%u\n", boots); /* Power-cycle and expect an increment. */
    return 0; /* Main exits after the one-shot storage transaction. */
}
