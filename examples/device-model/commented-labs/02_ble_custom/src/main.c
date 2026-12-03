#include <zephyr/kernel.h> /* Work items and periodic delay. */
#include <zephyr/bluetooth/bluetooth.h> /* Advertising and startup. */
#include <zephyr/bluetooth/conn.h> /* Connection callbacks. */
#include <zephyr/bluetooth/gatt.h> /* Services, CCC and notifications. */
#include <zephyr/sys/byteorder.h> /* Explicit wire byte order. */
#include <zephyr/sys/atomic.h> /* Shared counter synchronization. */
#include <zephyr/sys/printk.h> /* Diagnostic console. */
#define SVC_BYTES BT_UUID_128_ENCODE(0x8f150001, 0x7a42, 0x4c31, 0x9b51, 0x66778899aabb)
#define VAL_BYTES BT_UUID_128_ENCODE(0x8f150002, 0x7a42, 0x4c31, 0x9b51, 0x66778899aabb)
static struct bt_uuid_128 svc_uuid = BT_UUID_INIT_128(SVC_BYTES); /* Service. */
static struct bt_uuid_128 val_uuid = BT_UUID_INIT_128(VAL_BYTES); /* Counter. */
static atomic_t counter; /* Main writes, the GATT read callback reads. */
static ssize_t read_counter(struct bt_conn *conn,
    const struct bt_gatt_attr *attr, void *buf, uint16_t len,
    uint16_t offset) /* Stack supplies the requested slice. */
{
    uint8_t wire[4]; /* Stable local representation for this read. */
    sys_put_le32((uint32_t)atomic_get(&counter), wire); /* Encode value. */
    return bt_gatt_attr_read(conn, attr, buf, len, offset,
        wire, sizeof(wire)); /* Honor offsets and available length. */
}
static void ccc_changed(const struct bt_gatt_attr *attr, uint16_t value)
{
    ARG_UNUSED(attr); /* No separate per-peer application flag. */
    printk("CCC value=%u\n", value); /* Observe subscription changes. */
}
BT_GATT_SERVICE_DEFINE(td_svc, /* Define the static GATT database. */
    BT_GATT_PRIMARY_SERVICE(&svc_uuid.uuid), /* Attribute index 0. */
    BT_GATT_CHARACTERISTIC(&val_uuid.uuid,
        BT_GATT_CHRC_READ | BT_GATT_CHRC_NOTIFY,
        BT_GATT_PERM_READ, read_counter, NULL, NULL), /* Indices 1,2. */
    BT_GATT_CCC(ccc_changed,
        BT_GATT_PERM_READ | BT_GATT_PERM_WRITE)); /* Index 3. */
static const struct bt_data ad[] = { /* Legacy advertising payload. */
    BT_DATA_BYTES(BT_DATA_FLAGS, BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR),
    BT_DATA_BYTES(BT_DATA_UUID128_ALL, SVC_BYTES), /* Service filter. */
};
static const struct bt_data sd[] = { /* Separate scan response data. */
    BT_DATA(BT_DATA_NAME_COMPLETE, CONFIG_BT_DEVICE_NAME,
        sizeof(CONFIG_BT_DEVICE_NAME) - 1), /* Exclude trailing NUL. */
};
static void adv_work_fn(struct k_work *work) /* Deferred restart. */
{
    ARG_UNUSED(work); /* No work-item-specific payload. */
    int rc = bt_le_adv_start(BT_LE_ADV_CONN, ad, ARRAY_SIZE(ad),
        sd, ARRAY_SIZE(sd)); /* Connectable, no implicit name insertion. */
    if (rc != 0) { printk("advertise %d\n", rc); } /* Diagnose failure. */
}
K_WORK_DEFINE(adv_work, adv_work_fn); /* Schedule outside stack callback. */
static void connected(struct bt_conn *conn, uint8_t err) /* Link result. */
{
    ARG_UNUSED(conn); /* No retained connection reference. */
    printk("connected status=%u\n", err); /* Zero means established. */
}
static void disconnected(struct bt_conn *conn, uint8_t reason)
{
    ARG_UNUSED(conn); /* Reference remains owned by the stack. */
    printk("disconnected reason=%u\n", reason); /* HCI reason code. */
}
static void recycled(void) /* Stack has released a connection object. */
{
    k_work_submit(&adv_work); /* Capacity is available for advertising. */
}
BT_CONN_CB_DEFINE(conn_callbacks) = { /* Register link lifecycle hooks. */
    .connected = connected, .disconnected = disconnected,
    .recycled = recycled, /* Resume after connection resources recycle. */
};
int main(void) /* Application-owned sampling/notification context. */
{
    int rc = bt_enable(NULL); /* Synchronous host initialization. */
    if (rc != 0) { printk("bt_enable %d\n", rc); return 0; } /* Stop. */
    k_work_submit(&adv_work); /* Start discovery after initialization. */
    while (true) { /* Produce a changing value once per second. */
        uint32_t value = (uint32_t)atomic_inc(&counter) + 1; /* Next value. */
        uint8_t wire[4]; /* A portable four-byte notification payload. */
        sys_put_le32(value, wire); /* Little-endian protocol contract. */
        rc = bt_gatt_notify(NULL, &td_svc.attrs[2], wire, sizeof(wire));
        if (rc != 0 && rc != -ENOTCONN) { /* No peer is normal. */
            printk("notify %d\n", rc); /* Surface resource errors. */
        }
        k_sleep(K_SECONDS(1)); /* Let Bluetooth and other threads run. */
    }
}
