/* SPDX-License-Identifier: Apache-2.0 */
#include "td_policy.h"
#include <errno.h>
/* Frame: A5, length 1..8, payload, XOR(length and payload). Training protocol only. */
int td_parser_feed(struct td_parser *p, uint8_t byte)
{
    if (!p)
        return -EINVAL;
    switch (p->state) {
    case 0:
        if (byte == 0xA5)
            p->state = 1;
        return 0;
    case 1:
        if (byte == 0 || byte > TD_PAYLOAD_MAX) {
            p->state = 0;
            return -EMSGSIZE;
        }
        p->len = byte;
        p->index = 0;
        p->check = byte;
        p->state = 2;
        return 0;
    case 2:
        p->payload[p->index++] = byte;
        p->check ^= byte;
        if (p->index == p->len)
            p->state = 3;
        return 0;
    case 3:
        p->state = 0;
        return byte == p->check ? 1 : -EBADMSG;
    default:
        p->state = 0;
        return -EINVAL;
    }
}
bool td_should_retry(int rc, unsigned int attempt, unsigned int limit)
{
    return attempt < limit && (rc == -EAGAIN || rc == -EIO || rc == -ETIMEDOUT);
}
bool td_heartbeat_fresh(uint32_t now, uint32_t last, uint32_t max_age)
{
    return (uint32_t)(now - last) <= max_age;
} /* Compare within one bounded wrap interval. */
bool td_settings_valid(const struct td_settings *s)
{
    return s && s->period_ms >= 10 && s->period_ms <= 60000 && s->threshold >= 0 &&
           s->threshold <= 255;
}
