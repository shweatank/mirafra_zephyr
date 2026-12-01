/* SPDX-License-Identifier: Apache-2.0 */
#include "td_logic.h"
#include <limits.h>
const struct app_cfg td_defaults = {TD_SCHEMA, 80000, 1000};
static void put32(uint32_t v, uint8_t *p)
{
    for (unsigned int i = 0; i < 4; i++) {
        p[i] = (uint8_t)(v >> (8u * i));
    }
}
static uint32_t get32(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}
static int32_t signed32(uint32_t v)
{
    return v <= INT32_MAX ? (int32_t)v : -1 - (int32_t)(UINT32_MAX - v);
}
bool alarm_next(bool active, int32_t t) { return active ? t > 75000 : t >= 80000; }
bool td_config_valid(const struct app_cfg *c)
{
    return c && c->schema == TD_SCHEMA && c->threshold_mC >= -40000 && c->threshold_mC <= 125000 &&
           c->period_ms >= 100 && c->period_ms <= 60000;
}
void td_config_encode(const struct app_cfg *c, uint8_t out[TD_CONFIG_BYTES])
{
    put32(c->schema, out);
    put32((uint32_t)c->threshold_mC, out + 4);
    put32(c->period_ms, out + 8);
}
bool td_config_decode(const uint8_t *in, size_t len, struct app_cfg *c)
{
    if (!in || !c || len != TD_CONFIG_BYTES)
        return false;
    struct app_cfg tmp = {get32(in), signed32(get32(in + 4)), get32(in + 8)};
    if (!td_config_valid(&tmp))
        return false;
    *c = tmp;
    return true;
}
void td_reading_encode(const struct reading *r, uint8_t out[8])
{
    put32(r->seq, out);
    put32((uint32_t)r->temp_mC, out + 4);
}
