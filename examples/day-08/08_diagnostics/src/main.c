/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>
#if defined(CONFIG_THREAD_ANALYZER)
#include <zephyr/debug/thread_analyzer.h>
#endif
LOG_MODULE_REGISTER(day8_diag, LOG_LEVEL_INF);
static void worker(void *a, void *b, void *c)
{
    ARG_UNUSED(a);
    ARG_UNUSED(b);
    ARG_UNUSED(c);
    for (int i = 0; i < 3; i++) {
        LOG_INF("work item %d", i);
        k_msleep(10);
    }
}
K_THREAD_DEFINE(worker_tid, 1536, worker, NULL, NULL, NULL, 5, 0, 0);
int main(void)
{
    k_thread_name_set(worker_tid, "td_worker");
    k_thread_join(worker_tid, K_FOREVER);
    size_t unused = 0;
    int rc = k_thread_stack_space_get(worker_tid, &unused);
    LOG_INF("stack inspection rc=%d unused=%u", rc, (unsigned int)unused);
#if defined(CONFIG_THREAD_ANALYZER)
    thread_analyzer_print(0);
#endif
    LOG_INF("Preserve ELF, map, config and logs for this build");
    return 0;
}
