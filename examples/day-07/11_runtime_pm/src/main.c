/* SPDX-License-Identifier: Apache-2.0 */
#include <errno.h>
#include <zephyr/device.h>
#include <zephyr/kernel.h>
#include <zephyr/pm/device.h>
#include <zephyr/pm/device_runtime.h>
static int pm_action(const struct device *dev, enum pm_device_action action)
{
    ARG_UNUSED(dev);
    switch (action) {
    case PM_DEVICE_ACTION_RESUME:
        printk("virtual device RESUME\n");
        return 0;
    case PM_DEVICE_ACTION_SUSPEND:
        printk("virtual device SUSPEND\n");
        return 0;
    default:
        return -ENOTSUP;
    }
}
static int td_init(const struct device *dev)
{
    ARG_UNUSED(dev);
    return 0;
}
PM_DEVICE_DEFINE(td_pm, pm_action);
DEVICE_DEFINE(td_pm, "TD_PM", td_init, PM_DEVICE_GET(td_pm), NULL, NULL, POST_KERNEL, 80, NULL);
static int perform_bus_transaction(const struct device *dev)
{
    ARG_UNUSED(dev);
    k_msleep(10);
    return 0;
} /* Simulated operation, no actual power gating. */
static int do_io(const struct device *dev)
{
    int rc = pm_device_runtime_get(dev);
    if (rc < 0)
        return rc;
    int io_rc = perform_bus_transaction(dev);
    int put_rc = pm_device_runtime_put(dev);
    return io_rc < 0 ? io_rc : put_rc;
}
int main(void)
{
    const struct device *dev = DEVICE_GET(td_pm);
    int rc = pm_device_runtime_enable(dev);
    if (rc) {
        printk("PM enable %d\n", rc);
        return 0;
    }
    for (int i = 0; i < 3; i++) {
        rc = do_io(dev);
        printk("I/O rc=%d\n", rc);
        k_sleep(K_SECONDS(1));
    }
    return 0;
}
