/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/drivers/i2c.h>
#include <errno.h>
static const struct i2c_dt_spec bus=I2C_DT_SPEC_GET(DT_NODELABEL(td_tmp102));
int main(void)
{
    if (!i2c_is_ready_dt(&bus)) { return -ENODEV; }
    for (int sample=0; sample<8; ++sample) {
        uint8_t reg=0x00, raw[2]={0};
        int rc=-EIO;
        for (int attempt=0; attempt<3; ++attempt) {
            rc=i2c_write_read_dt(&bus, &reg, 1, raw, sizeof(raw));
            if (!rc) { break; }
            k_msleep(20);
        }
        if (rc) { printk("sample=%d I2C error=%d valid=0\n", sample, rc); }
        else {
            /* TMP102 normal 12-bit mode. Datasheet: 0.0625 C per count. */
            int16_t signed_raw=(int16_t)(((uint16_t)raw[0]<<8) | raw[1]);
            int milli_c=((int32_t)signed_raw * 1000) / 256;
            printk("sample=%d milli_c=%d valid=1\n", sample, milli_c);
        }
        k_msleep(100);
    }
    return 0;
}
