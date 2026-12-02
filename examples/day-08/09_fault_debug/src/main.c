/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
__attribute__((noinline)) static void fault_site(void)
{
    k_panic();
} /* Deliberate fatal path, no undefined C pointer access. */
int main(void)
{
    printk("Day8 fault lab: attach GDB and break at fault_site\n");
    if (IS_ENABLED(CONFIG_TD_INJECT_FATAL)) {
        k_msleep(100);
        fault_site();
    } else
        printk("fatal injection disabled; use fatal.conf for the experiment\n");
    return 0;
}
