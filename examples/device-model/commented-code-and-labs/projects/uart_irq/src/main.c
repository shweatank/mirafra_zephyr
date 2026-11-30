#include <zephyr/kernel.h> /* Import zephyr/kernel.h declarations. */
#include <zephyr/drivers/uart.h> /* Import zephyr/drivers/uart.h declarations. */
#include <zephyr/sys/atomic.h> /* Import zephyr/sys/atomic.h declarations. */

K_MSGQ_DEFINE(rxq, sizeof(uint8_t), 128, 1); /* Allocate a persistent bounded queue with copied items. */
static atomic_t dropped; /* Complete the current declaration or update the shown state. */
static const struct device *const uart = /* Keep fixed configuration in persistent, read-only storage. */
    DEVICE_DT_GET(DT_ALIAS(app_uart)); /* Obtain the linked device object selected by this node. */

static void rx_irq(const struct device *dev, void *user) /* Declare a private helper or callback function. */
{ /* Begin the function or control-flow body. */
    ARG_UNUSED(user); /* Explicitly mark callback arguments that are unused. */
    if (!uart_irq_update(dev) || !uart_irq_rx_ready(dev)) return; /* Refresh UART IRQ status before testing event conditions. */
    uint8_t bytes[16]; /* Declare the local value, buffer or state used below. */
    int n; /* Declare the local value, buffer or state used below. */
    do { /* Repeat the bounded work or application service loop. */
        n = uart_fifo_read(dev, bytes, sizeof(bytes)); /* Drain up to the requested number of FIFO bytes. */
        for (int i = 0; i < n; ++i) { /* Repeat the bounded work or application service loop. */
            if (k_msgq_put(&rxq, &bytes[i], K_NO_WAIT) != 0) { /* Copy one item into the queue without waiting in the ISR. */
                atomic_inc(&dropped); /* Count an overflow using an atomic update. */
            } /* Close the current scope or structure definition. */
        } /* Close the current scope or structure definition. */
    } while (n == sizeof(bytes)); /* Repeat the bounded work or application service loop. */
} /* Close the current scope or structure definition. */

int main(void) /* Declare the local value, buffer or state used below. */
{ /* Begin the function or control-flow body. */
    if (!device_is_ready(uart)) return 0; /* Check that device initialization succeeded. */
    int rc = uart_irq_callback_user_data_set(uart, rx_irq, NULL); /* Install the IRQ callback and verify driver support. */
    if (rc < 0) return 0; /* Handle the negative error before using the result. */
    uart_irq_rx_enable(uart); /* Enable RX interrupts after callback registration. */
    for (;;) { /* Repeat the bounded work or application service loop. */
        uint8_t ch; /* Declare the local value, buffer or state used below. */
        k_msgq_get(&rxq, &ch, K_FOREVER); /* Wait for and copy one queued item into local storage. */
        /* Teaching consumer: echo in thread context. */
        uart_poll_out(uart, ch); /* Send one byte through the blocking polling interface. */
    } /* Close the current scope or structure definition. */
} /* Close the current scope or structure definition. */
