#include <errno.h> // Provide the ENODEV error number for unavailable hardware.
#include <zephyr/kernel.h> // Declare semaphore operations and blocking timeouts.
#include <zephyr/drivers/gpio.h> // Declare the GPIO callback and pin-configuration interfaces.
#include <zephyr/sys/atomic.h> // Declare atomic counter increment and exchange operations.
#include <zephyr/sys/printk.h> // Declare thread-context diagnostic printing.

static const struct gpio_dt_spec button = GPIO_DT_SPEC_GET(DT_ALIAS(sw0), gpios); // Resolve the board's USER-button alias.
static struct gpio_callback callback; // Keep the callback object alive for the entire application.
static atomic_t edges; // Store observed interrupt edges in an atomic counter initialized to zero.
K_SEM_DEFINE(button_ready, 0, 1); // Create a binary work-available notification, initially empty.

static void pressed(const struct device *port, struct gpio_callback *cb, uint32_t pins) // Match the GPIO callback signature.
{ // Begin the callback that normally runs in GPIO interrupt context.
    ARG_UNUSED(port); // The fixed button specification already identifies our controller.
    ARG_UNUSED(cb); // This example does not need to inspect the registered callback object.
    ARG_UNUSED(pins); // The callback registration already filters the selected pin.
    atomic_inc(&edges); // Record one edge without a non-atomic read-modify-write race.
    k_sem_give(&button_ready); // Wake the consumer without blocking inside the interrupt callback.
} // Return quickly so interrupt processing can finish.

int main(void) // Initialize hardware and consume notifications in thread context.
{ // Begin the button application's main thread.
    if (!gpio_is_ready_dt(&button)) { // Verify that the button's controller is ready.
        return -ENODEV; // Stop because GPIO operations would be invalid without a ready controller.
    } // End the readiness guard.
    int rc = gpio_pin_configure_dt(&button, GPIO_INPUT); // Configure the physical button pin as an input.
    if (rc < 0) { return rc; } // Propagate a configuration failure immediately.
    gpio_init_callback(&callback, pressed, BIT(button.pin)); // Associate our handler with this pin's interrupt bit.
    rc = gpio_add_callback(button.port, &callback); // Register the persistent callback with the GPIO driver.
    if (rc < 0) { return rc; } // Stop if callback registration fails.
    rc = gpio_pin_interrupt_configure_dt(&button, GPIO_INT_EDGE_TO_ACTIVE); // Trigger on the logical active transition.
    if (rc < 0) { return rc; } // Reject unsupported or failed interrupt configuration.
    for (;;) { // Keep the consumer available for subsequent button activity.
        rc = k_sem_take(&button_ready, K_FOREVER); // Block until work is signaled; this semaphore is never reset here.
        if (rc == 0) { // Process the notification only when acquisition succeeded.
            atomic_val_t batch = atomic_set(&edges, 0); // Atomically obtain all recorded edges and clear the counter.
            printk("drained_edges=%ld\n", (long)batch); // Print from the thread, not from the callback.
        } // Finish processing one notification batch.
    } // Return to the blocking wait after each batch.
    return 0; // Retain a normal return for a future finite version of the loop.
} // End the button application's main-thread function.
