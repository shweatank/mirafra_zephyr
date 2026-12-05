/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
struct block {
    void *fifo_reserved;
    uint32_t seq;
    uint8_t payload[16];
};
K_MEM_SLAB_DEFINE(pool, sizeof(struct block), 4, sizeof(void *));
K_FIFO_DEFINE(samples);
static void consumer(void *a, void *b, void *c)
{
    ARG_UNUSED(a);
    ARG_UNUSED(b);
    ARG_UNUSED(c);
    for (int i = 0; i < 12; i++) {
        struct block *p = k_fifo_get(&samples, K_FOREVER);
        __ASSERT(p->seq==(uint32_t)i,"sequence mismatch");
        printk("consume seq=%u\n", p->seq);
        k_mem_slab_free(&pool, p);
    }
}
K_THREAD_DEFINE(consumer_tid, 1024, consumer, NULL, NULL, NULL, 5, 0, 0);
int main(void)
{
    for (uint32_t i = 0; i < 12; i++) {
        struct block *p;
        int rc = k_mem_slab_alloc(&pool, (void **)&p, K_MSEC(100));
        if (rc) {
            printk("allocation rc=%d\n", rc);
            return 0;
        }
        p->seq = i;
        k_fifo_put(&samples, p); /* Ownership passes to consumer. */
    }
    k_thread_join(consumer_tid, K_FOREVER);
    printk("free blocks=%u expected=4\n", k_mem_slab_num_free_get(&pool));
    return 0;
}
