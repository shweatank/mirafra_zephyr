# Labs and debugging

These are physical-board exercises unless explicitly labeled native. Their
expected results are acceptance criteria, not recorded measurements.

## Lab 1 — trace creation of the device

Build the interactive sample and inspect:

| Artifact | Find |
| --- | --- |
| `build/td-uart/zephyr/zephyr.dts` | One enabled USART2 node, custom compatible, PA2/PA3 and IRQ 38. |
| `build/td-uart/zephyr/.config` | `CONFIG_TD_UART_STM32F407=y`, standard serial/console disabled. |
| `build/td-uart/compile_commands.json` | `td_uart_stm32f407.c` and `td_uart_hw.c` compile. |
| `build/td-uart/zephyr/zephyr.map` | Custom API/init/ISR functions and static per-instance data. |

Explain how `DT_ALIAS(td_uart)` refers to `usart2`, how the compatible selects
the driver, and how the init priority differs from a thread scheduling priority.

## Lab 2 — bring up command/response communication

Follow [SETUP_AND_WIRING.md](SETUP_AND_WIRING.md). Send `PING`, `INFO`, `ECHO hello`
and `STATS`. Capture responses and identify requested versus calculated baud.

Acceptance: a PONG reply, correct echo, correct device metadata and no error
counter increases during the controlled exchange. Avoid interpreting `tx_bytes`
as acknowledgement from the host; it counts writes into TDR.

## Lab 3 — inspect binary loopback

Flash the separate loopback sample with PA2 linked to PA3. It sends eight
64-byte patterns containing printable and nonprintable bytes. Watch
`td_loopback_result`, `td_loopback_rounds` and `td_loopback_index` in GDB.

Acceptance: result 0 and rounds 8. On failure, separate missing RX interrupts,
wrong baud/pins, queue overflow and payload mismatch. The sample emits no
console text because that text would also loop back into its RX queue.

## Lab 4 — observe queue capacity and loss

For a deliberate overflow experiment, modify the loopback sample to send more
than 128 bytes before reading, with the stock RX capacity. Start with 192 bytes.
Do not keep the original all-bytes-must-match expectation: the driver deliberately
drops newly arriving bytes once software capacity is exhausted.

Inspect `rx_bytes`, `rx_dropped` and `overruns`. A controlled run with no hardware
overrun should show software drops once the queue fills. The precise observed
counts must come from the board run. A hardware ORE event is a different failure
from a full software queue and is not an exact missing-byte count.

Restore the original sample after the experiment or keep the variant as a
separate application. Increasing RX capacity may hide a burst; it does not fix
an unbounded producer/consumer mismatch.

## Lab 5 — investigate baud and format failure

Change `current-speed` to 9600, rebuild, and change the host terminal to the
same rate. Verify INFO and communication. Then deliberately mismatch the host
rate and inspect symptoms/counters with a probe. Exact FE/NF behavior depends on
the byte pattern and receiver sampling; do not promise a specific error count.

For a build-time argument experiment, choose an invalid RX capacity to trigger
the driver's build assertion. A numerically invalid baud divider is rejected at
device initialization, making `device_is_ready()` false. Break at init and inspect
the returned error; absence of serial text alone does not diagnose the cause.

## Lab 6 — understand timeout and ownership

Use two preemptible application threads that call `td_uart_write()` with distinct
short messages. Verify that complete calls are serialized by the TX mutex.
Record the timeout and sent count on each error. Do not use ISR context for
this API; the implementation rejects it before taking a mutex.

A wire disconnect generally does **not** cause a TX timeout: the UART can shift
bits even if no receiver is connected. Test timeout paths using a controlled
register/peripheral stall in a dedicated test build and debugger, then restore
the peripheral state. Avoid treating cable removal as a TXE/TC-stall test.

Explain why a timeout after the final DR write can return `sent == length`:
wire completion is a distinct TC condition. Decide how a real protocol would
recover from a partially sent command without duplicating a device action.

## Lab 7 — run the native register-core tests

Use the native commands in the setup guide. Read the test backend's `fake_read`
and `fake_write`: it models DR's receive side effects and the SR-to-DR sequence.

The tests execute the production core. They verify register order, error
interpretation, not reading DR while polling TX, and distinguishing TXE from TC.
Explain what the tests do not establish: NVIC wiring, actual electrical timing,
the wrapper's real ISR/queue behavior and physical error recovery.

## GDB workflow

For the interactive sample:

```sh
west debug -d build/td-uart
```

```gdb
break td_uart_init
break td_uart_isr
break custom_write
break custom_read
continue
print td_app_error
```

Use the matching Arm GDB and symbols from the exact build being flashed. To
observe initialization, reset/halt with the selected runner before continuing;
setting a breakpoint after init already completed will not revisit it.

| Observation | Investigate next |
| --- | --- |
| No `td_uart_init` call | Module detection, Kconfig, compatible and device instantiation. |
| Init returns error | Controller readiness, clock rate, baud range, reset/pinctrl return code. |
| TX silent, init succeeds | PA2 wiring, adapter RX, common ground, baud, CR1 TE/UE, BRR. |
| RXNE is set but ISR not entered | Vector/IRQ 38, NVIC enable/priority, RXNEIE and interrupt masking. |
| ISR entered, no queued data | Captured SR flags, corrupt-byte policy, queue capacity. |
| Read times out | Is data arriving, is another reader consuming it, are ISR flags/errors counted? |
| Drops while debugging | Halting or single stepping allows new serial traffic to overrun RDR. |

Reading DR in a debugger **consumes receive data** and can clear errors after
an SR read. Disable peripheral-register auto-refresh on DR. A bulk read of
`0x40004400` across six registers includes DR and changes the system you are
investigating. Prefer inspecting the driver's saved metadata/counters and
individual registers with this side effect in mind.

## Board-port review

Before adapting this module to another STM32 part, check its reference manual.
Newer parts may use ISR/RDR/TDR/ICR offsets and different clock/reset controls.
For another F407 board, review the oscillator and APB configuration, pinctrl
labels, connector wiring, enabled console and conflicting peripherals. Keep one
owner per register bank and repeat physical testing after each change.
