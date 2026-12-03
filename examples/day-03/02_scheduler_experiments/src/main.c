#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/util.h>

K_THREAD_STACK_DEFINE(a_stack, 2048);
K_THREAD_STACK_DEFINE(b_stack, 2048);
static struct k_thread a_thread;
static struct k_thread b_thread;

static void cpu_load(void)
{
    /* Deliberate CPU occupation: this does not put the thread to sleep. */
    for (int i = 0; i < 100; ++i) {
        k_busy_wait(1000);
    }
}

static void a_entry(void *p1, void *p2, void *p3)
{
    ARG_UNUSED(p1); ARG_UNUSED(p2); ARG_UNUSED(p3);
    for (int i = 0; i < 3; ++i) {
        printk("%u ms: A begin %d\n", k_uptime_get_32(), i);
        cpu_load();
        if (CONFIG_TD_SCHED_CASE == 1) {
            k_yield(); /* B has lower priority: it still cannot take over. */
        } else if (CONFIG_TD_SCHED_CASE == 2) {
            k_msleep(20); /* A becomes unready, allowing B to run. */
        }
    }
    printk("%u ms: A done\n", k_uptime_get_32());
}

static void b_entry(void *p1, void *p2, void *p3)
{
    ARG_UNUSED(p1); ARG_UNUSED(p2); ARG_UNUSED(p3);
    for (int i = 0; i < 3; ++i) {
        printk("%u ms: B begin %d\n", k_uptime_get_32(), i);
        cpu_load();
    }
    printk("%u ms: B done\n", k_uptime_get_32());
}

int main(void)
{
    int pa = 2, pb = 5;
    const int mode = CONFIG_TD_SCHED_CASE;
    if (mode == 3 || mode == 4) { pa = 3; pb = 3; }
    if (mode == 5) { pa = -1; pb = -2; }
    printk("case=%d A=%d B=%d slicing=%d\n", mode, pa, pb,
           IS_ENABLED(CONFIG_TIMESLICING));

    /* B is created first. In case 5 it becomes ready after 50 ms. */
    k_tid_t b = k_thread_create(&b_thread, b_stack,
        K_THREAD_STACK_SIZEOF(b_stack), b_entry, NULL, NULL, NULL,
        pb, 0, mode == 5 ? K_MSEC(50) : K_FOREVER);
    k_tid_t a = k_thread_create(&a_thread, a_stack,
        K_THREAD_STACK_SIZEOF(a_stack), a_entry, NULL, NULL, NULL,
        pa, 0, K_FOREVER);
    (void)k_thread_name_set(a, "sched_A");
    (void)k_thread_name_set(b, "sched_B");
    if (mode != 5) { k_thread_start(b); }
    k_thread_start(a);
    /* Main is priority 0, so ordinary workers run when main blocks here. */
    int ra = k_thread_join(a, K_SECONDS(5));
    int rb = k_thread_join(b, K_SECONDS(5));
    printk("join A=%d B=%d\n", ra, rb);
    return 0;
}
