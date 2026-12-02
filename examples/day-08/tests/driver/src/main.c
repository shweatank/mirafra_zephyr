/* SPDX-License-Identifier: Apache-2.0 */
#include "td_reg.h"
#include "td_reg_emul.h"
#include <errno.h>
#include <zephyr/pm/device.h>
#include <zephyr/ztest.h>
static const struct device *dev = DEVICE_DT_GET(DT_NODELABEL(td_reg0));
static const struct device *other = DEVICE_DT_GET(DT_NODELABEL(td_reg1));
static const struct emul *emul = EMUL_DT_GET(DT_NODELABEL(td_reg0));
ZTEST(driver, test_ready)
{
    zassert_true(device_is_ready(dev));
    zassert_true(device_is_ready(other));
}
ZTEST(driver, test_value)
{
    uint8_t v;
    td_emul_set_sample(emul, 123);
    zassert_ok(td_reg_read(dev, &v));
    zassert_equal(v, 123);
}
ZTEST(driver, test_two_instances)
{
    uint8_t a, b;
    td_emul_set_sample(emul, 99);
    zassert_ok(td_reg_read(dev, &a));
    zassert_ok(td_reg_read(other, &b));
    zassert_equal(a, 99);
    zassert_equal(b, 17);
}
ZTEST(driver, test_null_output) { zassert_equal(td_reg_read(dev, NULL), -EINVAL); }
ZTEST(driver, test_error_preserves_output)
{
    uint8_t v = 0xCC;
    td_emul_fail_next(emul, -EIO);
    zassert_equal(td_reg_read(dev, &v), -EIO);
    zassert_equal(v, 0xCC);
    zassert_ok(td_reg_read(dev, &v));
}
ZTEST(driver, test_pm_balanced_after_error)
{
    uint8_t v;
    enum pm_device_state state;
    td_emul_fail_next(emul, -EIO);
    zassert_equal(td_reg_read(dev, &v), -EIO);
    zassert_ok(pm_device_state_get(dev, &state));
    zassert_equal(state, PM_DEVICE_STATE_SUSPENDED);
}
ZTEST_SUITE(driver, NULL, NULL, NULL, NULL, NULL);
