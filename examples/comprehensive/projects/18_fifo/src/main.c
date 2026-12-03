#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
struct item { void *reserved; int value; };
K_FIFO_DEFINE(fifo);
static struct item items[3]; /* Lives after main returns. */
int main(void)
{
    for (int i = 0; i < 3; ++i) {
        items[i].value = i + 10;
        k_fifo_put(&fifo, &items[i]);
    }
    for (int i = 0; i < 3; ++i) {
        struct item *p = k_fifo_get(&fifo, K_MSEC(20));
        if (p == NULL) { printk("timeout\n"); return 1; }
        printk("item=%d\n", p->value);
    }
    return 0;
}
