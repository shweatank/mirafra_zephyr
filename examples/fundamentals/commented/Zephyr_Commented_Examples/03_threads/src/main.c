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
