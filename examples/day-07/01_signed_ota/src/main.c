/* SPDX-License-Identifier: Apache-2.0 */
#include <errno.h>
#include <stdbool.h>
#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/bluetooth/conn.h>
#include <zephyr/dfu/mcuboot.h>
#include <zephyr/kernel.h>
#include <zephyr/mgmt/mcumgr/transport/smp_bt.h>
#include <zephyr/sys/reboot.h>
static struct k_work adv_work;
static const struct bt_data ad[] = {
    BT_DATA_BYTES(BT_DATA_FLAGS, BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR),
    BT_DATA_BYTES(BT_DATA_UUID128_ALL, SMP_BT_SVC_UUID_VAL)};
static const struct bt_data sd[] = {
    BT_DATA(BT_DATA_NAME_COMPLETE, CONFIG_BT_DEVICE_NAME, sizeof(CONFIG_BT_DEVICE_NAME) - 1)};
static void advertise(struct k_work *w)
{
    ARG_UNUSED(w);
    int rc = bt_le_adv_start(BT_LE_ADV_CONN_FAST_1, ad, ARRAY_SIZE(ad), sd, ARRAY_SIZE(sd));
    printk("SMP advertising rc=%d\n", rc);
}
static void recycled(void) { k_work_submit(&adv_work); }
BT_CONN_CB_DEFINE(conn_cb) = {.recycled = recycled};
static int confirm_after_health(bool healthy)
{
    if (!healthy)
        return -EAGAIN;
    return boot_is_img_confirmed() ? 0 : boot_write_img_confirmed();
}
int main(void)
{
    k_work_init(&adv_work, advertise);
    int rc = bt_enable(NULL);
    printk("Day7 boot: confirmed=%d Bluetooth rc=%d\n", boot_is_img_confirmed(), rc);
    bool healthy = (rc == 0);
    if (healthy)
        k_work_submit(&adv_work);
    /* Bounded local gate. Extend with required sensor/NVS checks in a product. */
    k_sleep(K_SECONDS(5));
    if (IS_ENABLED(CONFIG_TD_FAIL_HEALTH))
        healthy = false;
    rc = confirm_after_health(healthy);
    printk("health=%d confirmation rc=%d\n", healthy, rc);
    if (!healthy) {
        /* A reset is required for the next boot to perform revert in test/swap
         * mode. */
        k_sleep(K_SECONDS(3));
        sys_reboot(SYS_REBOOT_COLD);
    }
    return 0;
}
