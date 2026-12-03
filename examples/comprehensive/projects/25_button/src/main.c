#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/sys/printk.h>
static const struct gpio_dt_spec button = GPIO_DT_SPEC_GET(DT_ALIAS(sw0), gpios);
static struct gpio_callback cb;
static void sample(struct k_work *work)
{
    ARG_UNUSED(work);
    int level = gpio_pin_get_dt(&button);
    printk("debounced logical level=%d\n", level);
}
K_WORK_DELAYABLE_DEFINE(debounce, sample);
static void edge(const struct device *port, struct gpio_callback *callback, uint32_t pins)
{
    ARG_UNUSED(port); ARG_UNUSED(callback); ARG_UNUSED(pins);
    (void)k_work_reschedule(&debounce, K_MSEC(25)); /* ISR-safe scheduling. */
}
int main(void)
{
    if (!gpio_is_ready_dt(&button)) { return 1; }
    int rc = gpio_pin_configure_dt(&button, GPIO_INPUT);
    if (rc) { printk("input=%d\n", rc); return 1; }
    gpio_init_callback(&cb, edge, BIT(button.pin));
    rc = gpio_add_callback(button.port, &cb);
    if (rc) { printk("callback=%d\n", rc); return 1; }
    rc = gpio_pin_interrupt_configure_dt(&button, GPIO_INT_EDGE_BOTH);
    if (rc) { printk("irq=%d\n", rc); return 1; }
    return 0;
}
