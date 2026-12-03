#include <zephyr/kernel.h>

#define STACKSIZE 1024
#define PRIORITY  7
#define SLEEPTIME 500

struct k_fifo my_fifo;

K_SEM_DEFINE(data_available, 1, 1);

struct data_item_t
{
    void *fifo_reserved;

    uint32_t field1;
    uint32_t field2;
    uint32_t field3;
};

K_THREAD_STACK_DEFINE(producer_stack_area, STACKSIZE);
K_THREAD_STACK_DEFINE(consumer_stack_area, STACKSIZE);

struct k_thread producer_thread_data;
struct k_thread consumer_thread_data;

void producer_thread(void *p1, void *p2, void *p3)
{
    struct data_item_t tx_data;

    uint32_t i = 1;

    while (1)
    {
        k_sem_take(&data_available, K_FOREVER);

        tx_data.field1 = 10 * i;
        tx_data.field2 = 20 * i;
        tx_data.field3 = 30 * i;

        printk("Producer: Sending data\n");

        k_fifo_put(&my_fifo, &tx_data);

        i++;

        k_msleep(SLEEPTIME);
    }
}

void consumer_thread(void *p1, void *p2, void *p3)
{
    struct data_item_t *rx_data;

    while (1)
    {
        rx_data = k_fifo_get(&my_fifo, K_FOREVER);

        printk("Consumer: field1 = %u\n", rx_data->field1);
        printk("Consumer: field2 = %u\n", rx_data->field2);
        printk("Consumer: field3 = %u\n\n", rx_data->field3);

        k_sem_give(&data_available);
    }
}

int main(void)
{
    k_fifo_init(&my_fifo);

    k_thread_create(&producer_thread_data,
                    producer_stack_area,
                    K_THREAD_STACK_SIZEOF(producer_stack_area),
                    producer_thread,
                    NULL, NULL, NULL,
                    PRIORITY, 0, K_NO_WAIT);

    k_thread_create(&consumer_thread_data,
                    consumer_stack_area,
                    K_THREAD_STACK_SIZEOF(consumer_stack_area),
                    consumer_thread,
                    NULL, NULL, NULL,
                    PRIORITY, 0, K_NO_WAIT);

    return 0;
}
