# Validation record

Recorded **2 December 2026**. Source baseline: **Zephyr v4.2.0**, commit
`413b789deb391d3a37d06b463288a5fe765ee57e`, with its pinned CMSIS/CMSIS_6/STM32
modules. Host: Linux x86-64. Arm compiler: **GNU Arm Embedded GCC 14.2.1**,
`ZEPHYR_TOOLCHAIN_VARIANT=cross-compile`, using Zephyr's minimal libc.

## Completed

| Check | Actual result |
| --- | --- |
| Interactive application | Full `stm32f4_disco` build and final ELF/HEX/BIN link passed. |
| Binary loopback application | Full `stm32f4_disco` build and final ELF/HEX/BIN link passed. |
| Native production-core tests | 14 passed, 0 failed, 0 skipped; direct Ztest executable returned 0. |
| Compiler diagnostics | No compiler warnings/errors found in the final build logs. |
| Driver source ownership | Compile database includes the custom wrapper/core and excludes stock `drivers/serial/uart_stm32.c`. |
| Python script | Syntax checked. Hardware exchanges were not executed. |
| Documentation/package | Local links and source/archive integrity checked. |

The interactive image uses **26,412 bytes flash** and **5,824 bytes RAM** in
the reported linker regions; the loopback image uses **22,932 bytes flash**
and **5,824 bytes RAM**. These values describe this compiler/configuration and
do not promise the same footprint under another SDK or optimization setting.

The build environment used a standalone Arm cross compiler. For a normal
development installation the setup guide uses the release's requested
**Zephyr SDK 0.17.2** instead. The SDK route itself was not run here.

Evidence:

- [validation/build-summary.json](validation/build-summary.json)
- [validation/native-ztest.txt](validation/native-ztest.txt)

## What the 14 native tests cover

The tests compile the actual `drivers/td_uart_hw.c` production code. A small IO
backend models status/data side effects and records register-access order.

1. 42 MHz / 115200 baud calculation.
2. 16 MHz / 9600 baud rounding.
3. Divider-error rejection with caller-output preservation.
4. Invalid baud/clock/PPM/output arguments.
5. Oversampling/divider limits and large-value arithmetic.
6. Disabling the UART before BRR writes and enabling it after configuration.
7. Invalid startup arguments without hardware access.
8. TX not ready: no DR write and no receive DR read.
9. TXE and TC as separate conditions.
10. SR-before-DR receive order and consuming a byte once.
11. ORE while preserving the existing RDR byte.
12. PE, FE and NF corruption classification/clearing.
13. Error status without a receive byte.
14. No-event output preservation and avoiding unnecessary DR reads.

The model is an executable training model, not a cycle-accurate STM32 emulator.
It does not independently prove the reference-manual behavior it models.

## Not executed

No physical STM32F407 board, USB-TTL adapter or ST-Link probe was attached.
Flashing, actual PA2/PA3 signaling, IRQ latency, hardware overrun recovery,
wrapper RX-queue/timeout behavior on the MCU, binary loopback and the Python
serial smoke test remain physical-board checks. GDB procedures are supplied
but no probe debugging session was performed.

The native tests cover the portable register core. They do not execute the
STM32 wrapper's MMIO backend, actual NVIC, clock/reset/pinctrl or physical bus.
No real baud/voltage/timing/power measurement is claimed. No Twister report is
claimed; recorded results came from the directly executed native Ztest binary.

The loopback result of 0 / eight completed rounds and the command responses in
the setup guide are expected outcomes for learners to verify on hardware.

## Reproduce

Follow [docs/SETUP_AND_WIRING.md](docs/SETUP_AND_WIRING.md). The standard Arm
SDK build is `west build -p always -b stm32f4_disco .../samples/echo`; select
`samples/loopback` for the binary test. The sample configuration explicitly
selects minimal libc. For a separately installed GNU Arm cross compiler use:

```sh
export ZEPHYR_TOOLCHAIN_VARIANT=cross-compile
export CROSS_COMPILE=/absolute/toolchain/bin/arm-none-eabi-
west build -p always -b stm32f4_disco "$TD_UART/samples/echo" -d build/td-uart
```

Use the release-pinned module revisions and retain the generated config, DTS,
map and exact ELF when collecting board evidence.
