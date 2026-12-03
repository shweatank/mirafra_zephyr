#include<zephyr/kernel.h>

#define STACK_SIZE 1024

K_THREAD_STACK_DEFINE(my_stack1,STACK_SIZE);
K_THREAD_STACK_DEFINE(my_stack2,STACK_SIZE);

struct k_thread t1,t2;

void thread1(void *p1,void *p2,void *p3)
{
	while(1)
	{
		printf("High Priority thread is executing\n");
		k_busy_wait(1000000);
		k_msleep(2000);


	}

}


void thread2(void *p1,void *p2,void *p3)
{
	while(1)
	{
		printf("Low priority thread is executing\n");

		k_msleep(1000);

	}

}

int main(void)
{
	k_thread_create(&t1,my_stack1,K_THREAD_STACK_SIZEOF(my_stack1),thread1,NULL,NULL,NULL,-2,0,K_SECONDS(2));
	k_thread_create(&t2,my_stack2,K_THREAD_STACK_SIZEOF(my_stack2),thread2,NULL,NULL,NULL,-1,0,K_NO_WAIT);
}
