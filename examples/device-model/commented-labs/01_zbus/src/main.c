#include <zephyr/kernel.h> /* Threads and timeouts. */
#include <zephyr/zbus/zbus.h> /* Channel and observer APIs. */
#include <zephyr/sys/printk.h> /* Console diagnostics. */
#include <stdint.h> /* Explicit message field sizes. */
struct sample { /* Internal application message contract. */
    uint32_t seq; /* Publication sequence for loss diagnosis. */
    int32_t temp_mc; /* Temperature in millidegrees Celsius. */
};
static void on_sample(const struct zbus_channel *chan) /* Inline observer. */
{
    const struct sample *m = zbus_chan_const_msg(chan); /* Lock is held. */
    printk("listener seq=%u temp=%d\n", m->seq, m->temp_mc); /* Lab only. */
}
ZBUS_LISTENER_DEFINE(sample_listener, on_sample); /* Register callback. */
ZBUS_SUBSCRIBER_DEFINE(sample_sub, 8); /* Eight channel notifications. */
ZBUS_CHAN_DEFINE(sample_chan, struct sample, NULL, NULL,
    ZBUS_OBSERVERS(sample_listener, sample_sub),
    ZBUS_MSG_INIT(.seq = 0, .temp_mc = 0)); /* Typed initial state. */
static void consumer(void *a, void *b, void *c) /* Subscriber thread. */
{
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c); /* No parameters. */
    const struct zbus_channel *chan; /* Receives a channel reference. */
    while (true) { /* Consume notifications indefinitely. */
        int rc = zbus_sub_wait(&sample_sub, &chan, K_FOREVER); /* Block. */
        if (rc != 0) { printk("wait %d\n", rc); continue; } /* Diagnose. */
        struct sample m; /* Own a copy after reading. */
        rc = zbus_chan_read(chan, &m, K_MSEC(10)); /* Bounded lock wait. */
        if (rc == 0) { printk("subscriber seq=%u\n", m.seq); } /* Print. */
        else { printk("read %d\n", rc); } /* Preserve error evidence. */
    }
}
K_THREAD_DEFINE(consumer_id, 1536, consumer, NULL, NULL, NULL,
    5, 0, 0); /* Start the consumer with preemptive priority 5. */
int main(void) /* Main acts as the sensor producer. */
{
    struct sample m = { .temp_mc = 25000 }; /* Simulated 25 Celsius. */
    while (true) { /* One publication per second. */
        m.seq++; /* Identify this publication. */
        int rc = zbus_chan_pub(&sample_chan, &m, K_MSEC(20)); /* Publish. */
        if (rc != 0) { printk("publish %d\n", rc); } /* Track overload. */
        k_sleep(K_SECONDS(1)); /* Release the CPU between samples. */
    }
}
