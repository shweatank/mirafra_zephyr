/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/atomic.h>
#if defined(CONFIG_PM)
#include <zephyr/pm/policy.h>
#endif
static K_MUTEX_DEFINE(flash_owner);
static atomic_t update_active;
static void begin_update(void)
{
    k_mutex_lock(&flash_owner, K_FOREVER);
    atomic_set(&update_active, 1);
#if defined(CONFIG_PM)
    pm_policy_state_lock_get(PM_STATE_SUSPEND_TO_IDLE, PM_ALL_SUBSTATES);
#endif
}
static void end_update(void)
{
#if defined(CONFIG_PM)
    pm_policy_state_lock_put(PM_STATE_SUSPEND_TO_IDLE, PM_ALL_SUBSTATES);
#endif
    atomic_clear(&update_active);
    k_mutex_unlock(&flash_owner);
}
static void storage_worker(void *a, void *b, void *c)
{
    ARG_UNUSED(a);
    ARG_UNUSED(b);
    ARG_UNUSED(c);
    k_msleep(100);
    printk("storage requests flash owner\n");
    k_mutex_lock(&flash_owner, K_FOREVER);
    printk("storage acquired owner after update\n");
    /* NVS write would go here, under the same owner used by the image writer. */
    k_mutex_unlock(&flash_owner);
}
K_THREAD_DEFINE(store_tid, 1024, storage_worker, NULL, NULL, NULL, 7, 0, 0);
int main(void)
{
    begin_update();
    printk("update active=%ld\n", (long)atomic_get(&update_active));
    k_sleep(K_SECONDS(1)); /* Simulated image staging, not an MCUboot image writer. */
    end_update();
    printk("update released flash and PM lock\n");
    return 0;
}
