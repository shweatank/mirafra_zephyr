/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/devicetree.h>
int main(void) { printk("DT value=%d\n", DT_PROP(DT_NODELABEL(training_value), initial_value)); return 0; }
