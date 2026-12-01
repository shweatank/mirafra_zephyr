/* SPDX-License-Identifier: Apache-2.0 */
#include <errno.h>
#include <zephyr/drivers/sensor.h>
#include <zephyr/kernel.h>
static const struct device *temp = DEVICE_DT_GET(DT_ALIAS(temp_sensor));
static int read_temp_mC(int32_t *out)
{
    struct sensor_value v;
    int rc = sensor_sample_fetch(temp);
    if (!rc)
        rc = sensor_channel_get(temp, SENSOR_CHAN_AMBIENT_TEMP, &v);
    if (!rc)
        *out = (int32_t)sensor_value_to_milli(&v);
    return rc;
}
int main(void)
{
    if (!device_is_ready(temp)) {
        printk("temp device not ready\n");
        return 0;
    }
    for (;;) {
        int32_t t;
        int rc = read_temp_mC(&t);
        if (!rc)
            printk("temperature=%d milli-C\n", t);
        else
            printk("read failed %d\n", rc);
        k_sleep(K_SECONDS(1));
    }
}
