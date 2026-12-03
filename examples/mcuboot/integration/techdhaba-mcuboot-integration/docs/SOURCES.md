# Official references and pinning

Source APIs/configuration were checked against Zephyr v4.2.0 source and documentation while creating this repository. Browsing latest docs alone does not establish 4.2 compatibility.

- https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/subsys/dfu/img_util/flash_img.c
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/subsys/dfu/Kconfig
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/subsys/mgmt/mcumgr/transport/Kconfig.shell
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/share/sysbuild/images/bootloader/Kconfig
- https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr
- https://docs.zephyrproject.org/4.2.0/doxygen/html/group__flash__img__api.html
- https://docs.zephyrproject.org/latest/develop/getting_started/index.html
- https://docs.mcuboot.com/design.html
- https://docs.mcuboot.com/imgtool.html
- https://github.com/apache/mynewt-mcumgr-cli

Use MCUboot revision resolved by Zephyr v4.2.0 west.yml, not an unrelated latest MCUboot checkout. Revalidate the resolved bootloader configuration, algorithms and security policy on upgrade.
