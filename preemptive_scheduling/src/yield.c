#include<zephyr/kernel.h>


#define STACK_SIZE 1024

K_THREAD_STACK_DEFINE(stack1,STACK_SIZE);
K_THREAD_STACK_DEFINE(stack2,STACK_SIZE);

struct k_thread my_thread1;

struct k_thread my_thread2;

void thread1(void *p1,void *p2,void *p3)
{
	while(1)
	{
		printf("High priority\n");

		k_msleep(1000);

	}

}
void thread2(void *p1,void *p2,void *p3)
{
	while(1)
	{
		printf("low priority\n");

		k_busy_wait(3000000);

		printf("Low priority completed\n");

		k_yield();

	}

}

int main(void)
{
	k_thread_create(&my_thread1,stack1,K_THREAD_STACK_SIZEOF(stack1),thread1,NULL,NULL,NULL,2,0,K_NO_WAIT);
	k_thread_create(&my_thread2,stack2,K_THREAD_STACK_SIZEOF(stack2),thread2,NULL,NULL,NULL,2,0,K_NO_WAIT);

	return 0;
}
