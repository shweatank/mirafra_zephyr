#include <zephyr/kernel.h>

#define STACK_SIZE 1024

K_THREAD_STACK_DEFINE(stack1, STACK_SIZE);
K_THREAD_STACK_DEFINE(stack2, STACK_SIZE);
K_THREAD_STACK_DEFINE(stack3, STACK_SIZE);

struct k_thread low_data;
struct k_thread medium_data;
struct k_thread high_data;

K_MUTEX_DEFINE(my_mutex);

void low_thread(void *p1, void *p2, void *p3)
{
    printk("Low: Requesting mutex\n");

    k_mutex_lock(&my_mutex, K_FOREVER);

    printk("Low: Mutex acquired\n");

    printk("Low: Initial priority = %d\n",
           k_thread_priority_get(k_current_get()));

    for (int i = 0; i < 5; i++)
    {
        k_busy_wait(1000000);

        printk("Low: Executing, priority = %d\n",
               k_thread_priority_get(k_current_get()));
    }

    printk("Low: Releasing mutex\n");

    k_mutex_unlock(&my_mutex);

    printk("Low: Restored priority = %d\n",
           k_thread_priority_get(k_current_get()));
}

void medium_thread(void *p1, void *p2, void *p3)
{
    printk("Medium: Started executing\n");

    k_busy_wait(3000000);

    printk("Medium: Execution completed\n");
}

void high_thread(void *p1, void *p2, void *p3)
{
    printk("High: Requesting mutex\n");

    k_mutex_lock(&my_mutex, K_FOREVER);

    printk("High: Mutex acquired\n");

    k_busy_wait(1000000);

    printk("High: Releasing mutex\n");

    k_mutex_unlock(&my_mutex);
}

int main(void)
{
    k_thread_create(&low_data,
                    stack1,
                    K_THREAD_STACK_SIZEOF(stack1),
                    low_thread,
                    NULL, NULL, NULL,
                    5, 0, K_NO_WAIT);

    k_thread_create(&medium_data,
                    stack2,
                    K_THREAD_STACK_SIZEOF(stack2),
                    medium_thread,
                    NULL, NULL, NULL,
                    3, 0, K_SECONDS(2));

    k_thread_create(&high_data,
                    stack3,
                    K_THREAD_STACK_SIZEOF(stack3),
                    high_thread,
                    NULL, NULL, NULL,
                    2, 0, K_SECONDS(1));

    return 0;
}
