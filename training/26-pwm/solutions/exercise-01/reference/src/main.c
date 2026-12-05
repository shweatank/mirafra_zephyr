/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/drivers/pwm.h>
#include <errno.h>
static const struct pwm_dt_spec led=PWM_DT_SPEC_GET(DT_ALIAS(pwm_led0));
int main(void)
{
    if (!pwm_is_ready_dt(&led)) { return -ENODEV; }
    int rc=pwm_set_dt(&led, PWM_MSEC(1), PWM_USEC(250));
    printk("period_us=1000 pulse_us=250 rc=%d\n",rc);
    return rc;
}
