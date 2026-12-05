#include <zephyr/kernel.h>
#include <zephyr/sys/ring_buffer.h>
#include <zephyr/sys/printk.h>
#include <string.h>
RING_BUF_DECLARE(ring, 8);
int main(void)
{
    const uint8_t tx[] = {1,2,3,4,5,6,7,8,9,10};
    uint8_t rx[10] = {0};
    uint32_t written = ring_buf_put(&ring, tx, sizeof(tx));
    uint32_t read = ring_buf_get(&ring, rx, sizeof(rx));
    printk("written=%u read=%u match=%d\n", written, read,
           read == written && memcmp(tx, rx, read) == 0);
    uint32_t remaining=(uint32_t)sizeof(tx)-written;
    uint32_t retried=ring_buf_put(&ring,tx+written,remaining);
    uint32_t extra=ring_buf_get(&ring,rx+read,sizeof(rx)-read);
    printk("retried=%u total=%u full_match=%d\n",retried,read+extra,
           read+extra==sizeof(tx) && !memcmp(tx,rx,sizeof(tx)));
    return 0;
}
