#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
K_MUTEX_DEFINE(lock);
K_CONDVAR_DEFINE(changed);
static bool available;
static void producer(void *a, void *b, void *c)
{
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c);
    k_mutex_lock(&lock, K_FOREVER);
    available = true;
    k_condvar_signal(&changed);
    k_mutex_unlock(&lock);
}
K_THREAD_DEFINE(prod, 1024, producer, NULL, NULL, NULL, 5, 0, 0);
int main(void)
{
    k_mutex_lock(&lock, K_FOREVER);
    while (!available) {
        int rc = k_condvar_wait(&changed, &lock, K_MSEC(500));
        if (rc) { printk("wait=%d\n", rc); k_mutex_unlock(&lock); return 1; }
    }
    printk("predicate ready\n");
    k_mutex_unlock(&lock);
    return 0;
}
