#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
struct item { void *reserved; int value; };
K_FIFO_DEFINE(fifo);
K_LIFO_DEFINE(lifo);
static struct item reverse_items[3];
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
    for (int i=0;i<3;++i) { reverse_items[i].value=10+i; k_lifo_put(&lifo,&reverse_items[i]); }
    for (int i=0;i<3;++i) { struct item *p=k_lifo_get(&lifo,K_NO_WAIT); if (!p) { return 1; } printk("lifo=%d\n",p->value); }
    return 0;
}
