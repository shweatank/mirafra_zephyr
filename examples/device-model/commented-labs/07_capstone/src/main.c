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

#include <zephyr/zbus/zbus.h> /* Decoupled sensor contract. */
#include <zephyr/settings/settings.h> /* Durable configuration. */
#include <string.h> /* Exact key matching. */
struct telemetry { uint32_t seq; }; /* Small internal message. */
K_MSGQ_DEFINE(telemetry_q, sizeof(struct telemetry), 8, 4); /* Copies. */
K_MSGQ_DEFINE(config_q, sizeof(uint32_t), 4, 4); /* Accepted RAM requests. */
K_SEM_DEFINE(bt_ready, 0, 1); /* Prevent worker startup before init. */
static atomic_t drops; /* Increment when the bridge cannot enqueue. */
static uint32_t period_ms = 1000; /* Main thread owns active period. */
static void bridge(const struct zbus_channel *chan) /* Inline callback. */
{
    const struct telemetry *m = zbus_chan_const_msg(chan); /* Locked. */
    if (k_msgq_put(&telemetry_q, m, K_NO_WAIT) != 0) { /* Copy now. */
        atomic_inc(&drops); /* Explicit drop-new policy under overload. */
    }
}
ZBUS_LISTENER_DEFINE(bridge_listener, bridge); /* No Bluetooth calls. */
ZBUS_CHAN_DEFINE(telemetry_chan, struct telemetry, NULL, NULL,
    ZBUS_OBSERVERS(bridge_listener), ZBUS_MSG_INIT(.seq = 0));
static int config_set(const char *key, size_t len,
    settings_read_cb read_cb, void *arg) /* Restore persisted period. */
{
    if (strcmp(key, "period") != 0) { return -ENOENT; } /* Namespace. */
    uint8_t wire[4]; /* Same schema as the standalone settings lab. */
    if (len != sizeof(wire)) { return -EINVAL; } /* Exact schema size. */
    int n = read_cb(arg, wire, sizeof(wire)); /* Read complete record. */
    if (n < 0) { return n; } /* Preserve backend errors. */
    if (n != sizeof(wire)) { return -EIO; } /* Reject short data. */
    uint32_t p = sys_get_le32(wire); /* Decode stable little endian. */
    if (p < 100 || p > 60000) { return -EINVAL; } /* Product bounds. */
    period_ms = p; /* Workers have not started yet. */
    return 0; /* Valid configuration restored. */
}
SETTINGS_STATIC_HANDLER_DEFINE(cap_cfg, "td", NULL, config_set, NULL, NULL);
#define PERIOD_BYTES BT_UUID_128_ENCODE(0x8f150003, 0x7a42, 0x4c31, 0x9b51, 0x66778899aabb)
static struct bt_uuid_128 period_uuid = BT_UUID_INIT_128(PERIOD_BYTES);
static ssize_t write_period(struct bt_conn *conn,
    const struct bt_gatt_attr *attr, const void *buf, uint16_t len,
    uint16_t offset, uint8_t flags) /* Called in Bluetooth context. */
{
    ARG_UNUSED(conn); ARG_UNUSED(attr); /* No retained references. */
    if (offset != 0) { return BT_GATT_ERR(BT_ATT_ERR_INVALID_OFFSET); }
    if (len != 4) { return BT_GATT_ERR(BT_ATT_ERR_INVALID_ATTRIBUTE_LEN); }
    if (flags & BT_GATT_WRITE_FLAG_PREPARE) { /* No queued writes. */
        return BT_GATT_ERR(BT_ATT_ERR_NOT_SUPPORTED);
    }
    uint32_t p = sys_get_le32(buf); /* Four-byte little-endian period. */
    if (p < 100 || p > 60000) { /* Reject unreasonable sampling rates. */
        return BT_GATT_ERR(BT_ATT_ERR_VALUE_NOT_ALLOWED);
    }
    if (k_msgq_put(&config_q, &p, K_NO_WAIT) != 0) { /* Bounded accept. */
        return BT_GATT_ERR(BT_ATT_ERR_INSUFFICIENT_RESOURCES);
    }
    return len; /* Accepted in RAM. Persistence happens later in main. */
}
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
        BT_GATT_PERM_READ | BT_GATT_PERM_WRITE), /* Index 3. */
    BT_GATT_CHARACTERISTIC(&period_uuid.uuid, BT_GATT_CHRC_WRITE,
        BT_GATT_PERM_WRITE_ENCRYPT, NULL, write_period, NULL));
/* Period writes require encryption. L2 still lacks MITM protection. */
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

static void ble_sender(void *a, void *b, void *c) /* Application worker. */
{
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c); /* No parameters. */
    k_sem_take(&bt_ready, K_FOREVER); /* Init and settings load gate. */
    struct telemetry m; /* Worker-owned copy from the bridge. */
    while (true) { /* Drain queued sensor publications. */
        k_msgq_get(&telemetry_q, &m, K_FOREVER); /* Wait outside zbus. */
        uint8_t wire[4]; /* BLE wire representation. */
        sys_put_le32(m.seq, wire); /* Stable little-endian payload. */
        int rc = bt_gatt_notify(NULL, &td_svc.attrs[2], wire, sizeof(wire));
        if (rc != 0 && rc != -ENOTCONN) { printk("notify %d\n", rc); }
    }
}
K_THREAD_DEFINE(sender_id, 2048, ble_sender, NULL, NULL, NULL, 5, 0, 0);
int main(void) /* Owns configuration commits and sensor publication. */
{
    int rc = settings_subsys_init(); /* One backend owner. */
    if (rc != 0) { printk("settings init %d\n", rc); return 0; }
    rc = bt_enable(NULL); /* Register Bluetooth settings before load. */
    if (rc != 0) { printk("Bluetooth %d\n", rc); return 0; }
    rc = settings_load(); /* Restore app period and Bluetooth bonds. */
    if (rc != 0) { printk("settings load %d\n", rc); return 0; }
    printk("restored period=%u\n", period_ms); /* Verify after reboot. */
    k_sem_give(&bt_ready); /* The sender may now use Bluetooth. */
    k_work_submit(&adv_work); /* Discovery starts after state restore. */
    while (true) { /* Config requests share the producer context. */
        uint32_t requested; /* Copy from Bluetooth write callback. */
        rc = k_msgq_get(&config_q, &requested, K_MSEC(period_ms));
        if (rc == 0) { /* A validated configuration request arrived. */
            uint8_t wire[4]; /* Encode durable schema. */
            sys_put_le32(requested, wire); /* Stable storage bytes. */
            rc = settings_save_one("td/period", wire, sizeof(wire));
            if (rc == 0) { period_ms = requested; } /* Commit then apply. */
            printk("config save=%d active=%u\n", rc, period_ms);
        } else { /* Sampling timeout expired without a config request. */
            struct telemetry m = { /* Generated sample sequence. */
                .seq = (uint32_t)atomic_inc(&counter) + 1,
            };
            rc = zbus_chan_pub(&telemetry_chan, &m, K_MSEC(20));
            printk("seq=%u publish=%d drops=%ld\n", m.seq, rc,
                (long)atomic_get(&drops)); /* Expose overload. */
        }
    }
}
