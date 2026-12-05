/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
__attribute__((noinline)) static int policy_input(int reading)
{
    return reading>=30000;
}
int main(void)
{
    int reading=31000;
    int alarm=policy_input(reading);
    printk("reading=%d alarm=%d\n",reading,alarm);
    return 0;
}
