#include <zephyr/kernel.h> /* Import zephyr/kernel.h declarations. */
#include <zephyr/device.h> /* Import zephyr/device.h declarations. */
#include <zephyr/drivers/uart.h> /* Import zephyr/drivers/uart.h declarations. */

static const struct device *const uart = /* Keep fixed configuration in persistent, read-only storage. */
    DEVICE_DT_GET(DT_ALIAS(app_uart)); /* Obtain the linked device object selected by this node. */

int main(void) /* Declare the local value, buffer or state used below. */
{ /* Begin the function or control-flow body. */
    if (!device_is_ready(uart)) return 0; /* Check that device initialization succeeded. */
    for (;;) { /* Repeat the bounded work or application service loop. */
        unsigned char ch; /* Declare the local value, buffer or state used below. */
        int ret = uart_poll_in(uart, &ch); /* Try receiving one byte and inspect the return code. */
        if (ret == 0) { /* Continue only when the previous operation succeeded. */
            uart_poll_out(uart, ch); /* Send one byte through the blocking polling interface. */
        } else if (ret == -1) { /* Check this condition before taking the following path. */
            k_msleep(1); /* Sleep in thread context and let other threads run. */
        } else { /* Handle the alternative or successful path. */
            /* Report via a separate diagnostic channel if available. */
            return 0; /* Return the result to the caller without hiding errors. */
        } /* Close the current scope or structure definition. */
    } /* Close the current scope or structure definition. */
} /* Close the current scope or structure definition. */
