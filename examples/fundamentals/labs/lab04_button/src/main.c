#include <errno.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/sys/atomic.h>
#include <zephyr/sys/printk.h>

static const struct gpio_dt_spec button =
    GPIO_DT_SPEC_GET(DT_ALIAS(sw0), gpios);
static struct gpio_callback button_cb;
static atomic_t edges;
K_SEM_DEFINE(button_event, 0, 1);

static void on_button(const struct device *port,
                      struct gpio_callback *cb, uint32_t pins)
{
    ARG_UNUSED(port); ARG_UNUSED(cb); ARG_UNUSED(pins);
    atomic_inc(&edges);
    k_sem_give(&button_event);
}

int main(void)
{
    if (!gpio_is_ready_dt(&button)) { return -ENODEV; }
    int rc = gpio_pin_configure_dt(&button, GPIO_INPUT);
    if (rc < 0) { return rc; }
    gpio_init_callback(&button_cb, on_button, BIT(button.pin));
    rc = gpio_add_callback(button.port, &button_cb);
    if (rc < 0) { return rc; }
    rc = gpio_pin_interrupt_configure_dt(&button,
                                         GPIO_INT_EDGE_TO_ACTIVE);
    if (rc < 0) { return rc; }
    printk("Press the USER button. Bounce may create multiple edges.\n");
    for (;;) {
        rc = k_sem_take(&button_event, K_FOREVER);
        if (rc == 0) {
            atomic_val_t n = atomic_set(&edges, 0);
            printk("Thread drained %ld edge(s)\n", (long)n);
        }
    }
    return 0;
}
