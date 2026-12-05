# TechDhaba — Custom STM32F407 UART Driver for Zephyr

**USART2 · PA2 TX / PA3 RX · Zephyr v4.2.0 · STM32F4 Discovery**

Created for Prashant Soni's TechDhaba training.

This is a complete, out-of-tree **register-level UART driver** with its own
Devicetree compatible, binding, Kconfig, device API, interrupt handler, buffering
and samples. Its UART code reads/writes the STM32F407's `SR`, `DR`, `BRR`, `CR1`,
`CR2` and `CR3` directly. It does not call `HAL_UART_*`, `LL_USART_*` or Zephyr's
`uart_*` transfer functions.

Zephyr still supplies the kernel, device initialization, IRQ connection, STM32
clock/reset controllers and pinctrl. Those shared platform drivers may use STM32
LL/HAL internally; they are not reimplemented by this module.

Both full applications build for `stm32f4_disco`. The actual portable register
core passes **14 native Ztest cases**. No physical board was connected for this
work. Read [VALIDATION.md](VALIDATION.md) for the exact scope and saved evidence.

## Features

- Fixed **8N1, oversampling 16**, default 115200 baud.
- Baud divider computed from the actual APB peripheral clock, with error checks.
- Direct MMIO transmit; TX mutex prevents calls from interleaving messages.
- Finite TX timeout covering lock wait, TXE waits and final TC wait.
- Interrupt-driven receive into a per-instance bounded queue.
- SR-then-DR receive/error clearing; separate hardware and software loss counters.
- Explicit full-queue policy: discard the newest good byte and count it.
- Custom kernel API: `td_uart_write`, `td_uart_read`, `td_uart_get_info`,
  `td_uart_get_stats`.
- Interactive command demo and a separate binary loopback lab.
- Reusable Zephyr module: no changes to the Zephyr source tree.

## Read in this order

| File | Purpose |
| --- | --- |
| [docs/SETUP_AND_WIRING.md](docs/SETUP_AND_WIRING.md) | Host tools, wiring, build, flash and terminal commands. |
| [include/techdhaba/td_uart.h](include/techdhaba/td_uart.h) | Public custom API and precise return-value contracts. |
| [drivers/td_uart_stm32f407.c](drivers/td_uart_stm32f407.c) | Device registration, init, ISR, RX queue, TX lock and deadlines. |
| [drivers/td_uart_hw.c](drivers/td_uart_hw.c) | The production baud/register-access core. |
| [drivers/td_uart_hw.h](drivers/td_uart_hw.h) | F407 register offsets, bit definitions and core interface. |
| [dts/bindings/serial/techdhaba,stm32f407-uart.yaml](dts/bindings/serial/techdhaba,stm32f407-uart.yaml) | Custom Devicetree binding. |
| [samples/echo/boards/stm32f4_disco.overlay](samples/echo/boards/stm32f4_disco.overlay) | Exclusive USART2 ownership and pin setup. |
| [docs/DRIVER_WALKTHROUGH.md](docs/DRIVER_WALKTHROUGH.md) | Register and API explanations, line by line through each operation. |
| [docs/LABS_AND_DEBUGGING.md](docs/LABS_AND_DEBUGGING.md) | Seven practical experiments and debugging steps. |
| [tests/core/src/main.c](tests/core/src/main.c) | Register-behavior tests using a small modeled peripheral. |

## Build and flash

From an initialized **Zephyr v4.2.0 west workspace root**, with its pinned modules
and an Arm-capable Zephyr SDK installed:

```sh
export TD_UART="$PWD/mirafra_zephyr/examples/custom-drivers/stm32f407_uart"
west build -p always -b stm32f4_disco "$TD_UART/samples/echo" -d build/td-uart
west flash -d build/td-uart
```

For an extracted standalone ZIP, set `TD_UART` to the absolute extracted module
directory instead. Samples add that module automatically using
`ZEPHYR_EXTRA_MODULES`; no `west.yml` edit is needed.

Use a **3.3 V USB-TTL adapter**: its RX to PA2, its TX to PA3, and common ground.
Open 115200 baud, 8N1, no hardware flow control. Send `HELP`, `PING`, `INFO`,
`STATS`, or `ECHO hello`, followed by a newline. See the wiring guide before
connecting hardware; ST-Link VCP is not assumed to be wired to these pins.

## Minimal API example

```c
#include <techdhaba/td_uart.h>

const struct device *dev = DEVICE_DT_GET(DT_ALIAS(td_uart));
if (!device_is_ready(dev)) {
    return -ENODEV;
}
const uint8_t text[] = "Hello from our driver\r\n";
size_t sent;
int rc = td_uart_write(dev, text, sizeof(text) - 1, 100, &sent);
/* On error, sent bytes may already be in hardware/on the wire. */
if (rc) {
    return rc;
}
uint8_t byte;
rc = td_uart_read(dev, &byte, K_MSEC(1000));
/* byte is unchanged if no byte arrived before the timeout. */
```

These calls are kernel APIs, without userspace syscall marshalling. The device
must use this custom API; do not pass it to `uart_poll_out()` or use it as a
Zephyr UART console.

## Scope

The UART engine is deliberately small and inspectable: synchronous polled TX,
interrupt RX, static baud/8N1 and a stable peripheral clock. DMA, generic UART
subsystem compatibility, runtime baud changes, low-power transitions and hardware
flow control are not implemented. PM is disabled by Kconfig. See the walkthrough
for the additional ownership and synchronization those extensions would need.

Code is licensed Apache-2.0; see [LICENSE](LICENSE).
