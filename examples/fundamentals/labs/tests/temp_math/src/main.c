#include <zephyr/ztest.h>
#include <stdint.h>
static int32_t raw_to_mc(int16_t raw)
{
    return (int32_t)raw * 1000 / 128;
}
ZTEST(temp_math, test_positive) { zassert_equal(raw_to_mc(3200), 25000); }
ZTEST(temp_math, test_negative) { zassert_equal(raw_to_mc(-3200), -25000); }
ZTEST(temp_math, test_zero) { zassert_equal(raw_to_mc(0), 0); }
ZTEST_SUITE(temp_math, NULL, NULL, NULL, NULL, NULL);
