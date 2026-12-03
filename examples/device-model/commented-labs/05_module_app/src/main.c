#include <zephyr/sys/printk.h> /* Console output. */
#include <td_utils.h> /* Header exported by the module. */
int main(void) /* Minimal module consumer. */
{
    int32_t cc = td_mc_to_cc(25340); /* 25.340 C becomes 2534 centidegrees. */
    printk("centidegrees=%d\n", cc); /* Expect 2534. */
    return 0; /* No worker needed for this library test. */
}
