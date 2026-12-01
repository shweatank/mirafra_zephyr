/* SPDX-License-Identifier: Apache-2.0 */
#include "td_logic.h"
#include <assert.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
int main(void)
{
    assert(!alarm_next(false, 79999));
    assert(alarm_next(false, 80000));
    assert(alarm_next(true, 75001));
    assert(!alarm_next(true, 75000));
    assert(!alarm_next(false, INT32_MIN));
    assert(alarm_next(false, INT32_MAX));
    struct app_cfg c = td_defaults, out = {0};
    uint8_t bytes[TD_CONFIG_BYTES];
    assert(td_config_valid(&c));
    c.threshold_mC = -40000;
    c.period_ms = 100;
    assert(td_config_valid(&c));
    td_config_encode(&c, bytes);
    assert(td_config_decode(bytes, sizeof(bytes), &out));
    assert(out.threshold_mC == -40000 && out.period_ms == 100 && out.schema == TD_SCHEMA);
    assert(!td_config_decode(bytes, sizeof(bytes) - 1, &out));
    bytes[0] = 2;
    assert(!td_config_decode(bytes, sizeof(bytes), &out));
    c = td_defaults;
    c.period_ms = 60001;
    assert(!td_config_valid(&c));
    c = td_defaults;
    c.threshold_mC = 125001;
    assert(!td_config_valid(&c));
    assert(!td_config_valid(NULL));
    struct reading r = {.seq = 0x12345678, .temp_mC = -1250};
    uint8_t payload[8];
    const uint8_t expected[] = {0x78, 0x56, 0x34, 0x12, 0x1e, 0xfb, 0xff, 0xff};
    td_reading_encode(&r, payload);
    assert(memcmp(payload, expected, 8) == 0);
    puts("PASS: alarm boundaries, config schema/ranges and signed telemetry "
         "encoding");
    return 0;
}
