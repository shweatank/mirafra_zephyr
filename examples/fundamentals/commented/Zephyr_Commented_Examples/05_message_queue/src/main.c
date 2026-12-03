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
