/* Lab 2: observer timing
 * Compare requested waiting time (20 ms) with actual elapsed time.
 * Default: worker priority -1 (cooperative) -> observer is delayed.
 * Variant: worker priority 3 -> observer at priority 1 preempts it.
 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#define STACK_SIZE 1024
#define OBSERVER_PRIO 1

K_THREAD_STACK_DEFINE(worker_stack, STACK_SIZE);
K_THREAD_STACK_DEFINE(observer_stack, STACK_SIZE);
static struct k_thread worker_data, observer_data;

static void worker(void *a, void *b, void *c)
{
	k_msleep(10);
	printk("worker (prio %d): busy for 80 ms\n", CONFIG_WORKER_PRIORITY);
	k_busy_wait(80000);
	k_yield();
	printk("worker: finished at %u ms\n", k_uptime_get_32());
}

static void observer(void *a, void *b, void *c)
{
	k_msleep(5);                     /* let the worker get going */

	uint32_t before = k_uptime_get_32();
	k_msleep(20);
	printk("observer elapsed: %u ms\n", k_uptime_get_32() - before);
}

int main(void)
{
	printk("Lab 2 observer timing, worker priority = %d\n", CONFIG_WORKER_PRIORITY);

	k_thread_create(&worker_data, worker_stack, K_THREAD_STACK_SIZEOF(worker_stack),
			worker, NULL, NULL, NULL, CONFIG_WORKER_PRIORITY, 0, K_NO_WAIT);
	k_thread_create(&observer_data, observer_stack, K_THREAD_STACK_SIZEOF(observer_stack),
			observer, NULL, NULL, NULL, OBSERVER_PRIO, 0, K_NO_WAIT);
	return 0;
}
