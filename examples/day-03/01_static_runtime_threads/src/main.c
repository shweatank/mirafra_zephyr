#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/util.h>

/* Runtime creation can use permanent storage: no heap is needed here. */
K_THREAD_STACK_DEFINE(runtime_stack, 2048);
static struct k_thread runtime_thread;
static const char runtime_label[] = "runtime";

static void worker(void *p1, void *p2, void *p3)
{
    const char *label = p1;
    ARG_UNUSED(p2);
    ARG_UNUSED(p3);

    for (int i = 0; i < 5; ++i) {
        printk("%u ms: %s iteration=%d priority=%d\n",
               k_uptime_get_32(), label, i,
               k_thread_priority_get(k_current_get()));
        /* Sleep this thread; the scheduler can run other ready threads. */
        k_msleep(200);
    }
    /* Returning ends this worker, without ending the other threads. */
}

/* In this Zephyr 4.2 macro, the last argument is an integer delay in ms. */
K_THREAD_DEFINE(static_worker, 2048, worker,
                "static", NULL, NULL, 4, 0, 0);

int main(void)
{
    printk("main runs in its own kernel thread\n");
    /* K_FOREVER creates an initially inactive thread. */
    k_tid_t tid = k_thread_create(&runtime_thread, runtime_stack,
        K_THREAD_STACK_SIZEOF(runtime_stack), worker,
        (void *)runtime_label, NULL, NULL, 3, 0, K_FOREVER);
    (void)k_thread_name_set(tid, "td_runtime");
    k_thread_start(tid);

    /* These joins block main until the workers actually terminate. */
    int a = k_thread_join(tid, K_SECONDS(5));
    int b = k_thread_join(static_worker, K_SECONDS(5));
    printk("join results: runtime=%d static=%d\n", a, b);
    return 0;
}
