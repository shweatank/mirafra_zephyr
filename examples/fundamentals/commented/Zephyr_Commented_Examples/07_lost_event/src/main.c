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
