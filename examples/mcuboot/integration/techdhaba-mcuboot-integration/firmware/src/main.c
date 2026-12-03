/* SPDX-License-Identifier: Apache-2.0 */
#include <errno.h>                      /* Negative errno values. */
#include <zephyr/kernel.h>              /* Kernel timing and sleep. */
#include <zephyr/dfu/mcuboot.h>         /* Test, confirm, and state APIs. */
#include <zephyr/shell/shell.h>          /* Interactive lab commands. */
#include <zephyr/sys/reboot.h>           /* Software reset. */
#include <zephyr/sys/printk.h>           /* Startup messages. */
#ifdef CONFIG_BT
#include <zephyr/bluetooth/bluetooth.h>  /* Controller and advertising. */
#include <zephyr/bluetooth/conn.h>       /* Connection lifecycle. */
/* SMP service UUID: 8d53dc1d-1db7-4cd3-868b-8a527460aa84, little endian. */
static const struct bt_data ad[] = {
    BT_DATA_BYTES(BT_DATA_FLAGS, BT_LE_AD_GENERAL | BT_LE_AD_NO_BREDR),
    BT_DATA_BYTES(BT_DATA_UUID128_ALL,
                  0x84,0xaa,0x60,0x74,0x52,0x8a,0x8b,0x86,
                  0xd3,0x4c,0xb7,0x1d,0x1d,0xdc,0x53,0x8d),
};
static const struct bt_data sd[] = {
    BT_DATA(BT_DATA_NAME_COMPLETE, CONFIG_BT_DEVICE_NAME,
            sizeof(CONFIG_BT_DEVICE_NAME) - 1),
};
/* Restart connectable advertising after a connection object is recycled. */
static void advertise_again(struct k_work *work)
{
    ARG_UNUSED(work);
    int err = bt_le_adv_start(BT_LE_ADV_CONN_FAST_1,
                             ad, ARRAY_SIZE(ad), sd, ARRAY_SIZE(sd));
    if (err != 0 && err != -EALREADY) { printk("advertising restart=%d\n", err); }
}
K_WORK_DEFINE(advertise_work, advertise_again);
static void recycled(void) { k_work_submit(&advertise_work); }
BT_CONN_CB_DEFINE(lab_connections) = { .recycled = recycled };
#endif
#ifdef CONFIG_LAB_SETTINGS
int lab_settings_init(void);             /* Implemented in persistent.c. */
#endif
static int status_cmd(const struct shell *sh, size_t argc, char **argv)
{
    ARG_UNUSED(argc); ARG_UNUSED(argv);
    shell_print(sh, "%s confirmed=%d next_action=%d", CONFIG_LAB_LABEL,
                boot_is_img_confirmed(), mcuboot_swap_type());
    return 0;
}
static int confirm_cmd(const struct shell *sh, size_t argc, char **argv)
{
    ARG_UNUSED(argc); ARG_UNUSED(argv);
    /* Deliberate human acceptance; run after examining health and settings. */
    int rc = boot_write_img_confirmed();
    shell_print(sh, "confirm=%d", rc);
    return rc;
}
static int reset_cmd(const struct shell *sh, size_t argc, char **argv)
{
    ARG_UNUSED(argc); ARG_UNUSED(argv);
    shell_print(sh, "reset");
    k_sleep(K_MSEC(100));                /* Let UART output drain. */
    sys_reboot(SYS_REBOOT_COLD);
    return 0;
}
SHELL_STATIC_SUBCMD_SET_CREATE(lab_sub,
    SHELL_CMD(status, NULL, "Read confirmation and next action", status_cmd),
    SHELL_CMD(confirm, NULL, "Accept current image after checks", confirm_cmd),
    SHELL_CMD(reset, NULL, "Reset; an unconfirmed trial reverts", reset_cmd),
    SHELL_SUBCMD_SET_END);
SHELL_CMD_REGISTER(lab, &lab_sub, "MCUboot experiments", NULL);
int main(void)
{
    int rc = 0;
    printk("TechDhaba %s starting\n", CONFIG_LAB_LABEL);
#ifdef CONFIG_LAB_SETTINGS
    rc = lab_settings_init();            /* Restore configuration before accepting image. */
    if (rc != 0) { printk("settings startup failed=%d\n", rc); return rc; }
#endif
#ifdef CONFIG_BT
    rc = bt_enable(NULL);                /* Synchronous controller initialization. */
    if (rc != 0) { printk("BT initialization failed=%d\n", rc); return rc; }
    rc = bt_le_adv_start(BT_LE_ADV_CONN_FAST_1, ad, ARRAY_SIZE(ad), sd, ARRAY_SIZE(sd));
    if (rc != 0) { printk("advertising failed=%d\n", rc); return rc; }
#endif
    if (IS_ENABLED(CONFIG_LAB_FAIL_TRIAL) && !boot_is_img_confirmed()) {
        k_sleep(K_SECONDS(8));           /* Time to observe the trial banner. */
        printk("Rejecting trial without confirmation\n");
        sys_reboot(SYS_REBOOT_COLD);     /* MCUboot reverts on next boot. */
    }
    if (IS_ENABLED(CONFIG_LAB_AUTO_CONFIRM) && !boot_is_img_confirmed()) {
        rc = boot_write_img_confirmed(); /* Baseline-only teaching policy. */
        printk("startup confirmation=%d\n", rc);
    }
    /* App2 defaults to MANUAL confirmation. Idle does not imply healthy. */
    while (1) { k_sleep(K_SECONDS(1)); }
    return 0;
}
