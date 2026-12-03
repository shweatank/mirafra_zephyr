/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/sys/atomic.h>
#include <zephyr/sys/printk.h>
#include <errno.h>

#define BUTTON_NODE DT_ALIAS(sw0)
#if !DT_NODE_HAS_STATUS_OKAY(BUTTON_NODE)
#error "This lab requires an enabled sw0 GPIO button alias"
#endif
static const struct gpio_dt_spec button = GPIO_DT_SPEC_GET(BUTTON_NODE, gpios);
#if DT_NODE_HAS_STATUS_OKAY(DT_ALIAS(led0))
#define HAVE_LED 1
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);
#endif
static struct gpio_callback button_cb; /* Must outlive callback registration. */
static atomic_t raw_edges;
static int stable_state;
static uint32_t presses; /* Written only by the workqueue handler. */

static void debounce_handler(struct k_work *work)
{
    ARG_UNUSED(work);
    int state = gpio_pin_get_dt(&button);
    if (state < 0) {
        printk("GPIO read failed: %d\n", state);
        return;
    }
    if (state == stable_state) {
        return;
    }
    stable_state = state;
    if (state) {
        ++presses;
    }
#ifdef HAVE_LED
    int ret = gpio_pin_set_dt(&led, state);
    if (ret < 0) {
        printk("LED update failed: %d\n", ret);
    }
#endif
    printk("state=%d presses=%u raw_edges=%ld\n", state, presses,
           (long)atomic_get(&raw_edges));
}
K_WORK_DELAYABLE_DEFINE(debounce_work, debounce_handler);

static void button_irq(const struct device *port, struct gpio_callback *cb,
                       gpio_port_pins_t pins)
{
    ARG_UNUSED(port); ARG_UNUSED(cb); ARG_UNUSED(pins);
    atomic_inc(&raw_edges);
    /* Both edges restart the teaching debounce delay. No sleep or print here. */
    (void)k_work_reschedule(&debounce_work, K_MSEC(30));
}

int main(void)
{
    int ret;
    if (!gpio_is_ready_dt(&button)) {
        printk("Button controller not ready\n");
        return -ENODEV;
    }
    ret = gpio_pin_configure_dt(&button, GPIO_INPUT);
    if (ret < 0) { return ret; }
    stable_state = gpio_pin_get_dt(&button);
    if (stable_state < 0) { return stable_state; }
#ifdef HAVE_LED
    if (!gpio_is_ready_dt(&led)) { return -ENODEV; }
    ret = gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
    if (ret < 0) { return ret; }
    ret = gpio_pin_set_dt(&led, stable_state);
    if (ret < 0) { return ret; }
#endif
    gpio_init_callback(&button_cb, button_irq, BIT(button.pin));
    ret = gpio_add_callback(button.port, &button_cb);
    if (ret < 0) { return ret; }
    ret = gpio_pin_interrupt_configure_dt(&button, GPIO_INT_EDGE_BOTH);
    if (ret < 0) {
        (void)gpio_remove_callback(button.port, &button_cb);
        return ret;
    }
    /* Recheck after enabling to reduce the setup-time transition gap. */
    (void)k_work_reschedule(&debounce_work, K_MSEC(30));
    printk("Lab 2 ready. Press and release sw0.\n");
    return 0; /* The system workqueue remains alive. */
}
