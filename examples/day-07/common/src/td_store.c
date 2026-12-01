/* SPDX-License-Identifier: Apache-2.0 */
#include "td_store.h"
#include <errno.h>
#include <zephyr/kernel.h>
#if defined(CONFIG_NVS)
#include <zephyr/drivers/flash.h>
#include <zephyr/fs/nvs.h>
#include <zephyr/storage/flash_map.h>
static struct nvs_fs fs;
#define CFG_ID 1
int td_store_init(void)
{
    const struct flash_area *fa;
    struct flash_pages_info page;
    int rc = flash_area_open(FIXED_PARTITION_ID(storage_partition), &fa);
    if (rc)
        return rc;
    if (!device_is_ready(fa->fa_dev)) {
        flash_area_close(fa);
        return -ENODEV;
    }
    rc = flash_get_page_info_by_offs(fa->fa_dev, fa->fa_off, &page);
    if (rc) {
        flash_area_close(fa);
        return rc;
    }
    /* Three same-sized erase sectors; NVS needs a power-of-two sector size. */
    if (!page.size || page.size > UINT16_MAX || (page.size & (page.size - 1)) ||
        fa->fa_off % page.size || (size_t)fa->fa_size < 3u * page.size) {
        flash_area_close(fa);
        return -EINVAL;
    }
    for (unsigned int i = 0; i < 3; i++) {
        struct flash_pages_info p;
        rc = flash_get_page_info_by_offs(fa->fa_dev, fa->fa_off + i * page.size, &p);
        if (rc || p.size != page.size) {
            flash_area_close(fa);
            return rc ? rc : -EINVAL;
        }
    }
    fs.flash_device = fa->fa_dev;
    fs.offset = fa->fa_off;
    fs.sector_size = (uint16_t)page.size;
    fs.sector_count = 3;
    rc = nvs_mount(&fs);
    flash_area_close(fa);
    return rc;
}
int td_store_load(struct app_cfg *cfg)
{
    uint8_t raw[TD_CONFIG_BYTES];
    ssize_t n = nvs_read(&fs, CFG_ID, raw, sizeof(raw));
    if (n == -ENOENT) {
        *cfg = td_defaults;
        return 0;
    }
    if (n < 0)
        return (int)n;
    if (!td_config_decode(raw, (size_t)n, cfg)) {
        printk("NVS schema/length/range invalid; using defaults\n");
        *cfg = td_defaults;
    }
    return 0;
}
int td_store_save(const struct app_cfg *cfg)
{
    if (!td_config_valid(cfg))
        return -EINVAL;
    uint8_t raw[TD_CONFIG_BYTES];
    td_config_encode(cfg, raw);
    ssize_t n = nvs_write(&fs, CFG_ID, raw, sizeof(raw));
    return n < 0 ? (int)n : 0; /* Zero means unchanged. */
}
#else
/* Console pipeline mode does not pretend to persist across resets. */
int td_store_init(void)
{
    printk("NVS disabled: volatile demonstration\n");
    return 0;
}
int td_store_load(struct app_cfg *cfg)
{
    *cfg = td_defaults;
    return 0;
}
int td_store_save(const struct app_cfg *cfg) { return td_config_valid(cfg) ? 0 : -EINVAL; }
#endif
