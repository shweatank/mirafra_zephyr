/* SPDX-License-Identifier: Apache-2.0 */
#include "td_logic.h"
#include <errno.h>
#include <string.h>
#include <zephyr/kernel.h>
#include <zephyr/net/mqtt.h>
#include <zephyr/net/net_if.h>
#include <zephyr/net/net_mgmt.h>
#include <zephyr/net/socket.h>
#include <zephyr/net/tls_credentials.h>
static const unsigned char ca_certificate[] =
#include "ca_certificate.inc"
    ;
static struct mqtt_client client;
static struct sockaddr_storage broker;
static uint8_t rx_buffer[512], tx_buffer[512];
static sec_tag_t tags[] = {42};
static bool connected;
static void mqtt_event(struct mqtt_client *c, const struct mqtt_evt *e)
{
    ARG_UNUSED(c);
    if (e->type == MQTT_EVT_CONNACK) {
        connected = (e->result == 0);
        printk("CONNACK %d\n", e->result);
    }
    if (e->type == MQTT_EVT_DISCONNECT) {
        connected = false;
        printk("MQTT disconnected %d\n", e->result);
    }
}
int main(void)
{
    /* Network provisioning, route/DNS and a valid RTC clock must be ready first.
     */
    if (!net_if_get_default()) {
        printk("no network interface configured\n");
        return 0;
    }
    int rc = 0;
    if (!net_if_is_up(net_if_get_default()))
        rc = net_mgmt_event_wait_on_iface(net_if_get_default(), NET_EVENT_IF_UP, NULL, NULL, NULL,
                                          K_SECONDS(30));
    if (rc && !net_if_is_up(net_if_get_default())) {
        printk("interface not up %d\n", rc);
        return 0;
    }
    struct zsock_addrinfo hints = {.ai_family = AF_INET, .ai_socktype = SOCK_STREAM}, *res = NULL;
    rc = zsock_getaddrinfo(CONFIG_TD_MQTT_HOST, "8883", &hints, &res);
    if (rc) {
        printk("broker DNS failed %d; check network provisioning\n", rc);
        return 0;
    }
    memcpy(&broker, res->ai_addr, MIN(res->ai_addrlen, sizeof(broker)));
    zsock_freeaddrinfo(res);
    rc = tls_credential_add(tags[0], TLS_CREDENTIAL_CA_CERTIFICATE, ca_certificate,
                            sizeof(ca_certificate));
    if (rc) {
        printk("CA registration %d\n", rc);
        return 0;
    }
    mqtt_client_init(&client);
    client.broker = &broker;
    client.evt_cb = mqtt_event;
    client.client_id.utf8 = (uint8_t *)"techdhaba-day7";
    client.client_id.size = strlen("techdhaba-day7");
    client.protocol_version = MQTT_VERSION_3_1_1;
    client.rx_buf = rx_buffer;
    client.rx_buf_size = sizeof(rx_buffer);
    client.tx_buf = tx_buffer;
    client.tx_buf_size = sizeof(tx_buffer);
    client.transport.type = MQTT_TRANSPORT_SECURE;
    client.transport.tls.config.peer_verify = TLS_PEER_VERIFY_REQUIRED;
    client.transport.tls.config.sec_tag_list = tags;
    client.transport.tls.config.sec_tag_count = ARRAY_SIZE(tags);
    client.transport.tls.config.hostname = CONFIG_TD_MQTT_HOST;
    rc = mqtt_connect(&client);
    if (rc) {
        printk("mqtt_connect %d\n", rc);
        return 0;
    }
    struct zsock_pollfd fd = {.fd = client.transport.tls.sock, .events = ZSOCK_POLLIN};
    int64_t start = k_uptime_get(), last = 0;
    struct reading r = {.temp_mC = 25000};
    for (;;) {
        rc = zsock_poll(&fd, 1, 100);
        if (rc < 0 || (fd.revents & (ZSOCK_POLLERR | ZSOCK_POLLHUP | ZSOCK_POLLNVAL)))
            break;
        if ((fd.revents & ZSOCK_POLLIN) && mqtt_input(&client) < 0)
            break;
        rc = mqtt_live(&client);
        if (rc < 0 && rc != -EAGAIN)
            break;
        if (!connected && k_uptime_get() - start > 10000) {
            printk("CONNACK timeout\n");
            break;
        }
        if (connected && k_uptime_get() - last >= 5000) {
            uint8_t payload[8];
            r.seq++;
            td_reading_encode(&r, payload);
            struct mqtt_publish_param p = {0};
            p.message.topic.topic.utf8 = (uint8_t *)"techdhaba/day7/temperature";
            p.message.topic.topic.size = strlen("techdhaba/day7/temperature");
            p.message.topic.qos = MQTT_QOS_0_AT_MOST_ONCE;
            p.message.payload.data = payload;
            p.message.payload.len = sizeof(payload);
            rc = mqtt_publish(&client, &p);
            if (rc)
                break;
            printk("SYNTHETIC telemetry published seq=%u\n", r.seq);
            last = k_uptime_get();
        }
    }
    mqtt_abort(&client);
    printk("MQTT stopped; reconnect/backoff is a product policy\n");
    return 0;
}
