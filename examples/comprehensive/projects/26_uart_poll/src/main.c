#include <zephyr/kernel.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/sys/printk.h>
static const struct device *console = DEVICE_DT_GET(DT_CHOSEN(zephyr_console));
int main(void)
{
    if (!device_is_ready(console)) { return 1; }
    const char text[] = "TechDhaba UART polling\r\n";
    for (size_t i = 0; i < sizeof(text)-1; ++i) { uart_poll_out(console, text[i]); }
    return 0;
}
