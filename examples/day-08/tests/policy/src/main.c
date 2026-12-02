/* SPDX-License-Identifier: Apache-2.0 */
#include "td_policy.h"
#include <errno.h>
#include <zephyr/ztest.h>
ZTEST(policy, test_fragmented_frame)
{
    struct td_parser p = {0};
    uint8_t f[] = {0xA5, 2, 42, 7, 0x02 ^ 0x2A ^ 0x07};
    for (unsigned int i = 0; i < sizeof(f); i++)
        zassert_equal(td_parser_feed(&p, f[i]), i == sizeof(f) - 1 ? 1 : 0);
    zassert_equal(p.payload[0], 42);
}
ZTEST(policy, test_bad_check)
{
    struct td_parser p = {0};
    uint8_t f[] = {0xA5, 1, 42, 0};
    int rc = 0;
    for (unsigned int i = 0; i < sizeof(f); i++)
        rc = td_parser_feed(&p, f[i]);
    zassert_equal(rc, -EBADMSG);
}
ZTEST(policy, test_oversize)
{
    struct td_parser p = {0};
    td_parser_feed(&p, 0xA5);
    zassert_equal(td_parser_feed(&p, 9), -EMSGSIZE);
    zassert_equal(p.state, 0);
}
ZTEST(policy, test_retry_limit)
{
    zassert_true(td_should_retry(-EIO, 1, 3));
    zassert_false(td_should_retry(-EIO, 3, 3));
    zassert_false(td_should_retry(-EINVAL, 1, 3));
    zassert_false(td_should_retry(0, 1, 3));
}
ZTEST(policy, test_heartbeat_wrap)
{
    zassert_true(td_heartbeat_fresh(10, UINT32_MAX - 9, 20));
    zassert_false(td_heartbeat_fresh(10, UINT32_MAX - 9, 19));
}
ZTEST(policy, test_config_rejects)
{
    struct td_settings c = {10, 255};
    zassert_true(td_settings_valid(&c));
    c.period_ms = 9;
    zassert_false(td_settings_valid(&c));
    zassert_false(td_settings_valid(NULL));
}
ZTEST_SUITE(policy, NULL, NULL, NULL, NULL, NULL);
