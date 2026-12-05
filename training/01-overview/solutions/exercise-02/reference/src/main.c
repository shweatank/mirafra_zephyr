#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
static void worker(void *a, void *b, void *c)
{
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c);
    for (int i = 0; i < 8; ++i) {
        printk("worker role: %d\n", i);
        k_sleep(K_MSEC(200));
    }
}
K_THREAD_DEFINE(worker_id, 1024, worker, NULL, NULL, NULL, 4, 0, 0);
int main(void)
{
    for (int i = 0; i < 4; ++i) {
        printk("main role: %d\n", i);
        k_sleep(K_MSEC(400));
    }
    return 0;
}
