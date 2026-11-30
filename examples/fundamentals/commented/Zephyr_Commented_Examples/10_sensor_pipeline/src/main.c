#include <zephyr/kernel.h> // Declare the timer, threads, semaphores and message queue used by the pipeline.
#include <zephyr/drivers/gpio.h> // Declare optional board-LED access through Devicetree.
#include <zephyr/logging/log.h> // Declare structured logging and the module registration macro.
#include <zephyr/sys/atomic.h> // Declare the counter shared by producer and heartbeat reporting.

LOG_MODULE_REGISTER(pipeline, LOG_LEVEL_INF); // Register this application's information-level logging module.
struct reading { // Define the copied value exchanged between acquisition and processing.
    uint32_t sequence; // Identify the acquisition attempt.
    uint32_t created_ms; // Record the acquisition timestamp for age diagnostics.
    int32_t milli_c; // Represent temperature in signed integer millidegrees Celsius.
}; // Finish the fixed-size queue payload type.
K_MSGQ_DEFINE(readings, sizeof(struct reading), 8, 4); // Reserve eight copied readings with four-byte storage alignment.
K_SEM_DEFINE(sample_tick, 0, 1); // Signal that at least one sampling period has become due.
K_SEM_DEFINE(start_gate, 0, 2); // Keep both workers blocked until main finishes initialization.
static atomic_t dropped; // Count queue-overload losses for the heartbeat thread.

#if DT_NODE_HAS_STATUS(DT_ALIAS(led0), okay) // Compile LED access only when the target provides an enabled alias.
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios); // Resolve the optional LED controller and pin.
#endif // Finish the optional LED declaration so QEMU targets need no physical LED.

static void tick(struct k_timer *timer) // Define the short periodic interrupt-context callback.
{ // Begin the timer callback body.
    ARG_UNUSED(timer); // Ignore the timer pointer because this application has one sampling timer.
    k_sem_give(&sample_tick); // Signal sampling work without doing a blocking sensor transfer here.
} // Return quickly to complete the system timer interrupt path.
K_TIMER_DEFINE(sample_timer, tick, NULL); // Create the periodic sampling timer before main starts it.

static void acquire(void *a, void *b, void *c) // Define the acquisition thread.
{ // Begin the producer's lifetime.
    ARG_UNUSED(a); // Ignore the first optional argument.
    ARG_UNUSED(b); // Ignore the second optional argument.
    ARG_UNUSED(c); // Ignore the third optional argument.
    k_sem_take(&start_gate, K_FOREVER); // Wait until main releases one initialization token for this worker.
    uint32_t sequence = 0; // Keep the next acquisition identifier private to this producer.
    for (;;) { // Acquire and enqueue samples until reset.
        k_sem_take(&sample_tick, K_FOREVER); // Sleep until a sampling notification is available.
        struct reading item = { // Initialize every field before attempting to publish the reading.
            .sequence = sequence, // Preserve the current acquisition identifier in the copied value.
            .created_ms = k_uptime_get_32(), // Timestamp when this simulated reading is created.
            .milli_c = 25000 + (int32_t)(sequence % 10) * 125 // Simulate a bounded temperature pattern for hardware-free testing.
        }; // Finish the complete local reading value.
        ++sequence; // Assign the next acquisition a different identifier, including after a dropped sample.
        int rc = k_msgq_put(&readings, &item, K_MSEC(5)); // Allow a finite wait for a queue slot before dropping this value.
        if (rc != 0) { // Detect queue overload or another failed insertion.
            atomic_inc(&dropped); // Record the lost queue value so another thread can report it safely.
        } // Finish handling one queue insertion result.
    } // Wait for the next available sampling notification.
} // Finish the acquisition thread's entry function.

static void process(void *a, void *b, void *c) // Define the consumer that processes copied readings.
{ // Begin the processing worker's lifetime.
    ARG_UNUSED(a); // Ignore the first optional argument.
    ARG_UNUSED(b); // Ignore the second optional argument.
    ARG_UNUSED(c); // Ignore the third optional argument.
    k_sem_take(&start_gate, K_FOREVER); // Wait for main to release this worker after initialization.
    for (;;) { // Continue receiving until reset or a future explicit shutdown.
        struct reading item; // Allocate local storage for one received queue value.
        int rc = k_msgq_get(&readings, &item, K_MSEC(250)); // Wait finitely so missing acquisition can be diagnosed.
        if (rc == 0) { // Access the payload only after successful receipt.
            uint32_t age = k_uptime_get_32() - item.created_ms; // Estimate elapsed queue age using unsigned subtraction.
            LOG_INF("sequence=%u temp_mC=%d age_ms=%u", item.sequence, item.milli_c, age); // Report the received value and its observed age.
        } else { // Handle a timeout or other failed receive without using uninitialized item fields.
            LOG_WRN("acquisition wait failed: %d", rc); // Record why no reading was processed in this iteration.
        } // Finish the receive result branch.
    } // Return to the blocking queue receive.
} // Finish the processing thread's entry function.

K_THREAD_DEFINE(acquire_id, 2048, acquire, NULL, NULL, NULL, 4, 0, 0); // Create the acquisition worker at priority 4.
K_THREAD_DEFINE(process_id, 2048, process, NULL, NULL, NULL, 5, 0, 0); // Create the lower-priority processing worker.

int main(void) // Initialize optional hardware before allowing either worker to proceed.
{ // Begin startup and the heartbeat loop.
    bool have_led = false; // Default to a software-only heartbeat on targets without a usable LED.
    #if DT_NODE_HAS_STATUS(DT_ALIAS(led0), okay) // Include hardware checks only for a target with this alias.
    have_led = gpio_is_ready_dt(&led); // Verify that the LED controller initialized successfully.
    if (have_led) { // Configure the pin only after readiness is established.
        int rc = gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE); // Start the LED at its logical inactive level.
        have_led = (rc == 0); // Disable future LED operations if configuration failed.
    } // Finish the optional pin-configuration guard.
    #endif // Complete board-specific LED initialization.
    LOG_INF("Starting simulated pipeline"); // Identify the selected source before publishing worker start tokens.
    k_sem_give(&start_gate); // Allow one worker to leave its initialization wait.
    k_sem_give(&start_gate); // Allow the second worker to leave its initialization wait.
    k_timer_start(&sample_timer, K_MSEC(100), K_MSEC(100)); // Release periodic sample notifications after initialization.
    for (;;) { // Run the independent low-priority heartbeat.
        #if DT_NODE_HAS_STATUS(DT_ALIAS(led0), okay) // Compile GPIO operations only for a target that defines led0.
        if (have_led) { // Skip operations on a controller or pin that failed startup.
            int rc = gpio_pin_toggle_dt(&led); // Change the optional board heartbeat output.
            if (rc < 0) { // Detect a runtime GPIO operation failure.
                have_led = false; // Stop future LED operations while preserving the software pipeline.
                LOG_WRN("LED disabled after GPIO error: %d", rc); // Explain the loss of the hardware heartbeat.
            } // Finish runtime LED failure handling.
        } // Finish the optional LED operation.
        #else // Handle targets such as QEMU that have no led0 alias.
        ARG_UNUSED(have_led); // Prevent an unused-variable diagnostic when hardware LED code is absent.
        #endif // Finish the target-dependent heartbeat path.
        LOG_INF("heartbeat queue_drops=%ld", (long)atomic_get(&dropped)); // Read the queue-loss counter atomically for diagnostics.
        k_msleep(1000); // Release the CPU between heartbeat observations.
    } // Continue heartbeat reporting while the workers operate independently.
    return 0; // Retain a normal return for a future finite application.
} // Finish the integrated application's main-thread function.
