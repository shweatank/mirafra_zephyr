# Zephyr RTOS code examples with comments on every line

Prashant Soni, Senior Consultant, TechDhaba

This guide accompanies the Zephyr fundamentals presentation. It contains ten
independent applications, progressing from a sleeping main thread to a concurrent
sensor pipeline. Every nonblank C source line has a purpose-specific comment,
including declarations, preprocessor directives and braces. The I2C overlay is
also annotated line by line. Configuration comments sit immediately above their
settings to preserve parser compatibility.

The intended baseline is Zephyr v4.5.0, SDK 1.0.1, Ubuntu 24.04 x86-64 and Python
3.12. QEMU examples use qemu_cortex_m3. Hardware examples use
stm32f4_disco/stm32f407xx. Use the course setup instructions before these builds.

The sources and command syntax were reviewed, but these applications were not
cross-compiled, run in QEMU, or tested on a physical board in this session.
Expected output below is illustrative until you capture your own execution logs.

## How to use the package

Extract Zephyr_Commented_Examples.zip and open one example folder in a terminal.
Each folder contains CMakeLists.txt, prj.conf, src/main.c and its own README.
Do not merge the main.c files: each one defines a standalone application.
The I2C example includes app.overlay; the race example includes Kconfig and
broken.conf. Their contents also appear in this guide.

The hardware console uses an external 3.3 V USB-to-UART adapter, common ground,
PA2 TX to adapter RX and PA3 RX to adapter TX at 115200 8N1. The ST-LINK programming
USB connection does not by itself establish this serial wiring. Verify your board
revision and aliases in the resolved zephyr.dts.

## Example index

| Folder | Scenario | Target |
| --- | --- | --- |
| 01_hello | Hello World and a sleeping main thread | qemu_cortex_m3 |
| 02_blinky | GPIO LED control on STM32F407 | stm32f4_disco/stm32f407xx |
| 03_threads | Two threads with different priorities | qemu_cortex_m3 |
| 04_button_isr | Button interrupt signaling a thread | stm32f4_disco/stm32f407xx |
| 05_message_queue | Producer and consumer with a bounded message queue | qemu_cortex_m3 |
| 06_i2c_sensor | Read an external TMP117 temperature register | stm32f4_disco/stm32f407xx |
| 07_lost_event | A repeatable read-and-reset race and its atomic fix | qemu_cortex_m3 |
| 08_mutex | Two threads protect a shared counter with a mutex | qemu_cortex_m3 |
| 09_timer_work | A timer defers processing to a workqueue | qemu_cortex_m3 |
| 10_sensor_pipeline | Integrated periodic acquisition, message queue and heartbeat | qemu_cortex_m3 |

## 1. Hello World and a sleeping main thread

This is the smallest example in the set. Sleeping releases the CPU so other ready threads can run. The print operation and scheduler add time, so this relative-delay loop is not an exact one-second sampling clock.

### main.c

```c
#include <zephyr/kernel.h> // Declare Zephyr timing services and integer types.
#include <zephyr/sys/printk.h> // Declare printk for simple console messages.

int main(void) // Zephyr calls this entry point in the main thread.
{ // Begin the main-thread function body.
    uint32_t count = 0; // Keep a private loop counter that no other thread modifies.
    for (;;) { // Repeat the heartbeat until the application stops.
        printk("count=%u uptime_ms=%u\n", count, k_uptime_get_32()); // Print the counter and low 32 bits of uptime.
        ++count; // Advance the unsigned counter for the next iteration.
        k_msleep(1000); // Make this thread unready for at least the requested delay.
    } // End one heartbeat iteration; control returns to the loop condition.
    return 0; // This return is reached only if the endless loop is changed.
} // Finish the application's main-thread function.
```

### prj.conf

```conf
# Enable the simple console print function used by these examples.
CONFIG_PRINTK=y
# Reserve a starting 2048-byte main-thread stack; measure actual use.
CONFIG_MAIN_STACK_SIZE=2048
```

### Build and run

Start in this example folder.

```sh
source ~/zephyrproject/.venv/bin/activate # Use the Python environment prepared for the course.
export ZEPHYR_BASE="$HOME/zephyrproject/zephyr" # Identify the pinned Zephyr checkout, including for external apps.
west build -p always -d build/default -b qemu_cortex_m3 . # Configure and compile this application in a clean build directory.
west build -d build/default -t run # Start the configured QEMU target.
```

### Expected behavior

The console prints a counter and uptime roughly once per second. Uptime is in milliseconds. The 32-bit value wraps eventually.

### Exercise

Change 1000 to 200. Observe the increased print rate, then explain why the loop interval also includes execution time.

### Official references

- https://docs.zephyrproject.org/latest/develop/application/index.html
- https://docs.zephyrproject.org/latest/kernel/services/scheduling/index.html

## 2. GPIO LED control on STM32F407

The Devicetree alias keeps the application independent of the LED controller number and logical polarity. Check readiness, configuration and runtime errors separately. The board must provide the led0 alias.

### main.c

```c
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
```

### prj.conf

```conf
# Enable the simple console print function used by these examples.
CONFIG_PRINTK=y
# Reserve a starting 2048-byte main-thread stack; measure actual use.
CONFIG_MAIN_STACK_SIZE=2048
# Compile GPIO support for this hardware example.
CONFIG_GPIO=y
```

### Build and run

Start in this example folder.

```sh
source ~/zephyrproject/.venv/bin/activate # Use the Python environment prepared for the course.
export ZEPHYR_BASE="$HOME/zephyrproject/zephyr" # Identify the pinned Zephyr checkout, including for external apps.
west build -p always -d build/default -b stm32f4_disco/stm32f407xx . # Configure and compile this application in a clean build directory.
west flash -d build/default -r openocd # Program the STM32 through the selected OpenOCD runner.
```

### Expected behavior

The board LED changes state about every 500 ms. A complete on/off cycle takes about one second.

### Exercise

Inspect build/default/zephyr/zephyr.dts to find the led0 alias and its gpios property.

### Official references

- https://docs.zephyrproject.org/latest/hardware/peripherals/gpio.html
- https://docs.zephyrproject.org/latest/boards/st/stm32f4_disco/doc/index.html

## 3. Two threads with different priorities

Smaller priority numbers rank higher. A sleeping thread does not compete for the CPU. The stack sizes are teaching starting values and require measurement when functions or logging change.

### main.c

```c
#include <zephyr/kernel.h> // Declare thread-creation macros, argument helpers and sleep functions.
#include <zephyr/sys/printk.h> // Declare the console function used to observe each thread.

static void fast(void *a, void *b, void *c) // Define the three-argument entry function for thread A.
{ // Begin thread A's execution body.
    ARG_UNUSED(a); // Mark the first unused thread argument intentionally unused.
    ARG_UNUSED(b); // Mark the second unused thread argument intentionally unused.
    ARG_UNUSED(c); // Mark the third unused thread argument intentionally unused.
    for (;;) { // Keep thread A alive for repeated observations.
        printk("A priority=2 uptime=%u\n", k_uptime_get_32()); // Report that the higher-priority thread is running.
        k_msleep(250); // Block A so other ready threads can use the CPU.
    } // End one execution-and-sleep cycle for A.
} // Finish thread A's entry function.

static void slow(void *a, void *b, void *c) // Define the entry function for lower-priority thread B.
{ // Begin thread B's execution body.
    ARG_UNUSED(a); // Explicitly ignore B's first optional argument.
    ARG_UNUSED(b); // Explicitly ignore B's second optional argument.
    ARG_UNUSED(c); // Explicitly ignore B's third optional argument.
    for (;;) { // Keep thread B alive independently of thread A.
        printk("B priority=5 uptime=%u\n", k_uptime_get_32()); // Report B's execution without promising an exact timestamp.
        k_msleep(1000); // Make B unready for its requested one-second delay.
    } // End one execution-and-sleep cycle for B.
} // Finish thread B's entry function.

K_THREAD_DEFINE(a_id, 1536, fast, NULL, NULL, NULL, 2, 0, 0); // Create A with a 1536-byte stack, priority 2 and no start delay.
K_THREAD_DEFINE(b_id, 1536, slow, NULL, NULL, NULL, 5, 0, 0); // Create B with priority 5, which ranks below priority 2.

int main(void) // Provide the application's main thread in addition to A and B.
{ // Begin the main function.
    return 0; // End only the main thread; A and B continue to run.
} // Finish the main-thread function.
```

### prj.conf

```conf
# Enable the simple console print function used by these examples.
CONFIG_PRINTK=y
# Reserve a starting 2048-byte main-thread stack; measure actual use.
CONFIG_MAIN_STACK_SIZE=2048
```

### Build and run

Start in this example folder.

```sh
source ~/zephyrproject/.venv/bin/activate # Use the Python environment prepared for the course.
export ZEPHYR_BASE="$HOME/zephyrproject/zephyr" # Identify the pinned Zephyr checkout, including for external apps.
west build -p always -d build/default -b qemu_cortex_m3 . # Configure and compile this application in a clean build directory.
west build -d build/default -t run # Start the configured QEMU target.
```

### Expected behavior

A prints about every 250 ms and B about every second. The serial/logging path perturbs timing.

### Exercise

Temporarily replace A's sleep with a finite busy workload. Explain when B can be ready yet receive little CPU service.

### Official references

- https://docs.zephyrproject.org/latest/kernel/services/threads/index.html
- https://docs.zephyrproject.org/latest/kernel/services/scheduling/index.html

## 4. Button interrupt signaling a thread

The binary semaphore signals that work may exist. The atomic counter preserves the edge count until the thread drains it. Mechanical bounce can produce several edges per press. A later wakeup can occasionally drain zero edges if an earlier drain already included that edge; this does not lose the counted event.

### main.c

```c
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
```

### prj.conf

```conf
# Enable the simple console print function used by these examples.
CONFIG_PRINTK=y
# Reserve a starting 2048-byte main-thread stack; measure actual use.
CONFIG_MAIN_STACK_SIZE=2048
# Enable the GPIO controller and interrupt API.
CONFIG_GPIO=y
```

### Build and run

Start in this example folder.

```sh
source ~/zephyrproject/.venv/bin/activate # Use the Python environment prepared for the course.
export ZEPHYR_BASE="$HOME/zephyrproject/zephyr" # Identify the pinned Zephyr checkout, including for external apps.
west build -p always -d build/default -b stm32f4_disco/stm32f407xx . # Configure and compile this application in a clean build directory.
west flash -d build/default -r openocd # Program the STM32 through the selected OpenOCD runner.
```

### Expected behavior

Press USER. The consumer prints batches of observed edges. One physical press may produce multiple edges.

### Exercise

Add debounce using delayed work. Decide whether you want a stable press event or a count of every electrical edge.

### Official references

- https://docs.zephyrproject.org/latest/hardware/peripherals/gpio.html
- https://docs.zephyrproject.org/latest/kernel/services/interrupts.html
- https://docs.zephyrproject.org/latest/kernel/services/other/atomic.html
- https://docs.zephyrproject.org/latest/kernel/services/synchronization/semaphores.html

## 5. Producer and consumer with a bounded message queue

A message queue copies the structure bytes. The producer can reuse its local item after a successful put. Pointer members would still require a separate lifetime rule. Extra queue depth can absorb a burst but does not fix a permanently slower consumer.

### main.c

```c
#include <zephyr/kernel.h> // Declare message queues, threads and timeout helpers.
#include <zephyr/sys/printk.h> // Declare console output for queue observations.

struct sample { // Define the fixed-size value copied through the queue.
    uint32_t sequence; // Identify each attempted acquisition, including later dropped ones.
    uint32_t created_ms; // Record uptime so the consumer can estimate queue age.
}; // Finish the sample type shared by producer and consumer.
K_MSGQ_DEFINE(queue, sizeof(struct sample), 4, 4); // Allocate four sample slots with four-byte storage alignment.

static void produce(void *a, void *b, void *c) // Define the producer thread's entry function.
{ // Begin the producer logic.
    ARG_UNUSED(a); // Ignore the first optional argument.
    ARG_UNUSED(b); // Ignore the second optional argument.
    ARG_UNUSED(c); // Ignore the third optional argument.
    uint32_t sequence = 0; // Track attempts privately within this producer.
    uint32_t dropped = 0; // Count failed puts without sharing this local counter.
    for (;;) { // Generate samples until reset or shutdown.
        struct sample item = { sequence++, k_uptime_get_32() }; // Initialize a complete value before sending it.
        int rc = k_msgq_put(&queue, &item, K_NO_WAIT); // Copy the value if space exists, without waiting for space.
        if (rc != 0) { // Apply the explicit drop-newest policy when the queue is full.
            printk("dropped=%u\n", ++dropped); // Report overload instead of silently losing the sample.
        } // Finish queue-full handling.
        k_msleep(100); // Release the CPU between sample attempts.
    } // Start the next acquisition attempt.
} // Finish the producer entry function.

static void consume(void *a, void *b, void *c) // Define the consumer thread's entry function.
{ // Begin the consumer logic.
    ARG_UNUSED(a); // Ignore the first optional argument.
    ARG_UNUSED(b); // Ignore the second optional argument.
    ARG_UNUSED(c); // Ignore the third optional argument.
    for (;;) { // Continue receiving independent copied samples.
        struct sample item; // Reserve local storage into which the queue copies a received sample.
        int rc = k_msgq_get(&queue, &item, K_MSEC(500)); // Wait up to the requested timeout for a value.
        if (rc == 0) { // Read item only when the receive operation succeeded.
            uint32_t age = k_uptime_get_32() - item.created_ms; // Compute unsigned elapsed time across a single uptime wrap.
            printk("sequence=%u age_ms=%u\n", item.sequence, age); // Show backlog growth through sample age.
            k_msleep(150); // Intentionally make service slower than the producer rate.
        } else { // Handle the case in which no value arrives before the wait ends.
            printk("receive failed: %d\n", rc); // Preserve the receive error for diagnosis.
        } // Finish the receive result branch.
    } // Return to the next queue receive.
} // Finish the consumer entry function.

K_THREAD_DEFINE(producer_id, 1536, produce, NULL, NULL, NULL, 4, 0, 0); // Create the periodic producer at priority 4.
K_THREAD_DEFINE(consumer_id, 1536, consume, NULL, NULL, NULL, 5, 0, 0); // Create the lower-priority consumer at priority 5.
int main(void) { return 0; } // End main while both statically defined worker threads continue.
```

### prj.conf

```conf
# Enable the simple console print function used by these examples.
CONFIG_PRINTK=y
# Reserve a starting 2048-byte main-thread stack; measure actual use.
CONFIG_MAIN_STACK_SIZE=2048
```

### Build and run

Start in this example folder.

```sh
source ~/zephyrproject/.venv/bin/activate # Use the Python environment prepared for the course.
export ZEPHYR_BASE="$HOME/zephyrproject/zephyr" # Identify the pinned Zephyr checkout, including for external apps.
west build -p always -d build/default -b qemu_cortex_m3 . # Configure and compile this application in a clean build directory.
west build -d build/default -t run # Start the configured QEMU target.
```

### Expected behavior

Queue age increases and puts eventually fail because the consumer sleeps 150 ms while production happens about every 100 ms.

### Exercise

Change the consumer sleep to 50 ms. Compare sample age and drop behavior without changing queue depth.

### Official references

- https://docs.zephyrproject.org/latest/kernel/services/data_passing/message_queues.html
- https://docs.zephyrproject.org/latest/kernel/services/scheduling/index.html

## 6. Read an external TMP117 temperature register

Hardware: TMP117 breakout at address 0x48, compatible 3.3 V supply and common ground. Connect I2C1 SCL on PB6 and SDA on PB9 with suitable pull-ups to 3.3 V. Controller readiness does not establish sensor presence. The one-second sleep does not bound the transfer itself; check the selected controller driver timeout.

### main.c

```c
#include <errno.h> // Declare ENODEV for a controller-readiness failure.
#include <zephyr/kernel.h> // Declare the thread delay used between readings.
#include <zephyr/drivers/i2c.h> // Declare Devicetree I2C specifications and register-read helpers.
#include <zephyr/sys/byteorder.h> // Declare conversion from two big-endian register bytes.
#include <zephyr/sys/printk.h> // Declare diagnostic output without floating-point formatting.

static const struct i2c_dt_spec sensor = I2C_DT_SPEC_GET(DT_NODELABEL(tmp117)); // Resolve controller and seven-bit target address from the overlay.

int main(void) // Execute sensor transfers in a thread that may block.
{ // Begin sensor readiness checks and acquisition.
    if (!i2c_is_ready_dt(&sensor)) { // Check controller initialization, not the physical presence of the sensor.
        printk("I2C controller unavailable\n"); // Report the failed controller readiness check.
        return -ENODEV; // End the thread before attempting a transfer on an unavailable bus.
    } // Finish the controller-readiness guard.
    for (;;) { // Retry acquisition periodically until reset.
        uint8_t bytes[2]; // Allocate the two-byte temperature register response.
        int rc = i2c_burst_read_dt(&sensor, 0x00, bytes, sizeof(bytes)); // Read register 0x00 using this device's register protocol.
        if (rc == 0) { // Interpret the bytes only after a successful transfer.
            int16_t raw = (int16_t)sys_get_be16(bytes); // Decode the big-endian two's-complement temperature value.
            int32_t milli_c = (int32_t)raw * 1000 / 128; // Convert 1/128-degree units to truncated integer millidegrees.
            printk("temperature_mC=%d\n", milli_c); // Print the signed temperature without requiring float printf support.
        } else { // Handle an unacknowledged, timed-out or otherwise failed transaction.
            printk("I2C read failed: %d\n", rc); // Preserve the driver error and avoid publishing invalid data.
        } // Finish handling one register-read result.
        k_msleep(1000); // Release the CPU before the next acquisition attempt.
    } // Repeat the sensor-read cycle.
    return 0; // Supply a normal return if the endless loop is later changed.
} // Finish the sensor application's main thread.
```

### prj.conf

```conf
# Enable the simple console print function used by these examples.
CONFIG_PRINTK=y
# Reserve a starting 2048-byte main-thread stack; measure actual use.
CONFIG_MAIN_STACK_SIZE=2048
# Compile I2C controller support for the raw register-access example.
CONFIG_I2C=y
```

### app.overlay

```dts
#include <zephyr/dt-bindings/i2c/i2c.h> // Import the named I2C bitrate constants used below.
&i2c1 { // Modify the STM32 I2C1 controller already described by the SoC.
    status = "okay"; // Enable this controller in the resolved hardware description.
    pinctrl-0 = <&i2c1_scl_pb6 &i2c1_sda_pb9>; // Route SCL to PB6 and SDA to PB9.
    pinctrl-names = "default"; // Name the initial pin-control state selected by the driver.
    clock-frequency = <I2C_BITRATE_STANDARD>; // Request the standard 100 kHz bus rate.
    tmp117: temperature@48 { // Label the target node for use by DT_NODELABEL(tmp117).
        compatible = "ti,tmp117"; // Associate the node with the TMP117 hardware binding.
        reg = <0x48>; // Set the seven-bit address expected from the breakout's address wiring.
        status = "okay"; // Include this target node in the enabled hardware description.
    }; // Finish the external target node.
}; // Finish changes to the I2C1 controller.
```

### Build and run

Start in this example folder.

```sh
source ~/zephyrproject/.venv/bin/activate # Use the Python environment prepared for the course.
export ZEPHYR_BASE="$HOME/zephyrproject/zephyr" # Identify the pinned Zephyr checkout, including for external apps.
west build -p always -d build/default -b stm32f4_disco/stm32f407xx . # Configure and compile this application in a clean build directory.
west flash -d build/default -r openocd # Program the STM32 through the selected OpenOCD runner.
```

### Expected behavior

A successful transfer prints signed millidegrees Celsius. Disconnection or the wrong address should produce a negative transfer result rather than a fabricated temperature.

### Exercise

Disconnect the sensor after a successful read and explain why a previously ready controller can still report a transfer failure.

### Official references

- https://docs.zephyrproject.org/latest/hardware/peripherals/i2c.html
- https://docs.zephyrproject.org/latest/build/dts/howtos.html
- https://www.ti.com/lit/ds/symlink/tmp117.pdf

## 7. A repeatable read-and-reset race and its atomic fix

The producer is a thread so the problematic ordering can be forced without interrupt injection. It models the same read-between-reset event loss that an ISR can cause. Semaphore handshakes make the demonstration repeatable. An aligned individual access being atomic does not make two accesses one transaction.

### main.c

```c
#include <zephyr/kernel.h> // Declare threads and semaphores for the controlled interleaving.
#include <zephyr/sys/atomic.h> // Declare atomic increment, read and exchange operations.
#include <zephyr/sys/printk.h> // Declare the output function used to show the accounting invariant.

static volatile uint32_t broken_count = 1; // Start with one event; volatile does not make read-plus-reset indivisible.
static atomic_t fixed_count = ATOMIC_INIT(1); // Start the safe counter with the same initial event.
K_SEM_DEFINE(allow_update, 0, 1); // Hold the producer until the consumer completes its snapshot step.
K_SEM_DEFINE(update_done, 0, 1); // Let the consumer wait until the producer has performed its increment.

static void producer(void *a, void *b, void *c) // Model an asynchronous event source using a thread, not a real ISR.
{ // Begin the single-update producer.
    ARG_UNUSED(a); // Ignore the first optional thread argument.
    ARG_UNUSED(b); // Ignore the second optional thread argument.
    ARG_UNUSED(c); // Ignore the third optional thread argument.
    k_sem_take(&allow_update, K_FOREVER); // Wait until the consumer permits the test's second event.
    if (IS_ENABLED(CONFIG_APP_FIXED)) { // Select the safe variant using the application Kconfig option.
        atomic_inc(&fixed_count); // Add the new event through the same atomic API family used by the consumer.
    } else { // Enter the deliberately broken counter variant.
        ++broken_count; // Increment after the consumer's read but before its later reset.
    } // Finish selecting how the event is recorded.
    k_sem_give(&update_done); // Tell the consumer that the producer update has finished.
} // End the producer thread after its single controlled event.
K_THREAD_DEFINE(producer_id, 1536, producer, NULL, NULL, NULL, 4, 0, 0); // Create the producer and its stack at startup.

int main(void) // Run the controlled consumer side of the experiment.
{ // Begin the snapshot and drain demonstration.
    uint32_t pending; // Hold the number of events assigned to this consumer batch.
    if (IS_ENABLED(CONFIG_APP_FIXED)) { // Choose the safe drain operation when configured.
        pending = (uint32_t)atomic_set(&fixed_count, 0); // Obtain the old value and clear the counter as one atomic operation.
    } else { // Choose the unsafe two-step drain for comparison.
        pending = broken_count; // Snapshot one event while leaving the later reset outstanding.
    } // Finish the snapshot or exchange step.
    k_sem_give(&allow_update); // Permit the producer to add the second event at the controlled point.
    k_sem_take(&update_done, K_FOREVER); // Wait until that second event has actually been recorded.
    if (!IS_ENABLED(CONFIG_APP_FIXED)) { // Complete only the deliberately broken read-then-reset sequence.
        broken_count = 0; // Erase the second event that arrived after the earlier snapshot.
    } // Finish the unsafe reset step.
    uint32_t remaining = 0; // Initialize the value used to inspect unconsumed events.
    if (IS_ENABLED(CONFIG_APP_FIXED)) { // Select the safe counter's post-producer state.
        remaining = (uint32_t)atomic_get(&fixed_count); // Observe the new event that the earlier atomic exchange did not erase.
    } else { // Select the broken counter's post-reset state.
        remaining = broken_count; // Observe zero because the later reset erased the new event.
    } // Finish examining the remaining event count.
    printk("pending=%u remaining=%u total=%u expected=2\n", pending, remaining, pending + remaining); // Check consumed-plus-remaining event accounting.
    return 0; // End the consumer after this deterministic experiment.
} // Finish the race-demo application function.
```

### prj.conf

```conf
# Enable the simple console print function used by these examples.
CONFIG_PRINTK=y
# Reserve a starting 2048-byte main-thread stack; measure actual use.
CONFIG_MAIN_STACK_SIZE=2048
# Select the atomic-exchange fix; broken.conf overrides this choice for the comparison.
CONFIG_APP_FIXED=y
```

### Kconfig

```kconfig
# Name the configuration menu for this standalone teaching application.
mainmenu "TechDhaba lost-event example"
# Import Zephyr's core configuration definitions.
source "Kconfig.zephyr"
# Declare the application option used to select the safe variant.
config APP_FIXED
    # Make this a user-visible boolean option.
    bool "Use atomic exchange for the consumer drain"
    # Choose the fixed variant unless an explicit configuration overrides it.
    default y
```

### broken.conf

```conf
# Disable the fix only for the deliberate counterexample build.
CONFIG_APP_FIXED=n
```

### Build and run

Start in this example folder.

```sh
source ~/zephyrproject/.venv/bin/activate # Use the Python environment prepared for the course.
export ZEPHYR_BASE="$HOME/zephyrproject/zephyr" # Identify the pinned Zephyr checkout, including for external apps.
west build -p always -d build/default -b qemu_cortex_m3 . # Configure and compile this application in a clean build directory.
west build -d build/default -t run # Start the configured QEMU target.
```

Build the deliberately broken variant separately:

```sh
west build -p always -d build/broken -b qemu_cortex_m3 . -- -DEXTRA_CONF_FILE=broken.conf # Build the deliberate read/reset bug.
west build -d build/broken -t run # Observe the missing event in the broken variant.
```

### Expected behavior

Default fixed mode: pending=1, remaining=1, total=2. Broken mode: pending=1, remaining=0, total=1. These are expected illustrations.

### Exercise

Build broken mode with the provided broken.conf, then explain exactly which write erases the second event.

### Official references

- https://docs.zephyrproject.org/latest/kernel/services/other/atomic.html
- https://docs.zephyrproject.org/latest/kernel/services/synchronization/semaphores.html

## 8. Two threads protect a shared counter with a mutex

The mutex protects the counter invariant and has a thread owner. The completion semaphore serves a different purpose: it waits for both workers. A higher-priority waiter can trigger priority inheritance for a lower-priority mutex owner. This is a shared-state demonstration, not a measurement of inheritance timing. Mutexes are not for ISR use.

### main.c

```c
#include <zephyr/kernel.h> // Declare mutex ownership, thread creation and completion semaphores.
#include <zephyr/sys/printk.h> // Declare console output used after short protected operations.

K_MUTEX_DEFINE(counter_lock); // Create a mutex whose current owning thread controls counter access.
K_SEM_DEFINE(completed, 0, 2); // Count the completion of both worker threads.
static uint32_t counter; // Initialize the shared counter to zero in static storage.

static void increment(void *a, void *b, void *c) // Define the entry function used by both workers.
{ // Begin one worker's repeated update sequence.
    ARG_UNUSED(a); // Ignore the first optional thread argument.
    ARG_UNUSED(b); // Ignore the second optional thread argument.
    ARG_UNUSED(c); // Ignore the third optional thread argument.
    for (uint32_t i = 0; i < 100; ++i) { // Attempt exactly one hundred protected increments.
        int rc = k_mutex_lock(&counter_lock, K_MSEC(100)); // Block briefly if another thread currently owns the mutex.
        if (rc != 0) { // Handle failure instead of touching the unprotected shared counter.
            printk("mutex lock failed: %d\n", rc); // Record that this worker could not complete all increments.
            k_sem_give(&completed); // Still release main from its wait for this worker's completion.
            return; // End this worker after the lock failure.
        } // Finish the mutex acquisition guard.
        ++counter; // Update shared state only while this thread owns its protecting mutex.
        k_mutex_unlock(&counter_lock); // Release the mutex from the same thread that acquired it.
        k_msleep(5); // Sleep outside the critical section so the mutex is available to the other worker.
    } // Finish this worker's requested increment count.
    k_sem_give(&completed); // Announce that the worker has finished all protected increments.
} // Finish the increment worker's entry function.

K_THREAD_DEFINE(first_id, 1536, increment, NULL, NULL, NULL, 2, 0, 0); // Create the higher-priority worker.
K_THREAD_DEFINE(second_id, 1536, increment, NULL, NULL, NULL, 5, 0, 0); // Create a lower-priority worker using the same mutex.

int main(void) // Wait for both workers before reading the completed result.
{ // Begin the result-collection thread.
    k_sem_take(&completed, K_FOREVER); // Wait for one worker to finish; this semaphore is never reset here.
    k_sem_take(&completed, K_FOREVER); // Wait for the remaining worker to finish before inspecting counter.
    printk("counter=%u expected=200\n", counter); // Read after both completion handoffs; no worker can still modify the counter.
    return counter == 200 ? 0 : -1; // Report whether both sets of increments reached the expected result.
} // Finish the main thread after checking the shared-counter result.
```

### prj.conf

```conf
# Enable the simple console print function used by these examples.
CONFIG_PRINTK=y
# Reserve a starting 2048-byte main-thread stack; measure actual use.
CONFIG_MAIN_STACK_SIZE=2048
```

### Build and run

Start in this example folder.

```sh
source ~/zephyrproject/.venv/bin/activate # Use the Python environment prepared for the course.
export ZEPHYR_BASE="$HOME/zephyrproject/zephyr" # Identify the pinned Zephyr checkout, including for external apps.
west build -p always -d build/default -b qemu_cortex_m3 . # Configure and compile this application in a clean build directory.
west build -d build/default -t run # Start the configured QEMU target.
```

### Expected behavior

Both workers complete and the final counter is 200, unless a reported lock failure causes early completion.

### Exercise

Add a second protected variable and update both under one lock. Explain why two separate atomic counters would not automatically preserve a relation between the variables.

### Official references

- https://docs.zephyrproject.org/latest/kernel/services/synchronization/mutexes.html
- https://docs.zephyrproject.org/latest/kernel/services/synchronization/semaphores.html

## 9. A timer defers processing to a workqueue

Timer callbacks run in interrupt context. The work handler runs in a thread. The same pending work item is not a counted queue of every submit, so a separate atomic tick counter preserves batch accounting. A workqueue can be delayed by earlier handlers. Keep shared handlers short and do not assume a delayed job executes exactly at its requested delay.

### main.c

```c
#include <zephyr/kernel.h> // Declare timers, work items, delayed work and sleeping.
#include <zephyr/sys/atomic.h> // Declare counters that can be shared safely with interrupt context.
#include <zephyr/sys/printk.h> // Declare printing used only by threads and work handlers.

static atomic_t pending_ticks; // Count timer expirations until a worker atomically drains them.
static atomic_t submit_errors; // Record unexpected work-submission failures without printing in the timer callback.

static void drain(struct k_work *work) // Define a handler that runs on the system workqueue thread.
{ // Begin processing outside interrupt context.
    ARG_UNUSED(work); // This handler uses global counters rather than embedding a work item in another object.
    atomic_val_t batch = atomic_set(&pending_ticks, 0); // Take ownership of all ticks recorded before this atomic exchange.
    printk("workqueue drained %ld tick(s)\n", (long)batch); // Print the batch from thread context.
} // Return so the shared workqueue can process its next item.
K_WORK_DEFINE(drain_job, drain); // Create a persistent work item before any timer can submit it.

static void expired(struct k_timer *timer) // Define the timer callback executed by the system clock interrupt path.
{ // Begin the deliberately short timer callback.
    ARG_UNUSED(timer); // The callback does not need to inspect its timer object.
    atomic_inc(&pending_ticks); // Record the expiration even if a work item is already queued.
    int rc = k_work_submit(&drain_job); // Request deferred handling without waiting inside interrupt context.
    if (rc < 0) { // Detect an unexpected submission failure using the API's negative error convention.
        atomic_inc(&submit_errors); // Save the failure for later reporting by a thread.
    } // Finish the nonblocking submission error path.
} // Return immediately instead of performing slow processing in the timer callback.
K_TIMER_DEFINE(periodic, expired, NULL); // Create a timer with this expiry callback and no stop callback.

static void announce(struct k_work *work) // Define a second handler for a one-shot delayed activity.
{ // Begin the delayed-work handler in workqueue thread context.
    ARG_UNUSED(work); // This handler requires no additional state from the work object.
    printk("Delayed work became eligible after 1500 ms\n"); // Describe eligibility without claiming exact execution latency.
} // Release the workqueue after the short notification.
K_WORK_DELAYABLE_DEFINE(announcement, announce); // Create a delayable item whose storage persists for the application lifetime.

int main(void) // Start asynchronous services after all static objects exist.
{ // Begin timer and delayed-work startup.
    int rc = k_work_reschedule(&announcement, K_MSEC(1500)); // Schedule the one-shot activity after the requested delay.
    if (rc < 0) { return rc; } // Stop main if delayed-work scheduling unexpectedly fails.
    k_timer_start(&periodic, K_MSEC(100), K_MSEC(100)); // Request the first expiry and later expiries every 100 ms.
    for (;;) { // Keep a low-rate thread available to report submission problems.
        k_msleep(2000); // Avoid polling the asynchronous objects in a busy loop.
        printk("submission_errors=%ld\n", (long)atomic_get(&submit_errors)); // Observe errors without unsafe concurrent counter access.
    } // Continue monitoring while the timer and workqueue operate independently.
    return 0; // Retain a normal return for a future finite demonstration.
} // Finish the timer/workqueue application's main function.
```

### prj.conf

```conf
# Enable the simple console print function used by these examples.
CONFIG_PRINTK=y
# Reserve a starting 2048-byte main-thread stack; measure actual use.
CONFIG_MAIN_STACK_SIZE=2048
# Reserve a starting stack budget for the system workqueue handlers.
CONFIG_SYSTEM_WORKQUEUE_STACK_SIZE=2048
```

### Build and run

Start in this example folder.

```sh
source ~/zephyrproject/.venv/bin/activate # Use the Python environment prepared for the course.
export ZEPHYR_BASE="$HOME/zephyrproject/zephyr" # Identify the pinned Zephyr checkout, including for external apps.
west build -p always -d build/default -b qemu_cortex_m3 . # Configure and compile this application in a clean build directory.
west build -d build/default -t run # Start the configured QEMU target.
```

### Expected behavior

The work handler reports drained tick batches. A delayed announcement appears after it becomes eligible. A zero batch is possible after overlapping drains/submissions; account for the tick totals rather than assuming one printed line per tick.

### Exercise

Add controlled slow processing in the work handler. Observe tick batching and explain why the timer callback must remain short.

### Official references

- https://docs.zephyrproject.org/latest/kernel/services/timing/timers.html
- https://docs.zephyrproject.org/latest/kernel/services/threads/workqueue.html
- https://docs.zephyrproject.org/latest/kernel/services/other/atomic.html

## 10. Integrated periodic acquisition, message queue and heartbeat

The default source is simulated and can run on QEMU. The same code can be built for STM32F407, where it uses led0 when ready. The startup gate prevents workers from touching resources before main finishes setup. A binary sampling semaphore merges overdue releases, while the atomic dropped counter counts failed queue insertions only. These are different loss mechanisms. No hard deadline guarantee is implied by the example priorities or timeouts.

### main.c

```c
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
```

### prj.conf

```conf
# Enable the simple console print function used by these examples.
CONFIG_PRINTK=y
# Reserve a starting 2048-byte main-thread stack; measure actual use.
CONFIG_MAIN_STACK_SIZE=2048
# Allow the optional board LED path while keeping QEMU code conditional.
CONFIG_GPIO=y
# Enable the structured logging API used by the pipeline.
CONFIG_LOG=y
# Retain information, warning and error messages by default.
CONFIG_LOG_DEFAULT_LEVEL=3
# Defer log formatting/transport where the logging configuration supports it.
CONFIG_LOG_MODE_DEFERRED=y
# Give the main heartbeat lower priority than acquisition and processing.
CONFIG_MAIN_THREAD_PRIORITY=7
```

### Build and run

Start in this example folder.

```sh
source ~/zephyrproject/.venv/bin/activate # Use the Python environment prepared for the course.
export ZEPHYR_BASE="$HOME/zephyrproject/zephyr" # Identify the pinned Zephyr checkout, including for external apps.
west build -p always -d build/default -b qemu_cortex_m3 . # Configure and compile this application in a clean build directory.
west build -d build/default -t run # Start the configured QEMU target.
```

Optional STM32 build of the same simulated pipeline:

```sh
west build -p always -d build/stm32 -b stm32f4_disco/stm32f407xx . # Build the same simulation with optional board LED support.
west flash -d build/stm32 -r openocd # Program this STM32 build through the selected runner.
```

### Expected behavior

Readings appear about every 100 ms, and heartbeat logs appear about every second. Real timing depends on configuration and workload. STM32 additionally toggles the optional LED.

### Exercise

Replace only the simulated acquisition with the checked I2C read from example 06. Define the read-error policy and account for controller transfer timeout separately from the queue timeout.

### Official references

- https://docs.zephyrproject.org/latest/kernel/services/timing/timers.html
- https://docs.zephyrproject.org/latest/kernel/services/data_passing/message_queues.html
- https://docs.zephyrproject.org/latest/services/logging/index.html

## Common CMakeLists.txt pattern

Each project supplies its own name but uses this structure:

```cmake
cmake_minimum_required(VERSION 3.28.0) # Reject older CMake versions for this course baseline.
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE}) # Load the selected Zephyr workspace's build integration.
project(commented_example) # Name this independent application.
target_sources(app PRIVATE src/main.c) # Compile the annotated source as application firmware.
```

## Points to explain after running the examples

- A sleeping or blocked thread is not a ready thread waiting for a time slice.
- A semaphore notification does not automatically preserve every physical event.
- A message queue copies values; pointer targets need a separate lifetime rule.
- A mutex protects ownership and a shared invariant, and is not an ISR lock.
- A timer callback is interrupt context. Workqueue handlers are thread context.
- Volatile does not make a read followed by a reset indivisible.
- A memory barrier is not a substitute for DMA cache maintenance.
- Controller readiness does not prove that an external I2C device will acknowledge.
- Queue timeouts and driver transfer timeouts are separate from application deadlines.
