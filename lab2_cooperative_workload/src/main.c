/* Lab 2: cooperative workload
 * The priority -1 (cooperative) worker stays eligible through the busy
 * interval and yields. An observer at priority 1 prints a heartbeat every
 * 20 ms so you can see the gap while the worker hogs the CPU.
 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#define STACK_SIZE 1024
#define WORKER_PRIO (-1)
#define OBSERVER_PRIO 1

K_THREAD_STACK_DEFINE(worker_stack, STACK_SIZE);
K_THREAD_STACK_DEFINE(observer_stack, STACK_SIZE);
static struct k_thread worker_data, observer_data;

static void worker(void *a, void *b, void *c)
{
	k_msleep(10);
	printk("coop: beginning CPU workload (t=%u ms)\n", k_uptime_get_32());
	k_busy_wait(80000);              /* 80 ms of pure CPU */
	k_yield();                       /* only equal-priority threads can run */
	printk("coop: now sleeping (t=%u ms)\n", k_uptime_get_32());
	k_msleep(5);
	printk("coop: done (t=%u ms)\n", k_uptime_get_32());
}

static void observer(void *a, void *b, void *c)
{
	for (int i = 0; i < 8; i++) {
		printk("observer tick %d at %u ms\n", i, k_uptime_get_32());
		k_msleep(20);
	}
}

int main(void)
{
	k_thread_create(&worker_data, worker_stack, K_THREAD_STACK_SIZEOF(worker_stack),
			worker, NULL, NULL, NULL, WORKER_PRIO, 0, K_NO_WAIT);
	k_thread_create(&observer_data, observer_stack, K_THREAD_STACK_SIZEOF(observer_stack),
			observer, NULL, NULL, NULL, OBSERVER_PRIO, 0, K_NO_WAIT);
	return 0;
}
