#include<zephyr/kernel.h>

#define BUF_SIZE 10
#define INACTIVE -1
#define PRIORITY 5

K_MSGQ_DEFINE(my_msgq,sizeof(char), BUF_SIZE,1);

int count=0;
void thread1(void)
{
	int thread1_revice=0;
	int i=0;
	while(i<BUF_SIZE-1)
	{
		printf("Thread:1 is executing\t");
		count++;
		k_msgq_put(&my_msgq,&count,K_NO_WAIT);
		k_msleep(1000);
		k_msgq_get(&my_msgq,&thread1_revice,K_NO_WAIT);
		printf("Thread 1 :receive:%d\n",thread1_revice);
		i++;
	}


}

void thread2(void)
{
	int thread2_receive=0;
	int i=0;
	while(i<9)
	{
		printf("thread:2 is executing\t");
		k_msgq_get(&my_msgq,&thread2_receive,K_NO_WAIT);
		printf("Thread 2 :receive:%d\n",thread2_receive);
		count--;	
		k_msgq_put(&my_msgq,&count,K_NO_WAIT);
		i++;
		k_msleep(1000);
	}
}

K_THREAD_DEFINE(thread_id,1024,thread1,NULL,NULL,NULL,2,0,100);
K_THREAD_DEFINE(thread_1,1024,thread2,NULL,NULL,NULL,5,0,100);
