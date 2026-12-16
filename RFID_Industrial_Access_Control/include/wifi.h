#ifndef CUSTOM_WIFI_H
#define CUSTOM_WIFI_H

#include <stdint.h>
#include <stddef.h>

int wifi_send_command(const char *cmd,
                      const char *expected,
                      uint32_t timeout_ms);

int wifi_init(void);

int wifi_connect(const char *ssid,
                 const char *password);

int wifi_get_ip(void);

int wifi_tcp_connect(const char *ip,
                     uint16_t port);

int wifi_tcp_send(const uint8_t *data,
                  size_t len);

int wifi_tcp_receive(uint8_t *buffer,
                     size_t capacity,
                     uint32_t timeout_ms);

int wifi_tcp_close(void);

int wifi_recover(const char *ssid,
                 const char *password);

#endif
