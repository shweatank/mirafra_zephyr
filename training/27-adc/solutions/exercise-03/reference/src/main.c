/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/drivers/adc.h>
static const struct adc_dt_spec input=ADC_DT_SPEC_GET(DT_PATH(zephyr_user));
int main(void)
{
    if (!adc_is_ready_dt(&input)) { return -1; }
    int rc=adc_channel_setup_dt(&input);
    if (rc) { return rc; }
    int16_t raw=0;
    struct adc_sequence seq={.buffer=&raw,.buffer_size=sizeof(raw)};
    rc=adc_sequence_init_dt(&input,&seq);
    if (rc) { return rc; }
    int32_t total=0;
    for (int i=0;i<8;++i) {
        rc=adc_read_dt(&input,&seq);
        if (rc) { return rc; }
        total+=raw;
    }
    int32_t mv=total/8;
    rc=adc_raw_to_millivolts_dt(&input,&mv);
    printk("raw_average=%d mv=%d conversion_rc=%d\n",(int)(total/8),(int)mv,rc);
    return 0;
}
