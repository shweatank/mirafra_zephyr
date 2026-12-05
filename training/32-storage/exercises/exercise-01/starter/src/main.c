/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/device.h>
#include <zephyr/drivers/flash.h>
#include <zephyr/storage/flash_map.h>
#include <zephyr/fs/nvs.h>
#include <errno.h>
static struct nvs_fs fs;
int main(void)
{
    struct flash_pages_info page;
    fs.flash_device=FIXED_PARTITION_DEVICE(storage_partition);
    fs.offset=FIXED_PARTITION_OFFSET(storage_partition);
    if (!device_is_ready(fs.flash_device)) { return -ENODEV; }
    int rc=flash_get_page_info_by_offs(fs.flash_device,fs.offset,&page);
    if (rc) { return rc; }
    fs.sector_size=page.size;
    fs.sector_count=3;
    if ((uint64_t)fs.sector_size*fs.sector_count>FIXED_PARTITION_SIZE(storage_partition)) { return -EINVAL; }
    rc=nvs_mount(&fs);
    if (rc) { return rc; }
    uint32_t count=0;
    ssize_t n=nvs_read(&fs,1,&count,sizeof(count));
    if (n<0 && n!=-ENOENT) { return (int)n; }
    if (n>=0 && n!=sizeof(count)) { return -EINVAL; }
    count++;
    n=nvs_write(&fs,1,&count,sizeof(count));
    printk("stored_boot_count=%u write_rc=%d\n",count,(int)n);
    return n<0 ? (int)n : 0;
}
