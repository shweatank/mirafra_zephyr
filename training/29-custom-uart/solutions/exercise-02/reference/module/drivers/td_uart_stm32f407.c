/* SPDX-License-Identifier: Apache-2.0 */
#define DT_DRV_COMPAT techdhaba_stm32f407_uart

#include <techdhaba/td_uart.h>
#include <zephyr/drivers/clock_control.h>
#include <zephyr/drivers/clock_control/stm32_clock_control.h>
#include <zephyr/drivers/pinctrl.h>
#include <zephyr/drivers/reset.h>
#include <zephyr/irq.h>
#include <zephyr/sys/atomic.h>
#include <zephyr/sys/sys_io.h>
#include <zephyr/sys/util.h>
#include <errno.h>
#include "td_uart_hw.h"

struct td_uart_config {
    uintptr_t base;
    const struct device *clock;
    struct stm32_pclken clock_gate;
    struct reset_dt_spec reset;
    const struct pinctrl_dev_config *pins;
    void (*irq_configure)(const struct device *dev);
    uint8_t *rx_storage;
    uint16_t rx_capacity;
    uint32_t baud;
    uint32_t max_ppm;
};

struct td_uart_data {
    struct td_uart_io io;
    struct k_mutex tx_mutex;
    struct k_msgq rx_queue;
    struct td_uart_info info;
    atomic_t rx_bytes, rx_dropped, overruns, framing, noise, parity;
    atomic_t tx_bytes, tx_timeouts, tx_lock_timeouts;
};

static uint32_t mmio_read(void *context, uint32_t offset)
{
    const struct td_uart_config *cfg = context;
    return sys_read32(cfg->base + offset);
}

static void mmio_write(void *context, uint32_t offset, uint32_t value)
{
    const struct td_uart_config *cfg = context;
    sys_write32(value, cfg->base + offset);
}

static void td_uart_isr(const void *argument)
{
    const struct device *dev = argument;
    struct td_uart_data *data = dev->data;
    struct td_uart_rx_event event;

    /* One RDR slot per invocation bounds ISR work. A subsequent byte reasserts IRQ. */
    if (td_uart_hw_receive(&data->io, &event) != 1) {
        return;
    }
    if (event.status & TD_SR_ORE) {
        atomic_inc(&data->overruns);
    }
    if (event.status & TD_SR_FE) {
        atomic_inc(&data->framing);
    }
    if (event.status & TD_SR_NF) {
        atomic_inc(&data->noise);
    }
    if (event.status & TD_SR_PE) {
        atomic_inc(&data->parity);
    }
    if (event.has_byte && !event.corrupt) {
        atomic_inc(&data->rx_bytes);
        /* ISR never blocks. Explicit overflow policy: drop the newest good byte. */
        if (k_msgq_put(&data->rx_queue, &event.byte, K_NO_WAIT)) {
            atomic_inc(&data->rx_dropped);
        }
    }
}

static int custom_write(const struct device *dev, const uint8_t *buffer, size_t length,
                        uint32_t timeout_ms, size_t *sent)
{
    if (!sent) {
        return -EINVAL;
    }
    *sent = 0;
    if ((!buffer && length) || !timeout_ms || timeout_ms > 60000u) {
        return -EINVAL;
    }
    if (k_is_in_isr()) {
        return -EWOULDBLOCK;
    }
    if (!device_is_ready(dev)) {
        return -ENODEV;
    }
    if (!length) {
        return 0;
    }
    struct td_uart_data *data = dev->data;
    int64_t deadline = k_uptime_get() + timeout_ms;
    int rc = k_mutex_lock(&data->tx_mutex, K_MSEC(timeout_ms));
    if (rc) {
        atomic_inc(&data->tx_lock_timeouts);
        return -ETIMEDOUT;
    }

    while (*sent < length) {
        if (k_uptime_get() >= deadline) {
            rc = -ETIMEDOUT;
            goto done;
        }
        if (td_uart_hw_try_tx(&data->io, buffer[*sent]) == 0) {
            (*sent)++;
            atomic_inc(&data->tx_bytes);
        } else {
            /* Polled TX costs CPU; IRQs remain enabled. Use preemptible callers. */
            k_busy_wait(1);
        }
    }
    /* TXE only means DR empty. TC is required for the last stop bit to finish. */
    while (!td_uart_hw_tx_complete(&data->io)) {
        if (k_uptime_get() >= deadline) {
            rc = -ETIMEDOUT;
            goto done;
        }
        k_busy_wait(1);
    }
    rc = 0;
done:
    if (rc == -ETIMEDOUT) {
        atomic_inc(&data->tx_timeouts);
    }
    k_mutex_unlock(&data->tx_mutex);
    return rc;
}

static int custom_read(const struct device *dev, uint8_t *byte, k_timeout_t timeout)
{
    if (!byte) {
        return -EINVAL;
    }
    if (k_is_in_isr()) {
        return -EWOULDBLOCK;
    }
    if (!device_is_ready(dev)) {
        return -ENODEV;
    }
    struct td_uart_data *data = dev->data;
    uint8_t temporary;
    int rc = k_msgq_get(&data->rx_queue, &temporary, timeout);
    if (!rc) {
        *byte = temporary;
    }
    return rc;
}

static int custom_info(const struct device *dev, struct td_uart_info *out)
{
    if (!out) {
        return -EINVAL;
    }
    if (!device_is_ready(dev)) {
        return -ENODEV;
    }
    const struct td_uart_data *data = dev->data;
    *out = data->info; /* Immutable after initialization; no runtime baud changes. */
    return 0;
}

static int custom_stats(const struct device *dev, struct td_uart_stats *out)
{
    if (!out) {
        return -EINVAL;
    }
    if (!device_is_ready(dev)) {
        return -ENODEV;
    }
    struct td_uart_data *data = dev->data;
    *out = (struct td_uart_stats){
        .rx_bytes = (uint32_t)atomic_get(&data->rx_bytes),
        .rx_dropped = (uint32_t)atomic_get(&data->rx_dropped),
        .overruns = (uint32_t)atomic_get(&data->overruns),
        .framing_errors = (uint32_t)atomic_get(&data->framing),
        .noise_errors = (uint32_t)atomic_get(&data->noise),
        .parity_errors = (uint32_t)atomic_get(&data->parity),
        .tx_bytes = (uint32_t)atomic_get(&data->tx_bytes),
        .tx_timeouts = (uint32_t)atomic_get(&data->tx_timeouts),
        .tx_lock_timeouts = (uint32_t)atomic_get(&data->tx_lock_timeouts),
    };
    return 0;
}

static const struct td_uart_driver_api custom_api = {
    .write = custom_write,
    .read = custom_read,
    .info = custom_info,
    .stats = custom_stats,
};

static int td_uart_init(const struct device *dev)
{
    const struct td_uart_config *cfg = dev->config;
    struct td_uart_data *data = dev->data;
    uint32_t pclk;
    struct td_uart_baud setting;

    if (!device_is_ready(cfg->clock) || !device_is_ready(cfg->reset.dev)) {
        return -ENODEV;
    }
    int rc = clock_control_get_rate(cfg->clock, (clock_control_subsys_t)&cfg->clock_gate, &pclk);
    if (rc) {
        return rc;
    }
    rc = td_uart_baud_calculate(pclk, cfg->baud, cfg->max_ppm, &setting);
    if (rc) {
        return rc;
    }
    k_mutex_init(&data->tx_mutex);
    k_msgq_init(&data->rx_queue, cfg->rx_storage, sizeof(uint8_t), cfg->rx_capacity);
    data->io = (struct td_uart_io){
        .read = mmio_read,
        .write = mmio_write,
        .context = (void *)cfg,
    };
    rc = clock_control_on(cfg->clock, (clock_control_subsys_t)&cfg->clock_gate);
    if (rc) {
        return rc;
    }
    rc = reset_line_toggle_dt(&cfg->reset);
    if (!rc) {
        rc = pinctrl_apply_state(cfg->pins, PINCTRL_STATE_DEFAULT);
    }
    if (!rc) {
        rc = td_uart_hw_start(&data->io, setting.brr);
    }
    if (rc) {
        (void)clock_control_off(cfg->clock, (clock_control_subsys_t)&cfg->clock_gate);
        return rc;
    }
    data->info = (struct td_uart_info){
        .peripheral_clock_hz = pclk,
        .requested_baud = cfg->baud,
        .actual_baud = setting.actual_baud,
        .baud_error_ppm = setting.error_ppm,
        .brr = setting.brr,
        .rx_capacity = cfg->rx_capacity,
    };
    cfg->irq_configure(dev); /* RX storage and metadata are ready before NVIC enable. */
    return 0;
}

#define TD_UART_DEFINE(n)                                                                          \
    PINCTRL_DT_INST_DEFINE(n);                                                                     \
    BUILD_ASSERT(DT_INST_NUM_CLOCKS(n) == 1, "Use one STM32F407 APB clock gate");                  \
    BUILD_ASSERT(DT_INST_PROP(n, rx_buffer_size) >= 1 && DT_INST_PROP(n, rx_buffer_size) <= 4096,  \
                 "RX capacity 1..4096");                                                           \
    BUILD_ASSERT(DT_INST_PROP(n, current_speed) > 0, "Baud must be positive");                     \
    BUILD_ASSERT(DT_INST_PROP(n, max_baud_error_ppm) >= 0 &&                                       \
                     DT_INST_PROP(n, max_baud_error_ppm) <= 1000000,                               \
                 "Bad PPM limit");                                                                 \
    static void td_irq_config_##n(const struct device *dev)                                        \
    {                                                                                              \
        ARG_UNUSED(dev);                                                                           \
        IRQ_CONNECT(DT_INST_IRQN(n), DT_INST_IRQ(n, priority), td_uart_isr, DEVICE_DT_INST_GET(n), \
                    0);                                                                            \
        irq_enable(DT_INST_IRQN(n));                                                               \
    }                                                                                              \
    static uint8_t td_rx_storage_##n[DT_INST_PROP(n, rx_buffer_size)];                             \
    static struct td_uart_data td_data_##n;                                                        \
    static const struct td_uart_config td_config_##n = {                                           \
        .base = DT_INST_REG_ADDR(n),                                                               \
        .clock = DEVICE_DT_GET(DT_INST_CLOCKS_CTLR(n)),                                            \
        .clock_gate = STM32_CLOCK_INFO(0, DT_DRV_INST(n)),                                         \
        .reset = RESET_DT_SPEC_GET(DT_DRV_INST(n)),                                                \
        .pins = PINCTRL_DT_INST_DEV_CONFIG_GET(n),                                                 \
        .irq_configure = td_irq_config_##n,                                                        \
        .rx_storage = td_rx_storage_##n,                                                           \
        .rx_capacity = DT_INST_PROP(n, rx_buffer_size),                                            \
        .baud = DT_INST_PROP(n, current_speed),                                                    \
        .max_ppm = DT_INST_PROP(n, max_baud_error_ppm),                                            \
    };                                                                                             \
    DEVICE_DT_INST_DEFINE(n, td_uart_init, NULL, &td_data_##n, &td_config_##n, POST_KERNEL,        \
                          CONFIG_TD_UART_INIT_PRIORITY, &custom_api);

DT_INST_FOREACH_STATUS_OKAY(TD_UART_DEFINE)
