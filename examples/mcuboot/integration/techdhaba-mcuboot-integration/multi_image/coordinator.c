/* SPDX-License-Identifier: Apache-2.0 */
/* Integration module for an EXISTING, correctly partitioned two-image platform. */
#include <errno.h>
#include <zephyr/dfu/mcuboot.h>
#if CONFIG_UPDATEABLE_IMAGE_NUMBER < 2
#error "Configure a genuine multi-image platform before using this module"
#endif
/* A platform reset/power loss can interrupt between these operations.
 * This API deliberately does not reset and does not claim transactional atomicity.
 */
int td_stage_pair(bool staged_0_valid, bool staged_1_valid)
{
    if (!staged_0_valid || !staged_1_valid) { return -EINVAL; }
    /* Caller's preflight includes complete authenticated compatible candidates.
     * Bootloader signed dependencies remain the final compatibility authority. */
    if (mcuboot_swap_type_multi(0) != BOOT_SWAP_TYPE_NONE ||
        mcuboot_swap_type_multi(1) != BOOT_SWAP_TYPE_NONE) { return -EBUSY; }
    int rc = boot_request_upgrade_multi(0, BOOT_UPGRADE_TEST);
    if (rc != 0) { return rc; }
    rc = boot_request_upgrade_multi(1, BOOT_UPGRADE_TEST);
    if (rc != 0) {
        /* PARTIAL STATE: do not reboot; require platform recovery reconciliation. */
        return -EINPROGRESS;
    }
    return 0;                           /* Caller coordinates reset across components. */
}
int td_accept_pair(bool component_0_healthy, bool component_1_healthy)
{
    if (!component_0_healthy || !component_1_healthy) { return -EAGAIN; }
    int rc = boot_write_img_confirmed_multi(0);
    if (rc != 0) { return rc; }
    rc = boot_write_img_confirmed_multi(1);
    return rc == 0 ? 0 : -EINPROGRESS;  /* Partial confirmation also needs recovery. */
}
