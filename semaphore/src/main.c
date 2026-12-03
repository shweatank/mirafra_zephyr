#include<zephyr/kernel.h>

#define STACK_SIZE 1024

K_THREAD_STACK_DEFINE(my_stack1,STACK_SIZE);
K_THREAD_STACK_DEFINE(my_stack2,STACK_SIZE);

struct k_thread t1, t2;

K_SEM_DEFINE(s1,0,1);

void thread1(void *p1,void *p2,void *p3){
	while(1)
	{
		printf("Thread 1: Waiting for the semaphore\n");
		k_sem_take(&s1,K_FOREVER);
		printf("Semaphore received\n");
		k_busy_wait(2000000);

	}
}

void thread2(void *p1,void *p2,void *p3){
	while(1)
	{
		k_msleep(3000);
		printf("Thread 2: Give semaphore\n");
		k_sem_give(&s1);
	}
}

int main()
{
	k_thread_create(&t1,my_stack1,K_THREAD_STACK_SIZEOF(my_stack1),thread1,NULL,NULL,NULL,2,0,K_NO_WAIT);
	k_thread_create(&t2,my_stack2,K_THREAD_STACK_SIZEOF(my_stack2),thread2,NULL,NULL,NULL,5,0,K_NO_WAIT);

	return 0;
}
