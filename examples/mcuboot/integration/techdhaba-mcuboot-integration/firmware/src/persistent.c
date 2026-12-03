/* SPDX-License-Identifier: Apache-2.0 */
#include <errno.h>
#include <string.h>
#include <stdlib.h>
#include <zephyr/kernel.h>
#include <zephyr/settings/settings.h>
#include <zephyr/shell/shell.h>
static uint32_t interval = 30; /* Stable four-byte schema shared by App1 and App2. */
static int restore(const char *name, size_t len, settings_read_cb read_cb, void *arg)
{
    if (strcmp(name, "interval") != 0) { return -ENOENT; }
    if (len != sizeof(interval)) { return -EINVAL; }
    uint8_t raw[4];                      /* Explicit little-endian persistent schema. */
    int rc = read_cb(arg, raw, sizeof(raw));
    if (rc != sizeof(raw)) { return rc < 0 ? rc : -EIO; }
    uint32_t value = (uint32_t)raw[0] | ((uint32_t)raw[1] << 8) |
                     ((uint32_t)raw[2] << 16) | ((uint32_t)raw[3] << 24);
    if (value == 0 || value > 86400) { return -EINVAL; }
    interval = value;
    return 0;
}
SETTINGS_STATIC_HANDLER_DEFINE(td, "td", NULL, restore, NULL, NULL);
int lab_settings_init(void)
{
    int rc = settings_subsys_init();
    if (rc == 0) { rc = settings_load_subtree("td"); }
    printk("settings rc=%d interval=%u\n", rc, (unsigned)interval);
    return rc;
}
static int cfg(const struct shell *sh, size_t argc, char **argv)
{
    if (argc == 2) {
        char *end;
        errno = 0;
        unsigned long value = strtoul(argv[1], &end, 10);
        if (errno || *end || value == 0 || value > 86400) { return -EINVAL; }
        uint8_t raw[4] = {value, value >> 8, value >> 16, value >> 24};
        int rc = settings_save_one("td/interval", raw, sizeof(raw));
        if (rc != 0) { return rc; }
        interval = value;                /* Change RAM only after successful persistence. */
    }
    shell_print(sh, "interval=%u", (unsigned)interval);
    return 0;
}
SHELL_CMD_ARG_REGISTER(cfg, NULL, "cfg [seconds]: read/save interval", cfg, 1, 1);
