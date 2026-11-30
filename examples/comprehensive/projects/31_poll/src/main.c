#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
K_SEM_DEFINE(signal, 0, 1);
int main(void)
{
    struct k_poll_event event = K_POLL_EVENT_INITIALIZER(K_POLL_TYPE_SEM_AVAILABLE,
                                                        K_POLL_MODE_NOTIFY_ONLY, &signal);
    k_sem_give(&signal);
    int rc = k_poll(&event, 1, K_MSEC(100));
    if (rc) { printk("poll=%d\n", rc); return 1; }
    rc = k_sem_take(&signal, K_NO_WAIT); /* Poll did not consume it. */
    printk("take after poll=%d\n", rc);
    return rc ? 1 : 0;
}
