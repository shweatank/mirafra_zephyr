#include<zephyr/kernel.h>

#define STACK_SIZE 1024

K_LIFO_DEFINE(mylifo);

struct data_item{
	void *lifo_reserved;
	int value;
};


static struct data_item data[3];


void producer(void *p1,void *p2,void *p3)
{
	for(int i=0;i<3;i++)
	{
		data[i].value=(i+1)*10;

		k_lifo_put(&mylifo,&data[i]);

		printf("Producer inserted:%d\n",data[i].value);
	}
}

void consumer(void *p1,void *p2,void *p3)
{
	struct data_item *received;

	for(int i=0;i<3;i++)
	{
		received=k_lifo_get(&mylifo,K_FOREVER);

		printf("Consumer received:%d\n",received->value);
	}
}

K_THREAD_DEFINE(p1,STACK_SIZE,producer,NULL,NULL,NULL,5,0,0);
K_THREAD_DEFINE(c1,STACK_SIZE,consumer,NULL,NULL,NULL,2,0,0);

int main()
{
	return 0;
}
