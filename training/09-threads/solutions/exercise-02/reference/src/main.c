#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
K_THREAD_STACK_DEFINE(stack, 1024);
static struct k_thread thread;
static int result;
static void worker(void *a, void *b, void *c)
{
    ARG_UNUSED(b); ARG_UNUSED(c);
    result = *(int *)a * 2; /* main retains this argument until join. */
}
int main(void)
{
    int input = 21;
    k_tid_t tid = k_thread_create(&thread, stack, K_THREAD_STACK_SIZEOF(stack),
                                  worker, &input, NULL, NULL, 5, 0, K_MSEC(100));
    int rc = k_thread_join(tid, K_MSEC(500));
    if (rc) { printk("join failed: %d\n", rc); return 1; }
    printk("result=%d\n", result);
    return result == 42 ? 0 : 1;
}
