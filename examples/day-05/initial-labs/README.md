# TechDhaba Zephyr Day 5 labs

Trainer: Prashant Soni. API target: Zephyr 4.2. Source-reviewed teaching code.

| Lab | Prerequisites | Main outcome |
| --- | --- | --- |
| 01_timer_events | Working console | Timer callback, copied records, drop count |
| 02_gpio_debounce | sw0, GPIO interrupts, optional led0 | GPIO callback and delayed work |
| 03_device_model | App-local binding support | Config, data, API and device instance |
| 04_uart_polling | Dedicated UART and real overlay | Polled byte echo |
| 05_uart_irq_rx | Dedicated UART with interrupt API | RX callback and queue |

Start inside an initialized, activated Zephyr workspace. Replace YOUR_BOARD with
the exact supported target reported by your checkout. Commands assume this folder
is your current directory. Every lab has its own CMakeLists.txt and prj.conf.

Portable here means no physical peripheral is required for Labs 1 and 3. It does
not mean every host can run native_sim without its required host toolchain.

No Zephyr checkout/toolchain or physical board was available during authoring.
These projects have not been built, flashed, or measured on hardware here.
UART overlays need your controller, pinctrl and routing choices. Async UART and
direct/zero-latency IRQ code are taught in the lesson as architecture-dependent
fragments rather than falsely universal hardware projects.

Suggested experiments: overflow a queue, compare raw and debounced edges, add a
second synthetic device, compare polling with IRQ receive, and design an async
RX buffer ownership state machine. See each lab README for expected behavior.
