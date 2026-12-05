#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
K_MEM_SLAB_DEFINE(pool, 32, 2, 4);
int main(void)
{
    void *a = NULL, *b = NULL, *extra = NULL;
    int ra = k_mem_slab_alloc(&pool, &a, K_NO_WAIT);
    int rb = k_mem_slab_alloc(&pool, &b, K_NO_WAIT);
    int re = k_mem_slab_alloc(&pool, &extra, K_NO_WAIT);
    printk("alloc=%d,%d exhausted=%d\n", ra, rb, re);
    if (ra == 0) {
        k_mem_slab_free(&pool,a); a=NULL;
        int again=k_mem_slab_alloc(&pool,&a,K_NO_WAIT);
        printk("reallocate=%d\n",again);
        if (!again) { k_mem_slab_free(&pool,a); a=NULL; }
    }
    if (rb == 0) { k_mem_slab_free(&pool, b); }
    if (re == 0) { k_mem_slab_free(&pool, extra); }
    void *heap = k_malloc(64);
    printk("heap_ok=%d\n", heap != NULL);
    k_free(heap); /* Free once; NULL is accepted. */
    return 0;
}
