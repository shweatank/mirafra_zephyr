#include <zephyr/kernel.h>
#include <zephyr/dfu/mcuboot.h>
#include <zephyr/sys/printk.h>
int main(void)
{
    printk("TechDhaba image build: %s %s\n", __DATE__, __TIME__);
    /* Minimal teaching self-check; replace with actual health checks. */
    k_sleep(K_SECONDS(3));
    int rc = boot_write_img_confirmed();
    printk("confirm rc=%d\n", rc);
    return 0;
}
