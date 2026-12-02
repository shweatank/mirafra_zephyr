/* SPDX-License-Identifier: Apache-2.0 */
#include "td_policy.h"
#include <errno.h>
#include <zephyr/kernel.h>
static int transaction(void)
{
    static unsigned int attempts;
    return ++attempts < 3 ? -EIO : 0;
} /* Controlled failure injection. */
int main(void)
{
    const unsigned int limit = 3;
    int rc = -EIO;
    for (unsigned int attempt = 1; attempt <= limit; attempt++) {
        rc = transaction();
        printk("attempt=%u rc=%d\n", attempt, rc);
        if (!td_should_retry(rc, attempt, limit))
            break;
        k_msleep(10 * attempt); /* Bound retries and backoff. Real driver must bound each I/O. */
    }
    printk("final rc=%d\n", rc);
    return 0;
}
