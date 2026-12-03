#include<zephyr/kernel.h>
#include<zephyr/drivers/gpio.h>

#define STACK_SIZE 1024
#define PRIORITY 5

static const struct gpio_dt_spec orange = GPIO_DT_SPEC_GET(DT_ALIAS(led0),gpios);

static const struct gpio_dt_spec green = GPIO_DT_SPEC_GET(DT_ALIAS(led1),gpios);

K_THREAD_STACK_DEFINE(stack1,STACK_SIZE);
K_THREAD_STACK_DEFINE(stack2,STACK_SIZE);

struct k_thread thread1_data;
struct k_thread thread2_data;

k_tid_t tid1;
k_tid_t tid2;

void thread1(void *p1,void *p2,void *p3)
{
	while(1)
	{
		gpio_pin_toggle_dt(&orange);

		k_msleep(1000);

	}
}


void thread2(void *P1,void *p2,void *p3)
{
	while(1)
	{
		gpio_pin_toggle_dt(&green);

		k_msleep(1000);

	}
}

int main()
{
    if (!gpio_is_ready_dt(&orange) ||
        !gpio_is_ready_dt(&green))
    {
        return -1;
    }

    if (gpio_pin_configure_dt(&orange,
                              GPIO_OUTPUT_INACTIVE) < 0)
    {
        return -1;
    }

    if (gpio_pin_configure_dt(&green,
                              GPIO_OUTPUT_INACTIVE) < 0)
    {
        return -1;
    }

    /* Create Thread 1 */

    tid1 = k_thread_create(&thread1_data,stack1,K_THREAD_STACK_SIZEOF(stack1),thread1,NULL, NULL, NULL,PRIORITY,0,K_NO_WAIT);

    /* Create Thread 2 */

    tid2 = k_thread_create(&thread2_data,stack2,K_THREAD_STACK_SIZEOF(stack2),thread2,NULL, NULL, NULL,PRIORITY,0, K_NO_WAIT);

    printk("Dynamic threads created\n");

    return 0;
}
