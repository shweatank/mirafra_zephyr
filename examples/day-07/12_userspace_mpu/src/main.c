/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/app_memory/app_memdomain.h>
#include <zephyr/kernel.h>
static uint8_t shared[64] __aligned(64);
K_MEM_PARTITION_DEFINE(shared_part, shared, sizeof(shared), K_MEM_PARTITION_P_RW_U_RW);
static volatile uint8_t forbidden[64] __aligned(64);
static struct k_mem_domain user_domain;
static struct k_thread user_thread;
K_THREAD_STACK_DEFINE(user_stack, 2048);
K_SEM_DEFINE(done, 0, 1);
static void user_entry(void *a, void *b, void *c)
{
    ARG_UNUSED(a);
    ARG_UNUSED(b);
    ARG_UNUSED(c);
    shared[0] = 0x5a; /* Allowed domain access. */
    if (IS_ENABLED(CONFIG_TD_INJECT_MPU_FAULT))
        forbidden[0] = 1; /* Expected fatal fault. */
    k_sem_give(&done);
}
int main(void)
{
    struct k_mem_partition *parts[] = {&shared_part};
    int rc = k_mem_domain_init(&user_domain, ARRAY_SIZE(parts), parts);
    if (rc) {
        printk("domain init failed %d\n", rc);
        return 0;
    }
    k_tid_t tid = k_thread_create(&user_thread, user_stack, K_THREAD_STACK_SIZEOF(user_stack),
                                  user_entry, NULL, NULL, NULL, 5, K_USER, K_FOREVER);
    k_mem_domain_add_thread(&user_domain, tid);
    k_object_access_grant(&done, tid); /* Memory access does not grant kernel-object permission. */
    k_thread_start(tid);
    if (k_sem_take(&done, K_SECONDS(2)) == 0)
        printk("allowed access passed, shared=%02x\n", shared[0]);
    else
        printk("user thread did not finish (fault log is the evidence)\n");
    return 0;
}
