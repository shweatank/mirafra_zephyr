#include <errno.h> // Declare standard error numbers such as ENODEV.
#include <zephyr/kernel.h> // Declare the sleep API used between LED changes.
#include <zephyr/drivers/gpio.h> // Declare GPIO specifications and driver operations.
#include <zephyr/sys/printk.h> // Declare the console error-reporting function.

static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios); // Resolve the board's led0 controller, pin and polarity.

int main(void) // Start the GPIO application in thread context.
{ // Begin LED initialization and execution.
    if (!gpio_is_ready_dt(&led)) { // Check that the selected GPIO controller initialized successfully.
        printk("LED controller unavailable\n"); // Report why the LED cannot be used.
        return -ENODEV; // End this thread with a device-unavailable result.
    } // Finish the GPIO readiness failure path.
    int rc = gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE); // Configure an output at its logical inactive level.
    if (rc < 0) { // Detect a pin-configuration failure before entering the loop.
        printk("LED configuration failed: %d\n", rc); // Preserve the driver's error code in the console.
        return rc; // Stop rather than toggling an incorrectly configured pin.
    } // Finish initialization error handling.
    for (;;) { // Toggle the LED until an error or reset occurs.
        rc = gpio_pin_toggle_dt(&led); // Ask the GPIO driver to invert the selected output.
        if (rc < 0) { // Check the result of the runtime driver operation.
            printk("LED toggle failed: %d\n", rc); // Report the failed operation and its return code.
            return rc; // Stop this application thread after a GPIO failure.
        } // Finish runtime GPIO error handling.
        k_msleep(500); // Release the CPU for half a second between transitions.
    } // End one LED-toggle iteration.
    return 0; // Supply a normal return if the endless loop is later changed.
} // End the LED application function.
