#include <zephyr/kernel.h>
#include <zephyr/zbus/zbus.h>
#include <zephyr/sys/printk.h>
struct sample { uint32_t seq; int32_t milli_c; bool valid; };
K_MSGQ_DEFINE(samples, sizeof(struct sample), 4, 4);
static void observer(const struct zbus_channel *chan)
{
    const struct sample *s = zbus_chan_const_msg(chan);
    printk("state seq=%u valid=%d alarm=%d\n", s->seq, s->valid,
           s->valid && s->milli_c >= 30000);
}
ZBUS_LISTENER_DEFINE(status_listener, observer);
static unsigned publications;
static void count_publication(const struct zbus_channel *chan) { ARG_UNUSED(chan); printk("publications=%u\n",++publications); }
ZBUS_LISTENER_DEFINE(count_listener,count_publication);
ZBUS_CHAN_DEFINE(latest, struct sample, NULL, NULL,
                 ZBUS_OBSERVERS(status_listener,count_listener), ZBUS_MSG_INIT(0));
static void process(void *a, void *b, void *c)
{
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c);
    for (int i = 0; i < 5; ++i) {
        struct sample s;
        int rc = k_msgq_get(&samples, &s, K_SECONDS(1));
        if (rc) { printk("queue timeout=%d\n", rc); return; }
        rc = zbus_chan_pub(&latest, &s, K_MSEC(20));
        if (rc) { printk("publish=%d\n", rc); }
    }
}
K_THREAD_DEFINE(policy, 1536, process, NULL, NULL, NULL, 5, 0, 0);
int main(void)
{
    for (uint32_t i = 0; i < 5; ++i) {
        struct sample s = { .seq=i, .milli_c=29000+(int32_t)i*500, .valid=i!=3 };
        int rc = k_msgq_put(&samples, &s, K_MSEC(100));
        if (rc) { printk("drop=%u\n", i); }
        k_sleep(K_MSEC(50));
    }
    return 0;
}
