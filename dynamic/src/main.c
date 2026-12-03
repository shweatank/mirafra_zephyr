#include<zephyr/kernel.h>

#define STACK_SIZE 1024

K_THREAD_STACK_DEFINE(stack1,STACK_SIZE);
K_THREAD_STACK_DEFINE(stack2,STACK_SIZE);

struct k_thread thread_data1;
struct k_thread thread_data2;


void thread1(void *p1,void *p2,void *p3)
{
	while(1)
	{
		printf("High priority thread executing\n");

		k_msleep(1000);
	}

}

void thread2(void *p1,void *p2,void *p3)
{
	while(1)
	{
		printf("Low priority thread executing\n");

		k_msleep(1000);
	}

}


int main(void)
{
	k_thread_create(&thread_data1,stack1,K_THREAD_STACK_SIZEOF(stack1),thread1,NULL,NULL,NULL,2,0,K_NO_WAIT);
	k_thread_create(&thread_data2,stack2,K_THREAD_STACK_SIZEOF(stack2),thread2,NULL,NULL,NULL,2,0,K_NO_WAIT);
	return 0;
}



