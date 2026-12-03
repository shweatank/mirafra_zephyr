#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#define STACK_SIZE 1024
#define THREAD_PRIORITY 5

void worker1_function(void *a, void *b, void *c)
{
    for (int i = 1; i <= 3; i++)
    {
        printk("Worker 1 running : %d\n", i);
        k_msleep(500);
    }

    printk("Worker 1 completed\n");
}

void worker2_function(void *a, void *b, void *c)
{
    for (int i = 1; i <= 3; i++)
    {
        printk("Worker 2 running : %d\n", i);
        k_msleep(500);
    }

    printk("Worker 2 completed\n");
}

K_THREAD_DEFINE(worker1_id,
                STACK_SIZE,
                worker1_function,
                NULL,
                NULL,
                NULL,
                THREAD_PRIORITY,
                0,
                0);

K_THREAD_STACK_DEFINE(worker2_stack, STACK_SIZE);

struct k_thread worker2_control;

int main(void)
{
    printk("\nMain thread started\n\n");

    k_tid_t worker2_id;

    worker2_id = k_thread_create(
                    &worker2_control,
                    worker2_stack,
                    K_THREAD_STACK_SIZEOF(worker2_stack),
                    worker2_function,
                    NULL,
                    NULL,
                    NULL,
                    THREAD_PRIORITY,
                    0,
                    K_NO_WAIT);

    printk("Worker 2 created\n");

    k_thread_join(worker1_id, K_FOREVER);
    printk("Worker 1 joined\n");

    k_thread_join(worker2_id, K_FOREVER);
    printk("Worker 2 joined\n");

    printk("\nAll workers finished\n");

    while (1)
    {
        k_sleep(K_SECONDS(1));
    }

    return 0;
}
