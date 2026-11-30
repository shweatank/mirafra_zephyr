#include <zephyr/kernel.h>
#include <zephyr/sys/__assert.h>
#include <zephyr/logging/log.h>
LOG_MODULE_REGISTER(td_debug, LOG_LEVEL_INF);
int main(void)
{
    volatile int measured = 7; /* Volatile only keeps this observation visible. */
    LOG_INF("Set breakpoint before controlled assertion");
    k_sleep(K_SECONDS(2));
    __ASSERT(measured == 8, "intentional lab failure: measured=%d", measured);
    return 0;
}
