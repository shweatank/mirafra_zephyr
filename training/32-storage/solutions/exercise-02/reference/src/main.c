/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/settings/settings.h>
#include <zephyr/zbus/zbus.h>
#include <string.h>
#include <errno.h>
static int32_t threshold=30000;
static int32_t interval_ms=100;
static int load(const char *name,size_t len,settings_read_cb read_cb,void *arg)
{
    if (!strcmp(name,"interval_ms")) {
        if (len!=sizeof(interval_ms)) { return -EINVAL; }
        int32_t value;
        int n=read_cb(arg,&value,sizeof(value));
        if (n!=sizeof(value)) { return n<0 ? n : -EINVAL; }
        if (value<10 || value>5000) { return -EINVAL; }
        interval_ms=value;
        return 0;
    }
    if (strcmp(name,"threshold")!=0) { return -ENOENT; }
    if (len!=sizeof(threshold)) { return -EINVAL; }
    int32_t incoming;
    int n=read_cb(arg,&incoming,sizeof(incoming));
    if (n!=sizeof(incoming)) { return n<0 ? n : -EINVAL; }
    if (incoming<0 || incoming>100000) { return -EINVAL; }
    threshold=incoming;
    return 0;
}
SETTINGS_STATIC_HANDLER_DEFINE(td_settings,"td",NULL,load,NULL,NULL);
int main(void)
{
    int rc=settings_subsys_init();
    if (rc) { return rc; }
    rc=settings_load();
    if (rc) { return rc; }
    printk("loaded_threshold=%d\n",(int)threshold);
    int32_t updated=31000;
    if (threshold!=updated) {
        rc=settings_save_one("td/threshold",&updated,sizeof(updated));
        if (rc) { return rc; }
        threshold=updated;
        printk("saved_threshold=%d\n",(int)threshold);
    }
    int32_t desired_interval=250;
    printk("loaded_interval_ms=%d\n",(int)interval_ms);
    if (interval_ms!=desired_interval) {
        rc=settings_save_one("td/interval_ms",&desired_interval,sizeof(desired_interval));
        if (rc) { return rc; }
        interval_ms=desired_interval;
    }
    return 0;
}
