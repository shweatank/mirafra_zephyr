/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/settings/settings.h>
#include <zephyr/sys/atomic.h>
#include <zephyr/zbus/zbus.h>
#include <string.h>
#include <errno.h>
static int32_t threshold=30000;
static int load(const char *name,size_t len,settings_read_cb read_cb,void *arg)
{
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
struct reading { uint32_t seq; int32_t milli_c; bool valid; };
K_MSGQ_DEFINE(readings,sizeof(struct reading),4,4);
static atomic_t invalid;
static atomic_t dropped;
static void observe(const struct zbus_channel *chan)
{
    const struct reading *s=zbus_chan_const_msg(chan);
    printk("seq=%u valid=%d alarm=%d\n",s->seq,s->valid,s->valid && s->milli_c>=threshold);
}
ZBUS_LISTENER_DEFINE(observer,observe);
ZBUS_CHAN_DEFINE(latest,struct reading,NULL,NULL,ZBUS_OBSERVERS(observer),ZBUS_MSG_INIT(0));
static void process(void *a,void *b,void *c)
{
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c);
    for (;;) {
        struct reading s;
        if (k_msgq_get(&readings,&s,K_FOREVER)) { continue; }
        if (!s.valid) { atomic_inc(&invalid); }
        int rc=zbus_chan_pub(&latest,&s,K_MSEC(20));
        if (rc) { printk("publish error=%d\n",rc); }
    }
}
K_THREAD_DEFINE(worker,1536,process,NULL,NULL,NULL,5,0,0);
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
    for (uint32_t i=0;i<8;++i) {
        struct reading s={.seq=i,.milli_c=29000+(int32_t)i*500,.valid=i!=3};
        rc=k_msgq_put(&readings,&s,K_NO_WAIT);
        if (rc) { atomic_inc(&dropped); }
        k_msleep(30);
    }
    k_msleep(100);
    printk("invalid=%ld dropped=%ld\n",(long)atomic_get(&invalid),(long)atomic_get(&dropped));
    return 0;
}
