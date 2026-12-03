#include <zephyr/kernel.h> /* Utility macros. */
#include <zephyr/settings/settings.h> /* Persistent named keys. */
#include <zephyr/sys/byteorder.h> /* Stable encoding across builds. */
#include <zephyr/sys/printk.h> /* Diagnostics. */
#include <errno.h> /* Handler error values. */
#include <string.h> /* Exact key comparison. */
static uint32_t period_ms = 1000; /* Default when no saved key exists. */
static int td_set(const char *key, size_t len,
    settings_read_cb read_cb, void *cb_arg) /* Called during load. */
{
    if (strcmp(key, "period") != 0) { return -ENOENT; } /* Other key. */
    uint8_t wire[4]; /* Stable, padding-free representation. */
    if (len != sizeof(wire)) { return -EINVAL; } /* Schema check. */
    int n = read_cb(cb_arg, wire, sizeof(wire)); /* Backend reads bytes. */
    if (n < 0) { return n; } /* Preserve the backend error. */
    if (n != sizeof(wire)) { return -EIO; } /* Reject truncated data. */
    uint32_t value = sys_get_le32(wire); /* Decode explicit byte order. */
    if (value < 100 || value > 60000) { return -EINVAL; } /* Bounds. */
    period_ms = value; /* Restore only a validated value. */
    return 0; /* Accept this key. */
}
SETTINGS_STATIC_HANDLER_DEFINE(td_cfg, "td", NULL, td_set, NULL, NULL);
int main(void) /* One-shot persistence demonstration. */
{
    int rc = settings_subsys_init(); /* Initialize backend ownership. */
    if (rc != 0) { printk("settings init %d\n", rc); return 0; }
    rc = settings_load(); /* Dispatch saved keys to their handlers. */
    if (rc != 0) { printk("settings load %d\n", rc); return 0; }
    printk("restored period=%u ms\n", period_ms); /* Observe old state. */
    uint32_t next = period_ms == 1000 ? 2000 : 1000; /* Visible toggle. */
    uint8_t wire[4]; /* Persist a version-independent integer encoding. */
    sys_put_le32(next, wire); /* Encode four bytes little endian. */
    rc = settings_save_one("td/period", wire, sizeof(wire)); /* Commit. */
    if (rc != 0) { printk("save %d\n", rc); return 0; } /* Report failure. */
    period_ms = next; /* Apply only after this one-shot save succeeded. */
    printk("saved period=%u ms\n", period_ms); /* Reset to verify. */
    return 0; /* No background owner changes the value in this lab. */
}
