/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/dfu/mcuboot.h>
int main(void)
{
    /* Real products replace this synthetic check with mandatory health criteria. */
    bool healthy=true;
    printk("health=%d confirmed_before=%d\n",healthy,boot_is_img_confirmed());
    if (!healthy) { return -1; }
    int rc=boot_write_img_confirmed();
    printk("confirmation_rc=%d\n",rc);
    return rc;
}
