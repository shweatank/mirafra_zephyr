#include <zephyr/kernel.h>
#include <zephyr/sys/atomic.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/util.h>

/* The worker models an event producer. It is a thread, not an ISR. */
static volatile uint32_t bad_count = 1;
static atomic_t good_count = ATOMIC_INIT(1);
K_SEM_DEFINE(snapshot_done, 0, 1);
K_SEM_DEFINE(update_done, 0, 1);

static void worker(void *a, void *b, void *c)
{
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c);
    k_sem_take(&snapshot_done, K_FOREVER);
    if (IS_ENABLED(CONFIG_APP_FIXED)) {
        atomic_inc(&good_count);
    } else {
        bad_count++;
    }
    k_sem_give(&update_done);
}
K_THREAD_DEFINE(worker_id, 1536, worker, NULL, NULL, NULL, 4, 0, 0);

int main(void)
{
    uint32_t pending;
    if (IS_ENABLED(CONFIG_APP_FIXED)) {
        pending = (uint32_t)atomic_set(&good_count, 0);
    } else {
        pending = bad_count; /* Producer runs before the later clear. */
    }
    k_sem_give(&snapshot_done);
    k_sem_take(&update_done, K_FOREVER);
    if (!IS_ENABLED(CONFIG_APP_FIXED)) { bad_count = 0; }
    uint32_t remaining = IS_ENABLED(CONFIG_APP_FIXED) ?
        (uint32_t)atomic_get(&good_count) : bad_count;
    printk("mode=%s pending=%u remaining=%u total=%u expected=2\n",
           IS_ENABLED(CONFIG_APP_FIXED) ? "fixed" : "broken",
           pending, remaining, pending + remaining);
    return 0;
}
