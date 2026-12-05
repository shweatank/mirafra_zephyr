#include <zephyr/kernel.h>
#include <string.h>
#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/bluetooth/gatt.h>
#include <zephyr/sys/byteorder.h>
#include <zephyr/sys/printk.h>
static uint8_t value[4];
K_MUTEX_DEFINE(value_lock);
static struct bt_uuid_128 svc = BT_UUID_INIT_128(
    BT_UUID_128_ENCODE(0x12345678,0x1234,0x5678,0x1234,0x56789abcdef0));
static struct bt_uuid_128 chr = BT_UUID_INIT_128(
    BT_UUID_128_ENCODE(0x12345678,0x1234,0x5678,0x1234,0x56789abcdef1));
static ssize_t read_value(struct bt_conn *conn, const struct bt_gatt_attr *attr,
                         void *buf, uint16_t len, uint16_t offset)
{
    uint8_t snapshot[4];
    k_mutex_lock(&value_lock, K_FOREVER);
    memcpy(snapshot, value, sizeof(snapshot));
    k_mutex_unlock(&value_lock);
    return bt_gatt_attr_read(conn, attr, buf, len, offset, snapshot, sizeof(snapshot));
}
static void ccc_changed(const struct bt_gatt_attr *attr, uint16_t v)
{
    ARG_UNUSED(attr); printk("CCC=%u\n", v);
}
BT_GATT_SERVICE_DEFINE(counter_svc,
    BT_GATT_PRIMARY_SERVICE(&svc),
    BT_GATT_CHARACTERISTIC(&chr.uuid, BT_GATT_CHRC_READ | BT_GATT_CHRC_NOTIFY,
                            BT_GATT_PERM_READ, read_value, NULL, value),
    BT_GATT_CCC(ccc_changed, BT_GATT_PERM_READ | BT_GATT_PERM_WRITE));
static const struct bt_data ad[] = {
    BT_DATA_BYTES(BT_DATA_FLAGS, BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR),
};
int main(void)
{
    int rc = bt_enable(NULL);
    if (rc) { printk("Bluetooth init: %d\n", rc); return 0; }
    rc = bt_le_adv_start(BT_LE_ADV_CONN_NAME, ad, ARRAY_SIZE(ad), NULL, 0);
    if (rc) { printk("advertising: %d\n", rc); return 0; }
    uint32_t n = 0;
    while (1) {
        uint8_t snapshot[4];
        sys_put_le32(n++, snapshot);
        k_mutex_lock(&value_lock, K_FOREVER);
        memcpy(value, snapshot, sizeof(value));
        k_mutex_unlock(&value_lock);
        rc = bt_gatt_notify(NULL, &counter_svc.attrs[2], snapshot, sizeof(snapshot));
        if (rc) { printk("notify rc=%d (no subscriber is normal)\n", rc); }
        k_sleep(K_SECONDS(1));
    }
}
