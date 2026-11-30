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
