/* Lab 4: controlled startup
 * Main ensures L owns the lock before releasing H and M.
 * H (prio 1) needs the lock held by L (prio 5); M (prio 3) is CPU-bound.
 *
 * Default (k_mutex): L inherits H's priority, finishes, H runs before M.
 * With CONFIG_LAB4_NO_INHERITANCE=y: M starves L, so H is delayed
 * until M finishes (priority inversion).
 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

#define STACK_SIZE 1024
#define HIGH_PRIO 1
#define MEDIUM_PRIO 3
#define LOW_PRIO 5

K_THREAD_STACK_DEFINE(high_stack, STACK_SIZE);
K_THREAD_STACK_DEFINE(medium_stack, STACK_SIZE);
K_THREAD_STACK_DEFINE(low_stack, STACK_SIZE);
static struct k_thread high_data, medium_data, low_data;

K_SEM_DEFINE(low_gate, 0, 1);
K_SEM_DEFINE(medium_gate, 0, 1);
K_SEM_DEFINE(high_gate, 0, 1);
K_SEM_DEFINE(owner_ready, 0, 1);

#ifdef CONFIG_LAB4_NO_INHERITANCE
K_SEM_DEFINE(lock, 1, 1);
#define LOCK()   k_sem_take(&lock, K_FOREVER)
#define UNLOCK() k_sem_give(&lock)
#define LOCK_KIND "binary semaphore (no inheritance)"
#else
K_MUTEX_DEFINE(lock);
#define LOCK()   k_mutex_lock(&lock, K_FOREVER)
#define UNLOCK() k_mutex_unlock(&lock)
#define LOCK_KIND "mutex (priority inheritance)"
#endif

static uint32_t t0;
#define NOW() (k_uptime_get_32() - t0)

static void low_thread(void *a, void *b, void *c)
{
	k_sem_take(&low_gate, K_FOREVER);
	LOCK();
	printk("[%3u ms] L: owns the lock\n", NOW());
	k_sem_give(&owner_ready);

	k_busy_wait(100000);             /* 100 ms of work inside critical section */

	printk("[%3u ms] L: releasing the lock (prio now %d)\n", NOW(),
	       k_thread_priority_get(k_current_get()));
	UNLOCK();
	printk("[%3u ms] L: done\n", NOW());
}

static void medium_thread(void *a, void *b, void *c)
{
	k_sem_take(&medium_gate, K_FOREVER);
	printk("[%3u ms] M: start CPU work\n", NOW());
	k_busy_wait(200000);             /* 200 ms CPU hog */
	printk("[%3u ms] M: done\n", NOW());
}

static void high_thread(void *a, void *b, void *c)
{
	k_sem_take(&high_gate, K_FOREVER);
	printk("[%3u ms] H: requesting the lock\n", NOW());
	LOCK();
	printk("[%3u ms] H: got the lock\n", NOW());
	UNLOCK();
	printk("[%3u ms] H: done\n", NOW());
}

int main(void)
{
	k_tid_t high_tid, medium_tid, low_tid;

	t0 = k_uptime_get_32();
	printk("Lab 4: lock is a %s\n", LOCK_KIND);

	high_tid = k_thread_create(&high_data, high_stack, K_THREAD_STACK_SIZEOF(high_stack),
				   high_thread, NULL, NULL, NULL, HIGH_PRIO, 0, K_NO_WAIT);
	medium_tid = k_thread_create(&medium_data, medium_stack, K_THREAD_STACK_SIZEOF(medium_stack),
				     medium_thread, NULL, NULL, NULL, MEDIUM_PRIO, 0, K_NO_WAIT);
	low_tid = k_thread_create(&low_data, low_stack, K_THREAD_STACK_SIZEOF(low_stack),
				  low_thread, NULL, NULL, NULL, LOW_PRIO, 0, K_NO_WAIT);

	k_sem_give(&low_gate);
	k_sem_take(&owner_ready, K_FOREVER);   /* L owns the lock before H and M start */
	k_sem_give(&medium_gate);
	k_sem_give(&high_gate);

	k_thread_join(high_tid, K_FOREVER);
	k_thread_join(medium_tid, K_FOREVER);
	k_thread_join(low_tid, K_FOREVER);

	printk("All threads finished\n");
	return 0;
}
