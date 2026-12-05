# TechDhaba Zephyr topic series

**Prashant Soni · Zephyr v4.2.0 · 40 separate lessons**

Start with [SETUP.md](SETUP.md), then follow the [learning roadmap](learning-roadmap.md). Every lesson contains an editable PowerPoint, matching PDF, detailed speaker notes, a minimal example, a practical example, and three exercises with separate worked answers and reference source.

| # | Topic | Target | Teaching + practice |
| --- | --- | --- | --- |
| 01 | [Zephyr and project structure](01-overview/README.md) | `native_sim/native/64` | 60–120 min |
| 02 | [Setup, west, build and flash](02-setup-west/README.md) | `native_sim/native/64` | 60–120 min |
| 03 | [Build flow and generated files](03-build-generated/README.md) | `native_sim/native/64` | 60–120 min |
| 04 | [Boot and initialization before main](04-boot-init/README.md) | `native_sim/native/64` | 60–120 min |
| 05 | [CMake PRIVATE, PUBLIC and INTERFACE](05-cmake-scopes/README.md) | `native_sim/native/64` | 60–120 min |
| 06 | [Kconfig and prj.conf](06-kconfig/README.md) | `native_sim/native/64` | 60–120 min |
| 07 | [Devicetree, bindings and overlays](07-devicetree/README.md) | `native_sim/native/64` | 60–120 min |
| 08 | [Device model and driver instances](08-device-model/README.md) | `native_sim/native/64` | 60–120 min |
| 09 | [Threads, stacks and lifecycle](09-threads/README.md) | `native_sim/native/64` | 60–120 min |
| 10 | [Cooperative and preemptive scheduling](10-scheduling/README.md) | `native_sim/native/64` | 60–120 min |
| 11 | [Time, deadlines and kernel timers](11-timing/README.md) | `native_sim/native/64` | 60–120 min |
| 12 | [Interrupts and deferred processing](12-interrupts/README.md) | `native_sim/native/64` | 60–120 min |
| 13 | [Workqueues and delayable work](13-workqueues/README.md) | `native_sim/native/64` | 60–120 min |
| 14 | [Mutexes, races and deadlocks](14-mutexes/README.md) | `native_sim/native/64` | 60–120 min |
| 15 | [Binary and counting semaphores](15-semaphores/README.md) | `native_sim/native/64` | 60–120 min |
| 16 | [Message queues and backpressure](16-message-queues/README.md) | `native_sim/native/64` | 60–120 min |
| 17 | [FIFO, LIFO and buffer ownership](17-fifo-lifo/README.md) | `native_sim/native/64` | 60–120 min |
| 18 | [Events, polling and coordination](18-events-polling/README.md) | `native_sim/native/64` | 60–120 min |
| 19 | [Slabs, heaps and stack analysis](19-memory/README.md) | `native_sim/native/64` | 60–120 min |
| 20 | [Atomics and ring buffers](20-atomics-ringbuffers/README.md) | `native_sim/native/64` | 60–120 min |
| 21 | [GPIO, buttons and interrupts](21-gpio/README.md) | `stm32f4_disco` | 60–120 min |
| 22 | [UART polling and interrupt I/O](22-uart-poll-irq/README.md) | `stm32f4_disco` | 60–120 min |
| 23 | [UART async API and DMA buffers](23-uart-async-dma/README.md) | `stm32f4_disco` | 60–120 min |
| 24 | [I2C and sensor communication](24-i2c/README.md) | `stm32f4_disco` | 60–120 min |
| 25 | [SPI transfers and chip select](25-spi/README.md) | `stm32f4_disco` | 60–120 min |
| 26 | [PWM and LED brightness](26-pwm/README.md) | `stm32f4_disco` | 60–120 min |
| 27 | [ADC sampling and conversion](27-adc/README.md) | `stm32f4_disco` | 60–120 min |
| 28 | [Custom STM32F407 GPIO driver](28-custom-gpio/README.md) | `stm32f4_disco` | 60–120 min |
| 29 | [Custom STM32F407 UART driver](29-custom-uart/README.md) | `stm32f4_disco` | 60–120 min |
| 30 | [Logging, printk and diagnostics](30-logging/README.md) | `native_sim/native/64` | 60–120 min |
| 31 | [zbus channels and observers](31-zbus/README.md) | `native_sim/native/64` | 60–120 min |
| 32 | [Flash partitions, NVS and settings](32-storage/README.md) | `native_sim/native/64` | 60–120 min |
| 33 | [Bluetooth LE, GAP and GATT](33-ble/README.md) | `frdm_rw612` | 60–120 min |
| 34 | [TCP and UDP sockets](34-networking/README.md) | `native_sim/native/64` | 60–120 min |
| 35 | [Modules and west manifests](35-modules/README.md) | `native_sim/native/64` | 60–120 min |
| 36 | [Sysbuild, MCUboot and signed updates](36-mcuboot/README.md) | `stm32f4_disco` | 60–120 min |
| 37 | [Ztest and Twister](37-testing/README.md) | `native_sim/native/64` | 60–120 min |
| 38 | [GDB, faults and root-cause analysis](38-debugging/README.md) | `native_sim/native/64` | 60–120 min |
| 39 | [Power management and production checks](39-power-production/README.md) | `native_sim/native/64` | 60–120 min |
| 40 | [Integrated monitoring capstone](40-capstone/README.md) | `native_sim/native/64` | 60–120 min |

## Validation and sources
Read [VALIDATION.md](VALIDATION.md) for the actual build and runtime results. See [SOURCE_AUDIT.md](SOURCE_AUDIT.md) for the material reviewed and corrections. Expected output in teaching text is labelled and is not a captured execution result.

The baseline is pinned for reproducible teaching. This does not assert that v4.2.0 is the newest or an LTS release. Existing repository material remains in place.

## Rebuild the teaching artifacts
`tools/curriculum.py` holds the authored topic briefs. `tools/assemble_series.py` creates projects and exercise folders. `tools/render_series.mjs` generates native editable slide objects using @oai/artifact-tool. See [tools/README.md](tools/README.md) before regeneration.

## License
Code retains its SPDX notices. New TechDhaba example code uses Apache-2.0. Reused upstream and module files retain their existing licenses. Presentations are TechDhaba educational material.
