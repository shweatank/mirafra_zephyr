#include <zephyr/kernel.h>

#define STACK_SIZE 1024
#define PRIORITY   5

/* Allocate thread stacks */
K_THREAD_STACK_DEFINE(stack_a, STACK_SIZE);
K_THREAD_STACK_DEFINE(stack_b, STACK_SIZE);

/* Allocate thread control blocks */
static struct k_thread thread_a_data;
static struct k_thread thread_b_data;

/* Thread identifiers */
static k_tid_t tid_a;
static k_tid_t tid_b;

void thread_a(void *p1, void *p2, void *p3)
{
    int count = 0;

    while (1) {
        printk("Thread A: %d\n", count++);

        k_msleep(1000);
    }
}

void thread_b(void *p1, void *p2, void *p3)
{
    int count = 0;

    while (1) {
        printk("Thread B: %d\n", count++);

        k_msleep(2000);
    }
}

int main(void)
{
    printk("Main thread started\n");

    tid_a = k_thread_create(
        &thread_a_data,
        stack_a,
        K_THREAD_STACK_SIZEOF(stack_a),
        thread_a,
        NULL, NULL, NULL,
        PRIORITY,
        0,
        K_NO_WAIT
    );

    tid_b = k_thread_create(
        &thread_b_data,
        stack_b,
        K_THREAD_STACK_SIZEOF(stack_b),
        thread_b,
        NULL, NULL, NULL,
        PRIORITY,
        0,
        K_NO_WAIT
    );

    k_thread_name_set(tid_a, "worker_a");
    k_thread_name_set(tid_b, "worker_b");
    k_thread_join(tid_a,K_FOREVER);
    k_thread_join(tid_b,K_FOREVER);
    printk("Both threads created\n");

    return 0;
}
