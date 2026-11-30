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
