#include<zephyr/kernel.h>

#define STACK_SIZE 1024

K_THREAD_STACK_DEFINE(stack1,STACK_SIZE);
K_THREAD_STACK_DEFINE(stack2,STACK_SIZE);

struct k_thread t1,t2;
K_MUTEX_DEFINE(m);

int c=0;

void thread1(void *p1,void *p2,void *p3)
{
	while(1)
	{
		printf("Thread 1: Requesting Mutex\n");

		k_mutex_lock(&m,K_FOREVER);

		printf("Thread 1: Mutex accquired\n");

		c++;

		printf("Thread 1: count=%d\n",c);

		k_busy_wait(5000000);

		printf("Thread 1:Releasing Mutex\n");

		k_mutex_unlock(&m);

		k_msleep(1000);

	}
}

void thread2(void *p1, void *p2, void *p3)
{
    while (1)
    {
        printk("Thread 2: Requesting mutex\n");

        k_mutex_lock(&m, K_FOREVER);

        printk("Thread 2: Mutex acquired\n");

        c++;

        printk("Thread 2: Count = %d\n", c);

        printk("Thread 2: Releasing mutex\n");

        k_mutex_unlock(&m);

        k_msleep(1000);
    }
}

int main(void)
{
	k_thread_create(&t1,stack1,K_THREAD_STACK_SIZEOF(stack1),thread1,NULL,NULL,NULL,5,0,K_NO_WAIT);
	k_thread_create(&t2,stack2,K_THREAD_STACK_SIZEOF(stack2),thread2,NULL,NULL,NULL,2,0,K_SECONDS(2));

	return 0;
}
