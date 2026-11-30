#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/logging/log.h>
#include <zephyr/sys/atomic.h>

LOG_MODULE_REGISTER(healthmon, LOG_LEVEL_INF);
struct reading { uint32_t seq; uint32_t ms; int32_t milli_c; };
K_MSGQ_DEFINE(readings, sizeof(struct reading), 8, 4);
K_SEM_DEFINE(sample_tick, 0, 1);
K_SEM_DEFINE(start_gate, 0, 2);
static atomic_t drops;

#if DT_NODE_HAS_STATUS(DT_ALIAS(led0), okay)
static const struct gpio_dt_spec led =
    GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);
#endif

static void tick(struct k_timer *timer)
{
    ARG_UNUSED(timer);
    k_sem_give(&sample_tick); /* Timer callback runs in interrupt context. */
}
K_TIMER_DEFINE(sample_timer, tick, NULL);

static void produce(void *a, void *b, void *c)
{
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c);
    k_sem_take(&start_gate, K_FOREVER);
    uint32_t seq = 0;
    for (;;) {
        k_sem_take(&sample_tick, K_FOREVER);
        struct reading r = { .seq = seq, .ms = k_uptime_get_32(),
                             .milli_c = 25000 + (int32_t)(seq % 10) * 125 };
        ++seq; /* Simulation. Replace acquisition only for real I2C. */
        if (k_msgq_put(&readings, &r, K_MSEC(5)) != 0) {
            atomic_inc(&drops);
        }
    }
}
static void process(void *a, void *b, void *c)
{
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c);
    k_sem_take(&start_gate, K_FOREVER);
    for (;;) {
        struct reading r;
        int rc = k_msgq_get(&readings, &r, K_MSEC(250));
        if (rc == 0) {
            LOG_INF("seq=%u temp_mC=%d age_ms=%u", r.seq, r.milli_c,
                    k_uptime_get_32() - r.ms);
        } else {
            LOG_WRN("Acquisition timeout: %d", rc);
        }
    }
}
K_THREAD_DEFINE(prod_id, 2048, produce, NULL, NULL, NULL, 4, 0, 0);
K_THREAD_DEFINE(proc_id, 2048, process, NULL, NULL, NULL, 5, 0, 0);

int main(void)
{
    bool have_led = false;
    #if DT_NODE_HAS_STATUS(DT_ALIAS(led0), okay)
    have_led = gpio_is_ready_dt(&led);
    if (have_led && gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE) < 0) {
        have_led = false;
    }
    #endif
    LOG_INF("Startup: simulated source, queue depth=8, 100 ms sample tick");
    k_sem_give(&start_gate);
    k_sem_give(&start_gate);
    k_timer_start(&sample_timer, K_MSEC(100), K_MSEC(100));
    for (;;) {
        #if DT_NODE_HAS_STATUS(DT_ALIAS(led0), okay)
        if (have_led && gpio_pin_toggle_dt(&led) < 0) {
            have_led = false;
            LOG_WRN("LED disabled after GPIO error");
        }
        #else
        ARG_UNUSED(have_led);
        #endif
        LOG_INF("heartbeat drops=%ld", (long)atomic_get(&drops));
        k_msleep(1000);
    }
    return 0;
}
