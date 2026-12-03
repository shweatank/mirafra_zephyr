#include<zephyr/kernel.h>
#include<zephyr/device.h>
#include<zephyr/drivers/gpio.h>

static const struct gpio_dt_spec led=GPIO_DT_SPEC_GET(DT_ALIAS(led0),gpios);
//static const struct gpio_dt_spec sw=GPIO_DT_SPEC_GET(DT_ALIAS(sw0),gpios);

int main()
{
	gpio_pin_configure_dt(&led,GPIO_OUTPUT_INACTIVE);
	//gpio_pin_configure_dt(&sw,GPIO_INPUT);

	int prev=0;

	while(1)
	{
		gpio_pin_toggle_dt(&led);
		k_msleep(1000);

	}
}



