/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/dfu/mcuboot.h>
int main(void)
{
    printk("MCUboot application confirmed=%d\n",boot_is_img_confirmed());
    return 0;
}
