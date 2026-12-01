/* SPDX-License-Identifier: Apache-2.0 */
#include "td_ble.h"
#include <errno.h>
#include <zephyr/kernel.h>
#if defined(CONFIG_BT)
#include <zephyr/bluetooth/bluetooth.h>
#include <zephyr/bluetooth/conn.h>
#include <zephyr/bluetooth/gatt.h>
#define TD_SVC_VAL BT_UUID_128_ENCODE(0x78d70001, 0x3940, 0x4fd4, 0x9b46, 0x7b6e3250a111)
#define TD_DATA_VAL BT_UUID_128_ENCODE(0x78d70002, 0x3940, 0x4fd4, 0x9b46, 0x7b6e3250a111)
static struct bt_uuid_128 svc_uuid = BT_UUID_INIT_128(TD_SVC_VAL);
static struct bt_uuid_128 data_uuid = BT_UUID_INIT_128(TD_DATA_VAL);
static void ccc_changed(const struct bt_gatt_attr *attr, uint16_t value)
{
    ARG_UNUSED(attr);
    printk("telemetry CCC=%u\n", value);
}
BT_GATT_SERVICE_DEFINE(td_service, BT_GATT_PRIMARY_SERVICE(&svc_uuid),
                       BT_GATT_CHARACTERISTIC(&data_uuid.uuid, BT_GATT_CHRC_NOTIFY,
                                              BT_GATT_PERM_NONE, NULL, NULL, NULL),
                       BT_GATT_CCC(ccc_changed,
                                   BT_GATT_PERM_READ_ENCRYPT | BT_GATT_PERM_WRITE_ENCRYPT));
static struct k_work adv_work;
static const struct bt_data ad[] = {
    BT_DATA_BYTES(BT_DATA_FLAGS, BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR),
    BT_DATA_BYTES(BT_DATA_UUID128_ALL, TD_SVC_VAL)};
static const struct bt_data sd[] = {
    BT_DATA(BT_DATA_NAME_COMPLETE, CONFIG_BT_DEVICE_NAME, sizeof(CONFIG_BT_DEVICE_NAME) - 1)};
static void advertise(struct k_work *work)
{
    ARG_UNUSED(work);
    int rc = bt_le_adv_start(BT_LE_ADV_CONN_FAST_1, ad, ARRAY_SIZE(ad), sd, ARRAY_SIZE(sd));
    if (rc)
        printk("advertise failed %d\n", rc);
}
static void connected(struct bt_conn *conn, uint8_t err)
{
    if (!err) {
        int rc = bt_conn_set_security(conn, BT_SECURITY_L2);
        if (rc)
            printk("security request %d\n", rc);
    }
}
static void recycled(void) { k_work_submit(&adv_work); }
BT_CONN_CB_DEFINE(td_conn_cb) = {.connected = connected, .recycled = recycled};
struct notify_ctx {
    const struct reading *reading;
    int rc;
};
static void notify_one(struct bt_conn *conn, void *user)
{
    struct notify_ctx *ctx = user;
    const struct bt_gatt_attr *value_attr = &td_service.attrs[2];
    if (bt_conn_get_security(conn) < BT_SECURITY_L2 ||
        !bt_gatt_is_subscribed(conn, value_attr, BT_GATT_CCC_NOTIFY))
        return;
    uint8_t payload[8];
    td_reading_encode(ctx->reading, payload);
    /* bt_gatt_notify copies the payload before returning. */
    ctx->rc = bt_gatt_notify(conn, value_attr, payload, sizeof(payload));
}
int td_ble_start(void)
{
    k_work_init(&adv_work, advertise);
    int rc = bt_enable(NULL);
    if (!rc)
        k_work_submit(&adv_work);
    return rc;
}
int td_ble_publish(const struct reading *r)
{
    struct notify_ctx ctx = {.reading = r, .rc = -EAGAIN};
    /* foreach holds a connection reference while invoking the callback. */
    bt_conn_foreach(BT_CONN_TYPE_LE, notify_one, &ctx);
    return ctx.rc;
}
#else
int td_ble_start(void) { return 0; }
int td_ble_publish(const struct reading *r)
{
    ARG_UNUSED(r);
    return 0;
}
#endif
