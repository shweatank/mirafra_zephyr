/* SPDX-License-Identifier: Apache-2.0 */
#include <errno.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/kernel.h>
static const struct i2c_dt_spec temp_bus = I2C_DT_SPEC_GET(DT_NODELABEL(p3t1755));

int main(void)
{
    if (!i2c_is_ready_dt(&temp_bus)) {
        printk("I2C not ready\n");
        return 0;
    }
    uint8_t reg = 0, raw[2];
    int rc = i2c_write_read_dt(&temp_bus, &reg, 1, raw, sizeof(raw));
    if (!rc)
        printk("register 0x00 raw=%02x %02x (decode per datasheet)\n", raw[0], raw[1]);
    else
        printk("I2C failed %d\n", rc);
    return 0;
}
