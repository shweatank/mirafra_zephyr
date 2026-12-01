/* SPDX-License-Identifier: Apache-2.0 */
#ifndef TD_LOGIC_H
#define TD_LOGIC_H
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#define TD_SCHEMA 1u
#define TD_CONFIG_BYTES 12u
struct app_cfg {
    uint32_t schema;
    int32_t threshold_mC;
    uint32_t period_ms;
};
struct reading {
    uint32_t seq;
    int32_t temp_mC;
};
bool alarm_next(bool was_active, int32_t temp_mC);
bool td_config_valid(const struct app_cfg *cfg);
void td_config_encode(const struct app_cfg *cfg, uint8_t out[TD_CONFIG_BYTES]);
bool td_config_decode(const uint8_t *in, size_t len, struct app_cfg *cfg);
void td_reading_encode(const struct reading *r, uint8_t out[8]);
extern const struct app_cfg td_defaults;
#endif
