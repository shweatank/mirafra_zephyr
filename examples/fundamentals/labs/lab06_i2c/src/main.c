#include <errno.h>
#include <zephyr/kernel.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/sys/byteorder.h>
#include <zephyr/sys/printk.h>

static const struct i2c_dt_spec temp =
    I2C_DT_SPEC_GET(DT_NODELABEL(tmp117));

int main(void)
{
    if (!i2c_is_ready_dt(&temp)) {
        printk("I2C controller is unavailable\n");
        return -ENODEV;
    }
    for (;;) {
        uint8_t bytes[2];
        int rc = i2c_burst_read_dt(&temp, 0x00, bytes, sizeof(bytes));
        if (rc == 0) {
            int16_t raw = (int16_t)sys_get_be16(bytes);
            int32_t milli_c = (int32_t)raw * 1000 / 128;
            printk("temperature_mC=%d\n", milli_c);
        } else {
            printk("I2C read failed: %d. Check wiring/address/power.\n", rc);
        }
        k_msleep(1000);
    }
    return 0;
}
