/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include "td_policy.h"
int main(void) { printk("alarm=%d\n", td_alarm(31000)); return 0; }
