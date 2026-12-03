#include <zephyr/device.h> /* Import zephyr/device.h declarations. */
#include <zephyr/devicetree.h> /* Import zephyr/devicetree.h declarations. */
#include <zephyr/drivers/uart.h> /* Import zephyr/drivers/uart.h declarations. */
#include <errno.h> /* Import errno.h declarations. */

int send_marker(void) /* Declare the local value, buffer or state used below. */
{ /* Begin the function or control-flow body. */
    const struct device *u = /* Complete the current declaration or update the shown state. */
        DEVICE_DT_GET(DT_CHOSEN(zephyr_console)); /* Obtain the linked device object selected by this node. */
    if (!device_is_ready(u)) { /* Check that device initialization succeeded. */
        return -ENODEV; /* Report that a required device is unavailable. */
    } /* Close the current scope or structure definition. */
    uart_poll_out(u, '!'); /* Send one byte through the blocking polling interface. */
    return 0; /* Return the result to the caller without hiding errors. */
} /* Close the current scope or structure definition. */
