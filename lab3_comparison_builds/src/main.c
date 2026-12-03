/* Lab 3: equal-priority CPU loops
 * Both workers share one deadline and use separate result slots.
 * Main reads results only after joining both.
 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#define STACK_SIZE 1024
#define WORKER_PRIO 5          /* both workers: same, preemptible priority */
#define RUN_MS 1000

K_THREAD_STACK_DEFINE(stack0, STACK_SIZE);
K_THREAD_STACK_DEFINE(stack1, STACK_SIZE);
static struct k_thread thread0, thread1;

K_SEM_DEFINE(start_gate, 0, 2);

static volatile uint32_t deadline;
static volatile uint32_t results[2];

static void worker(void *p1, void *p2, void *p3)
{
	int id = (int)(intptr_t)p1;

	k_sem_take(&start_gate, K_FOREVER);
	uint32_t count = 0;

	while ((int32_t)(deadline - k_uptime_get_32()) > 0) {
		++count;
	}
	results[id] = count;
}

int main(void)
{
	k_tid_t t0 = k_thread_create(&thread0, stack0, K_THREAD_STACK_SIZEOF(stack0),
				     worker, (void *)0, NULL, NULL, WORKER_PRIO, 0, K_NO_WAIT);
	k_tid_t t1 = k_thread_create(&thread1, stack1, K_THREAD_STACK_SIZEOF(stack1),
				     worker, (void *)1, NULL, NULL, WORKER_PRIO, 0, K_NO_WAIT);

	printk("timeslicing: %s, slice size: %d ms\n",
	       IS_ENABLED(CONFIG_TIMESLICING) ? "enabled" : "disabled",
	       CONFIG_TIMESLICE_SIZE);

	deadline = k_uptime_get_32() + RUN_MS;
	k_sem_give(&start_gate);
	k_sem_give(&start_gate);

	k_thread_join(t0, K_FOREVER);
	k_thread_join(t1, K_FOREVER);

	printk("worker 0 count: %u\n", results[0]);
	printk("worker 1 count: %u\n", results[1]);
	return 0;
}
