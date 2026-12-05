#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
K_MUTEX_DEFINE(lock);
K_SEM_DEFINE(done, 0, 2);
static int counter;
static int mirrored_counter;
static void increment(void *a, void *b, void *c)
{
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c);
    for (int i = 0; i < 1000; ++i) {
        k_mutex_lock(&lock, K_FOREVER);
        counter++;
        mirrored_counter++; /* Shared state has one owner at a time. */
        k_mutex_unlock(&lock);
        k_yield();
    }
    k_sem_give(&done);
}
K_THREAD_DEFINE(a_id, 1024, increment, NULL, NULL, NULL, 5, 0, 0);
K_THREAD_DEFINE(b_id, 1024, increment, NULL, NULL, NULL, 5, 0, 0);
int main(void)
{
    k_sem_take(&done, K_FOREVER); k_sem_take(&done, K_FOREVER);
    printk("counter=%d expected=2000\n", counter);
    printk("mirrored=%d\n", mirrored_counter);
    return 0;
}
