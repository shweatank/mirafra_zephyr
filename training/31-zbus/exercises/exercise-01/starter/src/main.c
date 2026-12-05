#include <zephyr/kernel.h>
#include <zephyr/zbus/zbus.h>
#include <zephyr/sys/printk.h>
struct reading { int milli_c; };
static void observe(const struct zbus_channel *chan)
{
    const struct reading *r = zbus_chan_const_msg(chan);
    printk("listener: %d mC\n", r->milli_c); /* Short teaching callback. */
}
ZBUS_LISTENER_DEFINE(logger, observe);
ZBUS_CHAN_DEFINE(temperature, struct reading, NULL, NULL,
                 ZBUS_OBSERVERS(logger), ZBUS_MSG_INIT(.milli_c = 0));
int main(void)
{
    for (int i = 0; i < 5; ++i) {
        struct reading r = {.milli_c = 25000 + i * 100};
        int rc = zbus_chan_pub(&temperature, &r, K_MSEC(50));
        printk("publish rc=%d\n", rc);
        k_sleep(K_SECONDS(1));
    }
    return 0;
}
