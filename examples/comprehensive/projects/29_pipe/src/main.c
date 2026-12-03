#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <string.h>
K_PIPE_DEFINE(stream, 16, 4);
int main(void)
{
    const uint8_t tx[] = {1,2,3,4};
    uint8_t rx[4] = {0};
    int n = k_pipe_write(&stream, tx, sizeof(tx), K_NO_WAIT);
    if (n < 0) { printk("write=%d\n", n); return 1; }
    int m = k_pipe_read(&stream, rx, sizeof(rx), K_NO_WAIT);
    printk("write=%d read=%d match=%d\n", n, m, m == 4 && !memcmp(tx, rx, 4));
    return m == 4 ? 0 : 1;
}
