#include<zephyr/kernel.h>

int count=0;
void thread1(void)
{
	while(1)
	{
		printf("Thread:1 is executing\t");
		count++;
		printf("t1 count :%d\n",count);
		k_msleep(1000);
	}
}

void thread2(void)
{
	while(1)
	{
		printf("thread:2 is executing\t");
		count--;
		printf("t2 count :%d\n",count);
		k_msleep(1000);
	}
}

K_THREAD_DEFINE(thread_id,1024,thread1,NULL,NULL,NULL,5,0,100);
K_THREAD_DEFINE(thread_1,1024,thread2,NULL,NULL,NULL,2,0,100);
