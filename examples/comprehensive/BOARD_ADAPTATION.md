# Board adaptation: keep target assumptions explicit

## QEMU and native simulation
qemu_cortex_m3 remains the teaching target for portable kernel examples. This task actually tested native_sim/native/64 with host GCC. These are different architectures and execution environments; native success does not certify QEMU timing or a Cortex-M MPU/fault path.

## STM32F407 Discovery
The v4.2.0 board target is stm32f4_disco. Start with hello_world and led0 from its DTS. Inspect clocks, pinctrl, chosen console and interrupt routing before UART/I2C/I2S work. Verify ST-LINK/runner support with west flash --context and west debug --context. The MCU does not supply a BLE controller merely because CONFIG_BT is enabled: external controller transport and its wiring/configuration are separate integration work. Do not copy nRF flash slots or storage offsets.

## FRDM-RW612
The pinned board.yml defines frdm_rw612 with SoC rw612. The pinned board guide documents J10 console at 115200/8N1 and J-Link as its default runner setup. Check your actual probe firmware and USB port.
Wireless support requires the module blobs documented by the pinned board:
```sh
west blobs fetch hal_nxp
west build -p always -b frdm_rw612 "$ZEPHYR_BASE/samples/hello_world" -d build/rw_hello
west build -p always -b frdm_rw612 "$ZEPHYR_BASE/samples/net/wifi/shell" -d build/rw_wifi
```
The guide documents monolithic BLE/Wi-Fi blobs linked into the image. Confirm its selected configuration and current licensing requirements. Console availability does not prove radio firmware or network readiness. MCUboot/TF-M memory layout and signing vary with the chosen upstream/vendor configuration.

## Hardware checklist per application
Record exact board revision, DTS pins, voltage/pullups, controller driver, enabled clocks, probe/runner, console, flash partition ranges and external device datasheet. Confirm real errors with instrumented evidence. Avoid copying any optional RTC jumper change: the RW612 guide notes its RTC sub-second wiring change affects Ethernet; read the hardware guide before altering it.

Primary pinned sources:
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/doc/index.rst
https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0/boards/st/stm32f4_disco
