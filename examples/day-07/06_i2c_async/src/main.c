/* SPDX-License-Identifier: Apache-2.0 */
#include <errno.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/kernel.h>
static const struct i2c_dt_spec temp_bus = I2C_DT_SPEC_GET(DT_NODELABEL(p3t1755));

#include <zephyr/sys/atomic.h>
K_SEM_DEFINE(done, 0, 1);
static atomic_t transfer_rc;
/* All descriptors and buffers outlive submission and callback. One transfer at
 * a time. */
static uint8_t reg = 0, raw[2];
static struct i2c_msg msgs[] = {
    {.buf = &reg, .len = 1, .flags = I2C_MSG_WRITE},
    {.buf = raw, .len = 2, .flags = I2C_MSG_READ | I2C_MSG_RESTART | I2C_MSG_STOP}};
static void completed(const struct device *dev, int rc, void *user)
{
    ARG_UNUSED(dev);
    ARG_UNUSED(user);
    atomic_set(&transfer_rc, rc);
    k_sem_give(&done);
}
int main(void)
{
    if (!i2c_is_ready_dt(&temp_bus)) {
        printk("I2C not ready\n");
        return 0;
    }
    int rc = i2c_transfer_cb_dt(&temp_bus, msgs, ARRAY_SIZE(msgs), completed, NULL);
    if (rc) {
        printk("submission failed %d (driver may lack async support)\n", rc);
        return 0;
    }
    if (k_sem_take(&done, K_MSEC(100))) {
        printk("deadline missed; buffer still owned by driver; waiting for "
               "completion\n");
        k_sem_take(&done, K_FOREVER); /* Do not reuse on timeout. Recovery is driver-specific. */
    }
    rc = (int)atomic_get(&transfer_rc);
    printk("completion rc=%d\n", rc);
    if (!rc)
        printk("raw=%02x %02x\n", raw[0], raw[1]);
    return 0;
}
