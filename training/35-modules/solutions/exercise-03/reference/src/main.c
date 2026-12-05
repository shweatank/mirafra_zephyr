/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <td_policy.h>
int main(void) { printk("module alarm=%d\n", td_alarm_high(31000,30000)); return 0; }
