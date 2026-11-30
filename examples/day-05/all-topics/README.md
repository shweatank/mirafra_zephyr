# Zephyr Day 5 examples

26 independent applications targeting Zephyr 4.2. Read each application's README before building.

| No. | Topic | Project |
| --- | --- | --- |
| 01 | Who executes each callback? | [01_callback_context](01_callback_context) |
| 02 | A short ISR wakes a thread | [02_isr_to_semaphore](02_isr_to_semaphore) |
| 03 | Copied event records and timestamps | [03_isr_to_message_queue](03_isr_to_message_queue) |
| 04 | Offloading with a separate event count | [04_isr_to_workqueue](04_isr_to_workqueue) |
| 05 | A one-shot timer and status synchronization | [05_one_shot_timer](05_one_shot_timer) |
| 06 | Periodic timers, stop and restart | [06_periodic_stop_restart](06_periodic_stop_restart) |
| 07 | Rescheduling a delayed job | [07_delayable_work](07_delayable_work) |
| 08 | Measuring a software handoff delay | [08_timestamp_worker_delay](08_timestamp_worker_delay) |
| 09 | PRE_KERNEL to APPLICATION ordering | [09_initialization_order](09_initialization_order) |
| 10 | Device config, data, API and two instances | [10_device_model_instances](10_device_model_instances) |
| 11 | GPIO output and active-low flags | [11_gpio_logical_output](11_gpio_logical_output) |
| 12 | A button callback signals a worker | [12_gpio_callback_signal](12_gpio_callback_signal) |
| 13 | Delayed-work debounce with an edge-generation check | [13_gpio_debounce](13_gpio_debounce) |
| 14 | UART polled input and output | [14_uart_polling](14_uart_polling) |
| 15 | UART interrupt-driven receive | [15_uart_irq_receive](15_uart_irq_receive) |
| 16 | UART TX FIFO progress and interrupt shutdown | [16_uart_irq_transmit](16_uart_irq_transmit) |
| 17 | Async TX completion and abort handling | [17_uart_async_transmit](17_uart_async_transmit) |
| 18 | Async RX double buffers and copied chunks | [18_uart_async_receive](18_uart_async_receive) |
| 19 | Timer and button records reach one worker | [19_combined_event_monitor](19_combined_event_monitor) |
| 20 | Static IRQ_CONNECT and masking | [20_static_irq_connect](20_static_irq_connect) |
| 21 | Runtime irq_connect_dynamic | [21_dynamic_irq_connect](21_dynamic_irq_connect) |
| 22 | A direct ISR without kernel calls | [22_direct_irq](22_direct_irq) |
| 23 | A zero-latency IRQ while normal IRQs are locked | [23_zero_latency_irq](23_zero_latency_irq) |
| 24 | Interrupt priorities and nesting | [24_irq_priority_nesting](24_irq_priority_nesting) |
| 25 | Queue overflow and a visible loss policy | [25_queue_overload](25_queue_overload) |
| 26 | Static threads without an application main | [26_static_threads_without_main](26_static_threads_without_main) |

See [EXAMPLE_CODE_GUIDE.md](EXAMPLE_CODE_GUIDE.md) for all source listings and [TOPIC_MAP.csv](TOPIC_MAP.csv) for the 78 lesson sections. Firmware builds and hardware execution remain unverified. The original package's GCC ownership test passed before the workspace disconnected.
