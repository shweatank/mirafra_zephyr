# Understand the custom driver

## What is custom here?

The application does not manipulate peripheral registers. It calls the custom
`td_uart_*` API. Zephyr resolves the Devicetree device and initializes the driver.
The driver owns USART2 and its interrupt. Its hardware core implements the
STM32F407 register protocol directly.

| Responsibility | Implementation |
| --- | --- |
| Public API and semantics | `include/techdhaba/td_uart.h` |
| Device config, mutable data and instances | `drivers/td_uart_stm32f407.c` |
| Baud math, startup sequence, SR/DR data transfer | `drivers/td_uart_hw.c` |
| Register map and bit masks | `drivers/td_uart_hw.h` |
| IRQ hookup | Custom `IRQ_CONNECT`/`irq_enable` instance function |
| RX handling and loss policy | Custom ISR + per-device `k_msgq` |
| TX serialization and timeout policy | Custom implementation + `k_mutex` |
| Clock gate, reset line, pin mux, scheduling | Existing Zephyr platform/kernel services |

This is a custom device class with a private function-pointer API. It is not
registered as a standard Zephyr UART API or syscall interface. The custom
compatible therefore must not be used as a standard UART console.

## 1. Devicetree provides the instance

The STM32F407 SoC describes USART2 at `0x40004400`, IRQ 38, APB1 gate bit 17 and
the corresponding reset line. The board enables PA2/PA3 pinctrl. The application
overlay **replaces the entire compatible list** with:

```dts
compatible = "techdhaba,stm32f407-uart";
```

Keeping `st,stm32-usart` or `st,stm32-uart` as a fallback could allow the stock
driver to claim the same registers. There should be exactly one enabled device
node for each UART register bank. Do not create a duplicate node at the same
address while leaving the old node enabled.

`DT_DRV_COMPAT` in the driver is the C-token form
`techdhaba_stm32f407_uart`. `DT_INST_FOREACH_STATUS_OKAY(TD_UART_DEFINE)` expands
the instance declaration for every enabled node with that compatible. Each
instance gets its own config, RX storage, queue, mutex and counters.

The `td-uart` alias selects the device the sample application uses. It is a
reference to the same `usart2` node, not a second hardware instance.

## 2. Separate immutable configuration and mutable data

`struct td_uart_config` stores values that do not change after build: base
address, clock gate/reset descriptors, pinctrl, requested baud, RX capacity and
IRQ setup function. Its instance is `static const`.

`struct td_uart_data` stores live state: the RX queue, TX mutex, counters, IO
backend and calculated baud information. Its instance is writable. The driver
does not use one global RX queue for all devices.

`DEVICE_DT_INST_DEFINE` connects these objects to the custom API and schedules
`td_uart_init` at **POST_KERNEL priority 85**. This is late enough to use kernel
objects and the STM32 clock/reset/pinctrl infrastructure in the validated build.

## 3. Initialize in a controlled sequence

`td_uart_init()` performs these steps:

1. Verify that the referenced clock and reset controller devices are ready.
2. Obtain the peripheral APB clock rate and validate the requested baud divider.
3. Initialize the TX mutex and RX queue, and select the MMIO backend.
4. Enable the USART clock gate and toggle its peripheral reset line.
5. Apply default pinctrl (PA2/PA3 alternate function AF7).
6. Disable/configure/enable USART through the direct register core.
7. Save immutable metadata, connect IRQ 38 and enable that NVIC interrupt.

The queue exists before the IRQ can run. If setup fails after enabling the
clock gate, the driver attempts to disable that gate and returns the failure.
Zephyr then reports the custom device as not ready. The app records `-ENODEV`
in `td_app_error`; inspect the init return value in GDB for the original error.

## 4. Understand the register map

These offsets belong to the **legacy STM32F407 USART**, not every STM32 UART.

| Register | Offset | Used for |
| --- | --- | --- |
| `SR` | `0x00` | RXNE, TXE, TC, ORE, FE, NF and PE status. |
| `DR` | `0x04` | Read received data / write transmit data. |
| `BRR` | `0x08` | Baud mantissa and fraction. |
| `CR1` | `0x0c` | UE, TE, RE, RXNEIE, PEIE and fixed format. |
| `CR2` | `0x10` | Stop-bit/clock options, set to 0 for this 8N1 mode. |
| `CR3` | `0x14` | Error-interrupt enable; no DMA or flow control. |

The MMIO backend uses 32-bit `sys_read32()` and `sys_write32()`. The register
core uses an IO interface so tests can model read/write side effects while
executing the exact same production register logic.

During startup the core writes CR1=0, CR2=0 and CR3=0. It reads SR then DR to
consume stale receive/error state. It writes BRR, enables error reporting and
finally sets UE, TE, RE, RXNEIE and PEIE. It does not enable OVER8, parity,
9-bit words, hardware flow control or DMA.

## 5. Calculate the baud rate

For oversampling 16, RM0090 describes the divider as mantissa plus a fraction
in sixteenths. The packed BRR value can be calculated as:

```text
BRR = round(peripheral_clock / requested_baud)
```

For the stock board clock:

| Quantity | Value |
| --- | --- |
| SYSCLK | 168 MHz |
| APB1 prescaler | 4 |
| USART2 clock | 42 MHz |
| Requested baud | 115200 |
| Rounded packed BRR | 365 = `0x016d` |
| Mantissa / fraction | 22 / 13 |
| Calculated baud, rounded | 115068 |
| Divider quantization error | About 1142 ppm (0.1142%) |

The driver queries the APB rate; it does not confuse the CPU clock with the
USART clock or apply the timer-clock doubling rule to the USART.

`td_uart_baud_calculate()` uses 64-bit intermediate arithmetic. It rejects
zero baud/clock, an invalid PPM limit, BRR below 16 or above 65535, and divider
error beyond the configured limit. Failure preserves the output structure.
The PPM limit covers this local divider quantization only; it does not include
oscillator tolerance, peer-clock error, jitter or physical signal quality.

## 6. Receive data and errors in the ISR

The incoming byte sets RXNE. When enabled, this requests the USART interrupt.
The generated vector entry dispatches `td_uart_isr()` with the device pointer.

The core reads SR and then reads DR **once** when a byte or error is pending.
That order matters: on F407, SR-followed-by-DR clears receive error flags.
Do not copy an `ICR` write sequence from a newer STM32 UART into this driver.

| Status | Driver policy |
| --- | --- |
| RXNE with no PE/FE/NF | Treat the byte as good and try to enqueue it. |
| RXNE + ORE only | Count overrun; the previous byte still in RDR can remain valid. |
| PE, FE or NF on a received byte | Count the indicated flags and discard that byte. |
| Error without RXNE | Clear the condition using SR/DR; do not invent a received byte. |
| Queue full | Drop the newest good byte and increment `rx_dropped`. |
| No relevant status | Do not read DR or publish an event. |

The ISR performs one receive service per invocation. It neither sleeps nor
waits for queue space: `k_msgq_put(..., K_NO_WAIT)` copies one byte. Further
received data requests another interrupt. This bounds software work per ISR;
it does not make the one-byte hardware RDR immune to overruns under load.

`overruns` counts observed ORE events. One event can represent loss of more
than one character, so it is not an exact count of missing bytes.

## 7. Read in thread context

`td_uart_read()` obtains one queued byte with the caller's `k_timeout_t`:

| Timeout | Behavior |
| --- | --- |
| `K_NO_WAIT` | Return immediately; Zephyr message queue returns `-ENOMSG` if empty. |
| `K_MSEC(n)` | Block until a byte is available or return `-EAGAIN` on expiry. |
| `K_FOREVER` | Block until a byte arrives. |

The output is copied from a temporary only on success. A failed read therefore
does not overwrite a previous valid caller byte. The header summarizes timeout
errors; the sample accepts both message-queue empty/timeout outcomes.

Multiple callers can safely use the queue, but each byte is consumed by one
reader. Put protocol framing in one reader or add an explicit distribution layer.

## 8. Transmit and distinguish TXE from TC

`td_uart_write()` first clears the output byte count, validates arguments and
rejects ISR context. The API permits finite timeout values of 1..60000 ms.
The deadline is created before the TX mutex is acquired, so lock contention
does not silently add a second full transfer timeout.

The mutex covers the complete message and final stop-bit completion:

1. Wait for TXE, meaning the transmit data register can accept another byte.
2. Write the byte into DR and increment `*sent` and `tx_bytes`.
3. Repeat while checking the deadline.
4. After the final DR write, wait for **TC**, meaning the last frame is complete.
5. Release the mutex on success or timeout.

RX interrupts remain enabled throughout. TX reads SR but never reads DR, so it
does not consume receive data belonging to the ISR. The core never writes SR
to clear receive state.

If a timeout occurs after a partial message, already-written bytes cannot be
recalled. `sent` reports bytes accepted by TDR. Even `sent == length` can
accompany a timeout if final TC was not observed in time. Protocol recovery must
account for that ambiguity; blindly retrying a whole command can duplicate it.

This implementation intentionally uses **polled TX**. Its busy wait costs CPU.
Prefer preemptible application threads and small messages. A cooperative caller
can hold off other threads until it returns or blocks, although hardware IRQs
can still run. The timeout is based on uptime and scheduler/interrupt progress;
it is not a hard real-time guarantee under arbitrary system interference.

## 9. Statistics and diagnostics

Counters are atomically updated so ISR/thread access does not tear an individual
counter. A stats query reads several independent counters; it is not one globally
locked snapshot. Counters wrap modulo 2^32 and are not reset by a read.

`rx_bytes` includes good RDR bytes that may subsequently be dropped because
the software queue is full. `rx_dropped` counts only those software drops.
Corrupt bytes are represented by their FE/NF/PE counters. `tx_bytes` counts DR
writes, not acknowledged delivery to a remote application.

## 10. Extend the driver deliberately

| Extension | Additional work |
| --- | --- |
| Runtime baud/format changes | Coordinate active TX, RX stream boundaries, IRQ masking, UE changes and queue policy. |
| Interrupt-driven TX | TX queue/ownership, TXEIE service, completion signal and safe timeout/cancellation semantics. |
| DMA | Real DMA stream/channel selection, request ownership, buffer lifetime, cancellation and completion/error races. |
| Runtime/system PM | Clock and pin retention, suspend veto during traffic, RX wakeup and resume reconfiguration. |
| Standard Zephyr UART API | Implement the appropriate `struct uart_driver_api` contract and subsystem integration. |
| Userspace | Add proper syscall validation/marshalling; never trust a userspace `dev->api` pointer. |

The present Kconfig excludes PM, and the device assumes a stable APB rate after
initialization. Support for a feature must include its concurrency/error contract,
not just an additional register bit.
