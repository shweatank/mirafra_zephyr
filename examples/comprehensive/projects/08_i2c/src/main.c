#include <zephyr/kernel.h>
#include <zephyr/drivers/i2c.h>
#include <zephyr/sys/printk.h>
static const struct i2c_dt_spec sensor = I2C_DT_SPEC_GET(DT_ALIAS(tempsensor));
int main(void)
{
    if (!i2c_is_ready_dt(&sensor)) { printk("I2C unavailable\n"); return 0; }
    while (1) {
        uint8_t bytes[2];
        int rc = i2c_burst_read_dt(&sensor, 0x00, bytes, sizeof(bytes));
        if (rc) { printk("read failed: %d\n", rc); }
        else {
            int raw = ((int)bytes[0] << 4) | (bytes[1] >> 4);
            if (raw & 0x800) { raw -= 4096; } /* Sign extend 12 bits. */
            printk("temperature=%d mC\n", raw * 625 / 10);
        }
        k_sleep(K_SECONDS(1));
    }
}
