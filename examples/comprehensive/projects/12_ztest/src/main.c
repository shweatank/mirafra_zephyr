#include <zephyr/ztest.h>
#include "alarm.h"
ZTEST(alarm, test_below) { zassert_false(alarm_high(29999)); }
ZTEST(alarm, test_at_limit) { zassert_true(alarm_high(30000)); }
ZTEST(alarm, test_above) { zassert_true(alarm_high(30001)); }
ZTEST_SUITE(alarm, NULL, NULL, NULL, NULL, NULL);
