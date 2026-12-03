#include <zephyr/kernel.h>
#include <errno.h>
#include <zephyr/fs/nvs.h>
#include <zephyr/storage/flash_map.h>
#include <zephyr/drivers/flash.h>
#include <zephyr/sys/printk.h>
#define STORE FIXED_PARTITION_ID(storage_partition)
static struct nvs_fs fs;
int main(void)
{
    const struct flash_area *area;
    struct flash_pages_info info;
    int rc = flash_area_open(STORE, &area);
    if (rc) { printk("open: %d\n", rc); return 0; }
    fs.flash_device = area->fa_dev; fs.offset = area->fa_off;
    rc = flash_get_page_info_by_offs(fs.flash_device, fs.offset, &info);
    if (rc) { printk("page: %d\n", rc); flash_area_close(area); return 0; }
    fs.sector_size = info.size; fs.sector_count = 2;
    if (area->fa_size < 2 * info.size) { printk("partition too small\n"); flash_area_close(area); return 0; }
    rc = nvs_mount(&fs);
    if (rc) { printk("mount: %d\n", rc); flash_area_close(area); return 0; }
    uint32_t count = 0;
    ssize_t n = nvs_read(&fs, 1, &count, sizeof(count));
    if (n == -ENOENT) { count = 0; }
    else if (n != sizeof(count)) { printk("invalid record: %d\n", (int)n); flash_area_close(area); return 0; }
    count++;
    n = nvs_write(&fs, 1, &count, sizeof(count));
    printk("boot count=%u write=%d\n", count, (int)n);
    flash_area_close(area);
    return 0;
}
