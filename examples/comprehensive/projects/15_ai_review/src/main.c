#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <stdint.h>
#include <stddef.h>
#include <errno.h>
/* Format: exactly two bytes, little-endian unsigned sample. */
static int decode(const uint8_t *buf, size_t len, uint16_t *out)
{
    if (!buf || !out || len != 2) { return -EINVAL; }
    *out = (uint16_t)buf[0] | ((uint16_t)buf[1] << 8);
    return 0;
}
int main(void)
{
    uint8_t b[] = {0x34, 0x12}; uint16_t value = 0;
    int rc = decode(b, sizeof(b), &value);
    printk("decode rc=%d value=%u\n", rc, value);
    printk("short rc=%d\n", decode(b, 1, &value));
    return 0;
}
