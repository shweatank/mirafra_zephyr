/* SPDX-License-Identifier: Apache-2.0 */
#include "td_ble.h"
#include "td_logic.h"
#include "td_store.h"
#include <errno.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/atomic.h>
K_MSGQ_DEFINE(sensor_q, sizeof(struct reading), 8, 4);
K_MSGQ_DEFINE(telemetry_q, sizeof(struct reading), 8, 4);
K_MSGQ_DEFINE(event_q, sizeof(struct reading), 4, 4);
static atomic_t lost_samples, lost_telemetry, lost_events;
static struct app_cfg config;
static K_SEM_DEFINE(started, 0, 3);
#if defined(CONFIG_TD_REAL_SENSOR)
#include <zephyr/drivers/sensor.h>
static const struct device *temp = DEVICE_DT_GET(DT_ALIAS(temp_sensor));
static int read_temp_mC(int32_t *out)
{
    struct sensor_value v;
    int rc = sensor_sample_fetch(temp);
    if (!rc)
        rc = sensor_channel_get(temp, SENSOR_CHAN_AMBIENT_TEMP, &v);
    if (!rc)
        *out = (int32_t)sensor_value_to_milli(&v);
    return rc;
}
#else
static int read_temp_mC(int32_t *out)
{
    static const int32_t data[] = {72000, 81000, 79000, 74000};
    static unsigned int i;
    *out = data[i++ % ARRAY_SIZE(data)];
    return 0;
} /* Labelled synthetic data. */
#endif
static void sampler(void *a, void *b, void *c)
{
    ARG_UNUSED(a);
    ARG_UNUSED(b);
    ARG_UNUSED(c);
    k_sem_take(&started, K_FOREVER);
    struct reading r = {0};
    for (;;) {
        int rc = read_temp_mC(&r.temp_mC);
        if (!rc) {
            r.seq++;
            if (k_msgq_put(&sensor_q, &r, K_NO_WAIT))
                atomic_inc(&lost_samples);
        } else
            printk("sensor error %d\n", rc);
        k_msleep((int32_t)config.period_ms);
    }
}
static void dispatch(void *a, void *b, void *c)
{
    ARG_UNUSED(a);
    ARG_UNUSED(b);
    ARG_UNUSED(c);
    k_sem_take(&started, K_FOREVER);
    struct reading r;
    bool active = false;
    for (;;) {
        k_msgq_get(&sensor_q, &r, K_FOREVER);
        if (k_msgq_put(&telemetry_q, &r, K_NO_WAIT))
            atomic_inc(&lost_telemetry);
        /* Configurable trigger with a 5 C hysteresis band. Widen arithmetic to
         * avoid overflow. */
        bool next = active ? (int64_t)r.temp_mC > (int64_t)config.threshold_mC - 5000
                           : r.temp_mC >= config.threshold_mC;
        if (next != active) {
            active = next;
            if (k_msgq_put(&event_q, &r, K_NO_WAIT))
                atomic_inc(&lost_events);
        }
    }
}
static void telemetry(void *a, void *b, void *c)
{
    ARG_UNUSED(a);
    ARG_UNUSED(b);
    ARG_UNUSED(c);
    k_sem_take(&started, K_FOREVER);
    struct reading r;
    for (;;) {
        k_msgq_get(&telemetry_q, &r, K_FOREVER);
        int rc = td_ble_publish(&r);
        printk("%s seq=%u temp_mC=%d tx=%d drops=%ld/%ld/%ld\n",
               IS_ENABLED(CONFIG_TD_REAL_SENSOR) ? "sensor" : "SYNTHETIC", r.seq, r.temp_mC, rc,
               (long)atomic_get(&lost_samples), (long)atomic_get(&lost_telemetry),
               (long)atomic_get(&lost_events));
        if (IS_ENABLED(CONFIG_TD_SLOW_TELEMETRY))
            k_sleep(K_SECONDS(4));
    }
}
K_THREAD_DEFINE(sample_tid, 1536, sampler, NULL, NULL, NULL, 5, 0, 0);
K_THREAD_DEFINE(dispatch_tid, 1536, dispatch, NULL, NULL, NULL, 4, 0, 0);
K_THREAD_DEFINE(telemetry_tid, 2048, telemetry, NULL, NULL, NULL, 7, 0, 0);
int main(void)
{
    config = td_defaults;
    int rc = td_store_init();
    if (rc) {
        printk("storage init failed %d\n", rc);
        return 0;
    }
    rc = td_store_load(&config);
    if (rc) {
        printk("storage load failed %d\n", rc);
        return 0;
    }
#if defined(CONFIG_TD_REAL_SENSOR)
    if (!device_is_ready(temp)) {
        printk("sensor not ready\n");
        return 0;
    }
#endif
    rc = td_ble_start();
    if (rc) {
        printk("BLE init failed %d\n", rc);
        return 0;
    }
    printk("settings: threshold=%d period=%u\n", config.threshold_mC, config.period_ms);
    for (int i = 0; i < 3; i++)
        k_sem_give(&started);
    /* Main is the single storage owner. Settings are fixed after startup in this
     * baseline. */
    struct reading event;
    for (;;) {
        k_msgq_get(&event_q, &event, K_FOREVER);
        printk("alarm transition seq=%u temp=%d\n", event.seq, event.temp_mC);
        rc = td_store_save(&config);
        if (rc)
            printk("store error %d\n", rc);
    }
}
