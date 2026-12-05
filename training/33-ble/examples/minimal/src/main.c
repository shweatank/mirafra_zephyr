/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/bluetooth/bluetooth.h>
static const struct bt_data ad[]={BT_DATA_BYTES(BT_DATA_FLAGS,BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR)};
int main(void)
{
    int rc=bt_enable(NULL);
    if (rc) { return rc; }
    rc=bt_le_adv_start(BT_LE_ADV_CONN_NAME,ad,ARRAY_SIZE(ad),NULL,0);
    printk("advertising rc=%d\n",rc);
    return rc;
}
