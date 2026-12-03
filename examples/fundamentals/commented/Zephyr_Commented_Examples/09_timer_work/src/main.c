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
