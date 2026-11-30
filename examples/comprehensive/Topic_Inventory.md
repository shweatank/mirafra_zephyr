# TechDhaba Zephyr Masterclass: full topic inventory

24 modules / 235 requirement entries. Zephyr v4.2.0. Presenter: Prashant Soni.

A = complete standalone application; B = extension fragment; C = hardware-dependent application; D = conceptual or upstream integration lab. A complete source tree is not proof of a successful target build.

| Module | Importance | Related project | Change |
|---|---|---|---|
| 01. Introduction And Architecture | Essential | 01_boot | Retained and deepened |
| 02. Development Environment | Essential | 01_boot | Retained and deepened |
| 03. Build System And Configuration | Essential | 01_boot | Expanded scope |
| 04. Devicetree | Essential | 02_gpio_dts | Retained and deepened |
| 05. Boot And Initialization | Essential | 01_boot | Retained and deepened |
| 06. Threads And Scheduling | Essential | 21_dynamic_threads | Retained and deepened |
| 07. Synchronization | Essential | 17_events | Expanded scope |
| 08. Data Exchange And Shared Memory | Essential | 18_fifo | Expanded scope |
| 09. Timing And Deferred Execution | Intermediate | 22_periodic | Expanded scope |
| 10. Interrupts And Dma | Advanced | 07_workqueue | Expanded scope |
| 11. Memory Management And Protection | Advanced | 20_memory | Expanded scope |
| 12. Device Model And Driver Development | Advanced | 24_virtual_driver | Expanded scope |
| 13. Peripherals | Intermediate | 25_button | Expanded scope |
| 14. Zbus And Application Architecture | Intermediate | 06_zbus | Retained and deepened |
| 15. Bluetooth Low Energy | Intermediate | 09_ble | Retained and deepened |
| 16. Networking And Connectivity | Intermediate | 30_sensor_capstone | Expanded scope |
| 17. Storage And Persistence | Intermediate | 27_settings | Retained and deepened |
| 18. Mcuboot, Sysbuild, And Firmware Updates | Advanced | 11_mcuboot | Retained and deepened |
| 19. Power Management | Advanced | 28_power_baseline | Expanded scope |
| 20. Debugging And Observability | Intermediate | 13_debug | Retained and deepened |
| 21. Testing And Quality | Essential | 12_ztest | Retained and deepened |
| 22. Board Porting And Modules | Advanced | 24_virtual_driver | Expanded scope |
| 23. Advanced And Optional Integrations | Optional | 16_rust | Expanded scope |
| 24. Capstone Projects | Advanced | 30_sensor_capstone | Expanded scope |

## 01. Introduction And Architecture
- 01.01: What Zephyr is and where it fits.
- 01.02: Bare metal versus RTOS versus embedded Linux.
- 01.03: Zephyr architecture and major subsystems.
- 01.04: Kernel, drivers, services, middleware, and applications.
- 01.05: Upstream Zephyr versus vendor SDK distributions.
- 01.06: Release selection, compatibility, and long-term maintenance.

## 02. Development Environment
- 02.01: Host dependencies, Python virtual environments, and Zephyr SDK.
- 02.02: west workspace, manifests, projects, and modules.
- 02.03: west init, update, list, build, flash, debug, and export.
- 02.04: Out-of-tree application structure.
- 02.05: CMakeLists.txt, prj.conf, app.overlay, and board configuration.
- 02.06: Clean builds, build directories, and troubleshooting installation.
- 02.07: Understanding generated build artifacts.

## 03. Build System And Configuration
- 03.01: CMake, Ninja, Kconfig, and devicetree responsibilities.
- 03.02: Kconfig types, dependencies, defaults, select, and imply.
- 03.03: menuconfig and generated .config.
- 03.04: Application-specific Kconfig options.
- 03.05: Configuration fragments and overlays.
- 03.06: Preprocessing, compilation, linking, and ELF generation.
- 03.07: Generated headers, map files, disassembly, and size analysis.
- 03.08: Inspecting preprocessed output using actual build commands.
- 03.09: Conditional compilation and reproducible configurations.

## 04. Devicetree
- 04.01: Nodes, properties, labels, aliases, chosen nodes, and phandles.
- 04.02: status, compatible, reg, interrupts, and ranges.
- 04.03: Bindings and YAML schemas.
- 04.04: Pinctrl and peripheral pin configuration.
- 04.05: Overlays and generated zephyr.dts.
- 04.06: DT_NODELABEL, DT_ALIAS, DT_PATH, and DT_CHOSEN.
- 04.07: DT_PROP, DT_REG_ADDR, and DT_FOREACH-style macros.
- 04.08: GPIO_DT_SPEC_GET, I2C_DT_SPEC_GET, and SPI_DT_SPEC_GET.
- 04.09: Devicetree errors and device readiness failures.
- 04.10: When to use devicetree versus Kconfig.

## 05. Boot And Initialization
- 05.01: Reset vector and architecture startup.
- 05.02: Data initialization, BSS clearing, and stack setup.
- 05.03: Kernel initialization and the main thread.
- 05.04: Initialization levels and priorities.
- 05.05: SYS_INIT and device initialization.
- 05.06: Code that executes without being called from main.
- 05.07: Boot ROM, vendor bootloader, MCUboot, and application boundaries.
- 05.08: Breakpoints from reset to main.

## 06. Threads And Scheduling
- 06.01: Thread states and lifecycle.
- 06.02: K_THREAD_DEFINE and k_thread_create.
- 06.03: Thread stacks and stack sizing.
- 06.04: Cooperative versus preemptive priorities.
- 06.05: Priority numbering and scheduling rules.
- 06.06: Time slicing, sleeping, yielding, suspension, and termination.
- 06.07: Delayed start and thread parameters.
- 06.08: Starvation and bounded execution.
- 06.09: Thread-local state and thread naming.
- 06.10: CPU affinity and SMP concepts where supported.

## 07. Synchronization
- 07.01: Mutexes and ownership.
- 07.02: Priority inversion and priority inheritance.
- 07.03: Semaphores: binary and counting.
- 07.04: Events and polling.
- 07.05: Condition variables.
- 07.06: Atomic operations.
- 07.07: Spinlocks and interrupt locking.
- 07.08: Deadlocks, lock ordering, and timeout design.
- 07.09: Selecting the correct synchronization primitive.
- 07.10: Why volatile is not a synchronization mechanism.

## 08. Data Exchange And Shared Memory
- 08.01: Message queues.
- 08.02: FIFOs and LIFOs.
- 08.03: Pipes.
- 08.04: Ring buffers.
- 08.05: Shared buffers and ownership.
- 08.06: Copy-based versus pointer-based communication.
- 08.07: Backpressure, overflow, and dropped-event accounting.
- 08.08: Producer-consumer design.
- 08.09: Memory ordering, barriers, and cache coherency.
- 08.10: ISR-to-thread and thread-to-thread communication.

## 09. Timing And Deferred Execution
- 09.01: System ticks, uptime, cycles, and timeout APIs.
- 09.02: Relative and absolute timing.
- 09.03: Kernel timers and callback context.
- 09.04: Workqueues and the system workqueue.
- 09.05: Delayable work.
- 09.06: Dedicated workqueues.
- 09.07: Work cancellation, synchronization, and coalescing.
- 09.08: Measuring latency and jitter.
- 09.09: Avoiding drift in periodic applications.

## 10. Interrupts And Dma
- 10.01: Interrupt registration and priorities.
- 10.02: ISR execution constraints.
- 10.03: Normal and zero-latency interrupts.
- 10.04: Interrupt nesting and latency.
- 10.05: Deferred processing.
- 10.06: DMA concepts and Zephyr DMA API.
- 10.07: Buffer lifetime, alignment, and cache maintenance.
- 10.08: Completion callbacks and error handling.
- 10.09: DMA-driven peripheral pipelines.
- 10.10: Architecture- and board-specific limitations.

## 11. Memory Management And Protection
- 11.01: Static, stack, and heap allocation.
- 11.02: k_malloc/k_free and kernel heaps.
- 11.03: Memory slabs and fixed-size object allocation.
- 11.04: Buffer pools and fragmentation.
- 11.05: Stack overflow detection and stack usage.
- 11.06: Alignment, structure padding, and packed access risks.
- 11.07: MPU, userspace, memory domains, and permissions.
- 11.08: User versus supervisor execution.
- 11.09: Memory protection faults and debugging.
- 11.10: Shared memory on single-core versus multicore systems.

## 12. Device Model And Driver Development
- 12.01: struct device, device readiness, and initialization.
- 12.02: Driver API tables, immutable configuration, and runtime data.
- 12.03: DEVICE_DT_DEFINE and DEVICE_DT_INST_DEFINE.
- 12.04: Devicetree instance macros and bindings.
- 12.05: Kconfig and CMake integration.
- 12.06: Implementing a small custom driver.
- 12.07: Interrupt-driven and asynchronous driver behavior.
- 12.08: Driver concurrency and error propagation.
- 12.09: Device power management integration.
- 12.10: Debugging undefined device symbols.
- 12.11: Clear separation between application code and a reusable driver.

## 13. Peripherals
- 13.01: GPIO output and input.
- 13.02: Interrupt-driven buttons and debounce.
- 13.03: UART polling, interrupt-driven, and asynchronous APIs.
- 13.04: I2C sensor access and bus errors.
- 13.05: SPI transactions and chip-select behavior.
- 13.06: ADC sampling.
- 13.07: PWM generation.
- 13.08: Counter and hardware timer APIs.
- 13.09: Watchdog.
- 13.10: RTC where supported.
- 13.11: Sensor subsystem and triggers.
- 13.12: I2S/audio concepts and board-dependent examples.
- 13.13: CAN/CAN FD where hardware supports them.
- 13.14: USB device concepts and a supported sample.

## 14. Zbus And Application Architecture
- 14.01: Channels, publishers, listeners, and subscribers.
- 14.02: Message subscribers versus channel notifications.
- 14.03: Callback execution context and channel locking.
- 14.04: Validation, timeouts, and observer behavior.
- 14.05: Slow consumers and delivery semantics.
- 14.06: zbus versus message queues.
- 14.07: zbus versus Linux D-Bus at a conceptual level.
- 14.08: Decoupled sensor-processing-communication design.
- 14.09: State machines, error states, and component interfaces.

## 15. Bluetooth Low Energy
- 15.01: GAP and GATT responsibilities.
- 15.02: Advertising, scanning, and connections.
- 15.03: Central and peripheral roles.
- 15.04: Services, characteristics, and descriptors.
- 15.05: Custom UUIDs.
- 15.06: Read, write, notify, and indicate.
- 15.07: CCC configuration.
- 15.08: MTU and payload considerations.
- 15.09: Pairing, bonding, authentication, and encryption.
- 15.10: Persistent Bluetooth settings.
- 15.11: Disconnect handling and reconnection.
- 15.12: Two-board command/acknowledgment project.
- 15.13: Buffer lifetime, connection references, and callback constraints.

## 16. Networking And Connectivity
- 16.01: Network interfaces and addressing.
- 16.02: Sockets and TCP/UDP.
- 16.03: DNS and DHCP concepts.
- 16.04: Wi-Fi and Ethernet using supported hardware.
- 16.05: MQTT publishing/subscribing.
- 16.06: HTTP client and TLS.
- 16.07: Network timeouts, retries, and reconnection.
- 16.08: Credential storage.
- 16.09: Network debugging and packet captures.
- 16.10: Clearly separate generic APIs from vendor-specific setup.

## 17. Storage And Persistence
- 17.01: Flash erase/write constraints.
- 17.02: Fixed partitions and flash map.
- 17.03: Flash area APIs.
- 17.04: NVS.
- 17.05: Settings subsystem and storage backends.
- 17.06: LittleFS and FAT filesystem concepts.
- 17.07: Mounting, reading, writing, and recovery.
- 17.08: Flash endurance and write throttling.
- 17.09: Power-loss behavior and data integrity.
- 17.10: Persistent application and Bluetooth configuration.

## 18. Mcuboot, Sysbuild, And Firmware Updates
- 18.01: Bootloader/application separation.
- 18.02: Sysbuild and multiple images.
- 18.03: Image headers, slots, trailers, and partition requirements.
- 18.04: Signing versus encryption.
- 18.05: Development and production key handling.
- 18.06: Supported upgrade strategies and their tradeoffs.
- 18.07: Test, confirm, permanent upgrade, and rollback.
- 18.08: Application health checks.
- 18.09: mcumgr and SMP transport.
- 18.10: Serial/BLE update paths using supported configurations.
- 18.11: Version handling and anti-rollback distinctions.
- 18.12: Interrupted-update experiments.
- 18.13: Distinguish application update, bootloader update, factory flashing, and OTA transport.

## 19. Power Management
- 19.01: CPU idle and system power states.
- 19.02: Device power management.
- 19.03: Runtime device power management.
- 19.04: Wake sources and constraints.
- 19.05: Tickless operation.
- 19.06: Peripheral shutdown and resume.
- 19.07: Measuring current on hardware.
- 19.08: Debugger impact on power measurements.
- 19.09: Low-power sensor node design.

## 20. Debugging And Observability
- 20.01: printk versus logging.
- 20.02: Log levels, modules, backends, and deferred logging.
- 20.03: Assertions and fatal errors.
- 20.04: GDB, debug runners, and hardware probes.
- 20.05: Breakpoints, watchpoints, and stepping.
- 20.06: Thread-aware debugging.
- 20.07: Stack analysis and thread analyzer.
- 20.08: Cortex-M fault registers and exception frames.
- 20.09: Core dumps where supported.
- 20.10: Tracing and timing instrumentation.
- 20.11: Debug configuration versus release configuration.
- 20.12: Reproducing intermittent failures.

## 21. Testing And Quality
- 21.01: Pure logic separated from hardware dependencies.
- 21.02: ztest suites and fixtures.
- 21.03: Assertions, mocks, fakes, and dependency injection.
- 21.04: Twister discovery, testcase.yaml, and platform selection.
- 21.05: Emulator tests versus hardware tests.
- 21.06: Coverage and its limitations.
- 21.07: Static analysis and compiler warnings.
- 21.08: Sanitizers where supported.
- 21.09: CI build matrices.
- 21.10: Hardware-in-the-loop testing.
- 21.11: Failure injection and regression tests.

## 22. Board Porting And Modules
- 22.01: Board, SoC, and architecture responsibilities.
- 22.02: Board directory structure for the selected release.
- 22.03: Board metadata, DTS, defconfig, and runners.
- 22.04: Clock, pinctrl, console, and memory configuration.
- 22.05: Bringing up a new board incrementally.
- 22.06: Out-of-tree modules and module.yml.
- 22.07: west manifest integration.
- 22.08: Reusable libraries and subsystem integration.
- 22.09: Upstream contribution workflow and review expectations.

## 23. Advanced And Optional Integrations
- 23.01: SMP and multicore execution where supported.
- 23.02: IPC, shared-memory transport, and OpenAMP concepts.
- 23.03: TrustZone/TF-M boundaries on supported targets.
- 23.04: Rust integration and C FFI contracts.
- 23.05: Edge AI acquisition, windowing, features, inference, and evaluation.
- 23.06: AI-assisted coding, review, and test generation with actual evidence.
- 23.07: Clearly identify external modules, experimental APIs, unsupported hardware, and version-dependent features.

## 24. Capstone Projects
- 24.01: Multi-threaded sensor node with queues and zbus.
- 24.02: BLE sensor device with persistent configuration.
- 24.03: Two-board BLE command/response system.
- 24.04: MCUboot update with test, confirmation, and rollback.
- 24.05: Low-power sensor node with measured current.
- 24.06: Custom driver with devicetree binding and ztest coverage.
- 24.07: Connected sensor with MQTT and recovery behavior.
- 24.08: Integrated project combining sensor, button, BLE, persistence, watchdog, diagnostics, and secure update.
