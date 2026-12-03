#include <zephyr/kernel.h>
int main(void)
{
    while (1) {
        k_busy_wait(1000); /* Fixed synthetic active interval. */
        k_sleep(K_SECONDS(2)); /* Idle policy/device state determines actual power. */
    }
}
