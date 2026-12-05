/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include "td_policy.h"
#include "td_units.h"
int main(void) { int value=td_c_to_milli(31); printk("milli_c=%d alarm=%d\n", value, td_alarm(value)); return 0; }
