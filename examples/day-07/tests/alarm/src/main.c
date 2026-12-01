/* SPDX-License-Identifier: Apache-2.0 */
#include "td_logic.h"
#include <zephyr/ztest.h>
ZTEST(alarm, test_hysteresis_boundaries)
{
    zassert_false(alarm_next(false, 79999));
    zassert_true(alarm_next(false, 80000));
    zassert_true(alarm_next(true, 75001));
    zassert_false(alarm_next(true, 75000));
}
ZTEST(alarm, test_config_bounds)
{
    struct app_cfg c = td_defaults;
    zassert_true(td_config_valid(&c));
    c.period_ms = 99;
    zassert_false(td_config_valid(&c));
    c = td_defaults;
    c.schema = 2;
    zassert_false(td_config_valid(&c));
}
ZTEST_SUITE(alarm, NULL, NULL, NULL, NULL, NULL);
