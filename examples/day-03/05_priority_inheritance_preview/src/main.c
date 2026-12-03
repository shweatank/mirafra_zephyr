#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/util.h>

/* Day 4 primitives used only to control this Day 3 scheduling experiment. */
K_MUTEX_DEFINE(resource);
K_SEM_DEFINE(low_has_lock, 0, 1);
K_THREAD_STACK_DEFINE(low_stack, 2048);
K_THREAD_STACK_DEFINE(high_stack, 2048);
K_THREAD_STACK_DEFINE(medium_stack, 2048);
static struct k_thread low_thread, high_thread, medium_thread;

static void low_entry(void *a, void *b, void *c)
{
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c);
    int ret = k_mutex_lock(&resource, K_FOREVER);
    if (ret != 0) { return; }
    printk("LOW acquired mutex, priority=%d\n",
           k_thread_priority_get(k_current_get()));
    k_sem_give(&low_has_lock); /* Wakes priority-0 main before this returns. */
    printk("LOW resumes, effective priority=%d\n",
           k_thread_priority_get(k_current_get()));
    k_busy_wait(30000);
    ret = k_mutex_unlock(&resource);
    printk("LOW unlock=%d restored priority=%d\n", ret,
           k_thread_priority_get(k_current_get()));
}
static void high_entry(void *a, void *b, void *c)
{
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c);
    printk("HIGH requests mutex\n");
    int ret = k_mutex_lock(&resource, K_FOREVER);
    printk("HIGH acquired mutex, result=%d\n", ret);
    if (ret == 0) { (void)k_mutex_unlock(&resource); }
}
static void medium_entry(void *a, void *b, void *c)
{
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c);
    printk("MEDIUM begins CPU work\n");
    k_busy_wait(30000);
    printk("MEDIUM done\n");
}
int main(void)
{
    k_tid_t low = k_thread_create(&low_thread, low_stack,
        K_THREAD_STACK_SIZEOF(low_stack), low_entry,
        NULL, NULL, NULL, 8, 0, K_NO_WAIT);
    int ret = k_sem_take(&low_has_lock, K_SECONDS(2));
    if (ret != 0) { printk("setup failed=%d\n", ret); return 0; }
    k_tid_t med = k_thread_create(&medium_thread, medium_stack,
        K_THREAD_STACK_SIZEOF(medium_stack), medium_entry,
        NULL, NULL, NULL, 4, 0, K_NO_WAIT);
    k_tid_t high = k_thread_create(&high_thread, high_stack,
        K_THREAD_STACK_SIZEOF(high_stack), high_entry,
        NULL, NULL, NULL, 1, 0, K_NO_WAIT);
    (void)k_thread_join(high, K_SECONDS(3));
    (void)k_thread_join(med, K_SECONDS(3));
    (void)k_thread_join(low, K_SECONDS(3));
    return 0;
}
