/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/drivers/gpio.h>
#include <zephyr/drivers/gpio/gpio_emul.h>
#include <zephyr/kernel.h>
#include <zephyr/sys/atomic.h>
static const struct device *port = DEVICE_DT_GET(DT_NODELABEL(gpio0));
static struct gpio_callback callback;
static atomic_t pending, total;
static struct k_work work;
static void process(struct k_work *item)
{
    ARG_UNUSED(item);
    atomic_val_t count = atomic_set(&pending, 0);
    atomic_add(&total, count);
    printk("worker context=%d drained=%ld total=%ld\n", k_is_in_isr(), (long)count,
           (long)atomic_get(&total));
}
static void on_edge(const struct device *dev, struct gpio_callback *cb, gpio_port_pins_t pins)
{
    ARG_UNUSED(dev);
    ARG_UNUSED(cb);
    ARG_UNUSED(pins);
    atomic_inc(&pending);
    k_work_submit(&work);
}
int main(void)
{
    if (!device_is_ready(port))
        return 0;
    k_work_init(&work, process);
    int rc = gpio_pin_configure(port, 1, GPIO_INPUT);
    if (rc)
        return 0;
    gpio_init_callback(&callback, on_edge, BIT(1));
    rc = gpio_add_callback(port, &callback);
    if (rc)
        return 0;
    rc = gpio_pin_interrupt_configure(port, 1, GPIO_INT_EDGE_RISING);
    if (rc)
        return 0;
    for (int i = 0; i < 10; i++) {
        gpio_emul_input_set(port, 1, 0);
        gpio_emul_input_set(port, 1, 1);
    }
    k_msleep(10);
    k_work_flush(&work, &(struct k_work_sync){0});
    printk("edges retained=%ld pending=%ld\n", (long)atomic_get(&total),
           (long)atomic_get(&pending));
    return 0;
}
