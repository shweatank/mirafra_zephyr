/* SPDX-License-Identifier: Apache-2.0 */
#include "td_policy.h"
#include <zephyr/kernel.h>
#include <zephyr/sys/ring_buffer.h>
RING_BUF_DECLARE(rx, 32);
K_SEM_DEFINE(available, 0, 1);
/* One producer and one consumer. No multi-producer or DMA coherence claim. */
static void consume(void *a, void *b, void *c)
{
    ARG_UNUSED(a);
    ARG_UNUSED(b);
    ARG_UNUSED(c);
    struct td_parser parser = {0};
    uint8_t bytes[4];
    for (;;) {
        k_sem_take(&available, K_FOREVER);
        uint32_t n;
        while ((n = ring_buf_get(&rx, bytes, sizeof(bytes))) != 0) {
            for (uint32_t i = 0; i < n; i++) {
                int rc = td_parser_feed(&parser, bytes[i]);
                if (rc == 1)
                    printk("frame length=%u sample=%u\n", parser.len, parser.payload[0]);
                else if (rc < 0)
                    printk("parser rejects rc=%d\n", rc);
            }
        }
    }
}
K_THREAD_DEFINE(consumer_tid, 1536, consume, NULL, NULL, NULL, 5, 0, 0);
int main(void)
{
    const uint8_t frame[] = {0xA5, 2, 42, 7, 0x02 ^ 0x2A ^ 0x07};
    for (size_t i=0;i<sizeof(frame);) {
        uint32_t chunk=MIN((size_t)(i%2+1),sizeof(frame)-i);
        uint32_t n=ring_buf_put(&rx,&frame[i],chunk);
        if (n != chunk) {
            printk("RX overflow: reset/resync policy required\n");
            break;
        }
        i+=n;
        k_sem_give(&available);
        k_msleep(1);
    }
    return 0;
}
