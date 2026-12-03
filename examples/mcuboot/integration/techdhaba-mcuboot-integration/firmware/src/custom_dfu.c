/* SPDX-License-Identifier: Apache-2.0 */
/* Deliberately limited to uniform-page MOVE-swap layouts with conventional slots. */
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <zephyr/kernel.h>
#include <zephyr/dfu/flash_img.h>
#include <zephyr/dfu/mcuboot.h>
#include <zephyr/storage/flash_map.h>
#include <zephyr/drivers/flash.h>
#include <zephyr/shell/shell.h>
#include <zephyr/sys/hex.h>
#if !defined(CONFIG_MCUBOOT_BOOTLOADER_MODE_SWAP_USING_MOVE)
#error "Custom lab requires MOVE swap; use MCUmgr for other algorithms"
#endif
static struct flash_img_context writer;
static bool active;
static size_t expected, received;
static uint8_t digest[32];
static void discard(void)
{
    if (writer.flash_area) { flash_area_close(writer.flash_area); }
    memset(&writer, 0, sizeof(writer));
    active = false;                     /* Never mark an incomplete transfer pending. */
}
static int number(const char *s, size_t *value)
{
    char *end;
    errno = 0;
    unsigned long n = strtoul(s, &end, 10);
    if (errno || !*s || *end || *s == '-') { return -EINVAL; }
    *value = n;
    return 0;
}
static int begin(const struct shell *sh, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    if (active || !boot_is_img_confirmed() || mcuboot_swap_type() != BOOT_SWAP_TYPE_NONE) {
        return -EBUSY;                  /* Do not destroy rollback data of a trial. */
    }
    size_t bytes;
    if (number(argv[1], &bytes) || bytes < 32 || strlen(argv[2]) != 64 ||
        hex2bin(argv[2], 64, digest, sizeof(digest)) != sizeof(digest)) { return -EINVAL; }
    const struct flash_area *fa;
    int rc = flash_area_open(FIXED_PARTITION_ID(slot1_partition), &fa);
    if (rc != 0) { return rc; }
    struct flash_pages_info first, last;
    rc = flash_get_page_info_by_offs(fa->fa_dev, fa->fa_off, &first);
    if (rc == 0) { rc = flash_get_page_info_by_offs(fa->fa_dev,
                    fa->fa_off + fa->fa_size - 1, &last); }
    /* This lab requires uniform geometry as supplied by the reference nRF board. */
    if (rc != 0 || first.size != last.size) { flash_area_close(fa); return -ENOTSUP; }
    off_t trailer = boot_get_trailer_status_offset(fa->fa_size);
    size_t slot_min = MIN(FIXED_PARTITION_SIZE(slot0_partition), fa->fa_size);
    size_t reserve = 2 * first.size + CONFIG_IMG_BLOCK_BUF_SIZE;
    if (trailer <= 0 || (size_t)trailer <= reserve || slot_min <= reserve ||
        bytes > MIN((size_t)trailer - reserve, slot_min - reserve)) {
        flash_area_close(fa); return -EFBIG;
    }
    /* Erase only secondary, including stale metadata; primary stays untouched. */
    rc = flash_area_erase(fa, 0, fa->fa_size);
    flash_area_close(fa);
    if (rc != 0) { return rc; }
    rc = flash_img_init(&writer);        /* Matching Zephyr writer owns buffering. */
    if (rc != 0) { discard(); return rc; }
    expected = bytes; received = 0; active = true;
    shell_print(sh, "DFU_OK BEGIN");
    return 0;
}
static int data(const struct shell *sh, size_t argc, char **argv)
{
    ARG_UNUSED(argc);
    size_t offset;
    uint8_t chunk[128];
    size_t chars = strlen(argv[2]);
    if (!active || number(argv[1], &offset) || offset != received ||
        chars == 0 || chars > sizeof(chunk) * 2 || chars % 2) { return -EINVAL; }
    size_t len = hex2bin(argv[2], chars, chunk, sizeof(chunk));
    if (len != chars / 2 || len > expected - received) { return -EINVAL; }
    int rc = flash_img_buffered_write(&writer, chunk, len, false);
    if (rc != 0) { discard(); return rc; }
    received += len;                     /* Account only successfully accepted bytes. */
    shell_print(sh, "DFU_OK DATA %u", (unsigned)received);
    return 0;
}
static int finish(const struct shell *sh, size_t argc, char **argv)
{
    ARG_UNUSED(argc); ARG_UNUSED(argv);
    if (!active || received != expected) { return -EINVAL; }
    int rc = flash_img_buffered_write(&writer, NULL, 0, true); /* Flush final block. */
    if (rc == 0) {
        struct flash_img_check check = {.match = digest, .clen = expected};
        rc = flash_img_check(&writer, &check, FIXED_PARTITION_ID(slot1_partition));
    }
    if (rc == 0) { rc = boot_request_upgrade(BOOT_UPGRADE_TEST); }
    discard();                           /* SHA match is transport integrity, not trust. */
    if (rc == 0) { shell_print(sh, "DFU_OK FINISH: use lab reset"); }
    return rc;                           /* MCUboot authenticates before execution. */
}
static int abort_cmd(const struct shell *sh, size_t argc, char **argv)
{
    ARG_UNUSED(argc); ARG_UNUSED(argv);
    discard(); shell_print(sh, "DFU_OK ABORT"); return 0;
}
SHELL_STATIC_SUBCMD_SET_CREATE(dfu_sub,
    SHELL_CMD_ARG(begin, NULL, "begin SIZE SHA256", begin, 3, 0),
    SHELL_CMD_ARG(data, NULL, "data OFFSET HEX", data, 3, 0),
    SHELL_CMD_ARG(finish, NULL, "finish", finish, 1, 0),
    SHELL_CMD_ARG(abort, NULL, "abort", abort_cmd, 1, 0),
    SHELL_SUBCMD_SET_END);
SHELL_CMD_REGISTER(dfu, &dfu_sub, "Custom inactive-slot transfer", NULL);
