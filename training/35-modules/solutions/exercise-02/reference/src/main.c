/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <td_policy.h>
int main(void) { printk("module alarm=%d\n", td_alarm_high(31000,CONFIG_TD_POLICY_THRESHOLD)); return 0; }
