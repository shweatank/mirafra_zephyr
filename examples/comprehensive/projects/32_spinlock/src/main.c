#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
static struct k_spinlock lock;
static uint32_t shared;
int main(void)
{
    k_spinlock_key_t key = k_spin_lock(&lock);
    shared++;
    uint32_t snapshot = shared;
    k_spin_unlock(&lock, key);
    printk("snapshot=%u\n", snapshot); /* Output after unlocking. */
    return 0;
}
