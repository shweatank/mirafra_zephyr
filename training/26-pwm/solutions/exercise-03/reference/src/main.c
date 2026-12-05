/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/drivers/pwm.h>
#include <errno.h>
static const struct pwm_dt_spec led=PWM_DT_SPEC_GET(DT_ALIAS(pwm_led0));
int main(void)
{
    if (!pwm_is_ready_dt(&led)) { return -ENODEV; }
    int rc=0;
    for (int step=0;step<=20;++step) {
        uint32_t pulse_us=(step<=10 ? step : 20-step)*100U;
        rc=pwm_set_dt(&led,PWM_MSEC(1),PWM_USEC(pulse_us));
        if (rc) { return rc; }
        printk("pulse_us=%u\n",pulse_us);
        k_msleep(50);
    }
    printk("fade complete rc=%d\n",rc);
    return rc;
}
