/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
K_SEM_DEFINE(tokens, 0, 1);
int main(void)
{
    k_sem_give(&tokens);
    k_sem_give(&tokens);
    int first=k_sem_take(&tokens, K_NO_WAIT);
    int second=k_sem_take(&tokens, K_NO_WAIT);
    printk("first=%d second=%d available=%u\n", first, second, k_sem_count_get(&tokens));
    return 0;
}
