/* SPDX-License-Identifier: Apache-2.0 */
#ifndef TD_POLICY_H
#define TD_POLICY_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#define TD_PAYLOAD_MAX 8u
struct td_parser {
    uint8_t state, len, index, check, payload[TD_PAYLOAD_MAX];
};
int td_parser_feed(struct td_parser *p, uint8_t byte);
bool td_should_retry(int rc, unsigned int attempt, unsigned int limit);
bool td_heartbeat_fresh(uint32_t now, uint32_t last, uint32_t max_age);
struct td_settings {
    uint32_t period_ms;
    int32_t threshold;
};
bool td_settings_valid(const struct td_settings *settings);
#endif
