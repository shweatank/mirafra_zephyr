#include <zephyr/kernel.h>
#include <zephyr/settings/settings.h>
#include <zephyr/sys/printk.h>
#include <string.h>
#include <errno.h>
static uint32_t period = 1000;
static int load(const char *name, size_t len, settings_read_cb read_cb, void *arg)
{
    if (strcmp(name, "period") != 0) { return -ENOENT; }
    if (len != sizeof(period)) { return -EINVAL; }
    uint32_t candidate;
    int n = read_cb(arg, &candidate, sizeof(candidate));
    if (n != sizeof(candidate)) { return -EIO; }
    if (candidate < 10 || candidate > 60000) { return -EINVAL; }
    period = candidate; return 0;
}
SETTINGS_STATIC_HANDLER_DEFINE(td, "td", NULL, load, NULL, NULL);
int main(void)
{
    int rc = settings_subsys_init();
    if (rc) { printk("init=%d\n", rc); return 1; }
    rc = settings_load();
    if (rc) { printk("load=%d\n", rc); return 1; }
    printk("loaded period=%u ms\n", period);
    period = period == 1000 ? 2000 : 1000;
    rc = settings_save_one("td/period", &period, sizeof(period));
    printk("save period=%u rc=%d\n", period, rc);
    return rc ? 1 : 0;
}
