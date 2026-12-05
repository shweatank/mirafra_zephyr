# Validation

Recorded **2 December 2026**, using **Zephyr v4.2.0**, commit
`413b789deb391d3a37d06b463288a5fe765ee57e`, and its pinned modules.

| Check | Actual result |
| --- | --- |
| `samples/blink` | Full STM32F407 `stm32f4_disco` build and final link passed. |
| `samples/button_led` | Full STM32F407 `stm32f4_disco` build and final link passed. |
| `tests/core` | Direct native Ztest execution: 12 passed, 0 failed, 0 skipped. |
| Custom source ownership | Both driver sources compile; the stock STM32 GPIO source is disabled. |
| Final compiler diagnostics | No compiler warning/error found in final build logs. |
| Presentation | 34 editable slides, diagrams/tables and speaker notes; rendered and visually reviewed. |

The Arm builds used **GNU Arm Embedded GCC 14.2.1**, cross-compile toolchain
mode and minimal libc. The blink image reports **15,884 bytes flash / 4,224
bytes RAM**. The button image reports **16,104 bytes flash / 4,224 bytes RAM**.
These sizes depend on the toolchain and configuration. The setup guide's SDK
route is supplied for normal development; that route was not executed here.

The native register model executes the actual `td_gpio_hw.c` code. Tests cover
single-bit set/clear, mixed masked writes, empty masks, toggle, IDR reads,
output-latch preload before MODER, neighboring fields, push-pull/edge-speed
fields, invalid arguments and disconnected mode.

Evidence is in [validation/build-summary.json](validation/build-summary.json)
and [validation/native-ztest.txt](validation/native-ztest.txt).

**Physical-board testing remains.** No board was flashed and no LED, button,
pin voltage, debounce timing or GDB/probe behavior was measured here. The
wrapper's actual MMIO, clock access and locking were compiled for the target;
the native tests exercise the portable register core rather than executing the
complete STM32 wrapper. Expected board behavior in the slides is an exercise
acceptance criterion.

No GPIO interrupt or EXTI functionality is implemented. Open-drain output and
PM transitions are also outside this small driver. No Twister result is
claimed; the recorded native suite ran as a directly executed binary.
