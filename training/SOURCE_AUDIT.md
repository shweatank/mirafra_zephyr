# Source inventory and teaching audit

Prepared 6 December 2026 for TechDhaba by Prashant Soni.

## Material reviewed

Repository starting commit: `416018c18aa991a7572c2318ab4cffb8f10b1d48`.
The recursive tree contained 2,705 entries. The repository is a training-material
collection, not a complete installed west workspace. No applicable AGENTS.md was
present in this repository or its parent task directory.

| Source | What was inspected | Reuse in this series |
| --- | --- | --- |
| Root README.md and MATERIALS.md | Organization and known limitations | Preserve original folders and add a new training index |
| notes/day-02/TechDhaba_Zephyr_Day2_Masterclass.md | Build inputs, Kconfig, DT, CMake discussion | Separate focused build/configuration lessons |
| examples/comprehensive/masterclass_content.json | 24 modules, topic definitions, short explanations and references | Background explanations and references, explicitly split into 40 lessons |
| examples/comprehensive/projects | CMake, configuration, source and application dependencies for selected projects | Portable kernel/device-model examples |
| examples/day-05/all-topics | Timer context, initialization, GPIO, UART, overload and driver instances | Focused ISR, work, UART and GPIO labs |
| examples/day-07 | Setup, peripheral integration assumptions, storage/update shared code | Distinguish integration templates from ready-to-run targets |
| examples/day-08 | Production examples, common helper dependencies, tests and recorded validation | Slab/FIFO, parser, diagnostics, faults and runtime PM |
| examples/custom-drivers/stm32f407_gpio | Public GPIO API path, register core, module CMake, samples and limits | Self-contained copies with local module paths |
| examples/custom-drivers/stm32f407_uart | Private API, baud helper, USART driver, echo/loopback and ownership | Self-contained private-driver lessons |
| Existing validation records | Reported historical native builds and remaining hardware checks | Retained as history, not reused as evidence of this delivery |
| Existing PPTX files | ZIP/XML slide inventory and text extraction for training decks | Content context only, no claim that every legacy slide was visually reviewed |

Available saved-file reads included the original seven-day TOC and the Day 2,
Day 3, Day 5 masterclass/example-guide text. Some long reads were bounded or
truncated. The checked-out repository copies were used as the practical source.
No inaccessible prior attachment is described as reviewed.

## Source-of-truth baseline

The upstream Zephyr v4.2.0 checkout was obtained and its commit verified as
`413b789deb391d3a37d06b463288a5fe765ee57e`.
Its kernel headers, service documentation, module discovery, STM32 DMA binding,
native flash options and board DTS were inspected while preparing this series.
The exact file-by-file reuse map is in [source-map.json](source-map.json).

## Corrections and scope decisions

| Finding | Teaching correction |
| --- | --- |
| Original TOC calls IRQ_CONNECT dynamic and combines direct/zero-latency terminology | Explain static IRQ_CONNECT, optional irq_connect_dynamic, direct ISR registration and separate zero-latency constraints |
| Earlier content spans modern 4.x or uses nRF targets for generic examples | Pin this series to v4.2.0; choose native, STM32F407, FRDM-RW612 or explicit QEMU targets per lab |
| Several UART examples required uartlab overlays | Supply an explicit STM32F407 USART2 alias and DMA mapping, with console ownership described |
| Day 7 peripheral overlays intentionally require adaptation | Keep originals unchanged and author separate concrete STM32 I2C, SPI, PWM and ADC labs |
| Shared ../common directories prevent isolated copying | Copy shared source inside each application and repair local CMake paths |
| Large day/masterclass presentations combine many concepts | Produce a separate 22-slide lesson per important topic |
| Repeated examples have overlapping teaching roles | Map provenance explicitly; distinguish minimal and practical learning goals |
| Historical build reports can be mistaken for a new run | New validation JSON includes actual commands and output for this delivery |
| A normal zbus subscriber can observe a later message | Teach channel references versus retained message copies |
| A work item or binary semaphore can coalesce events | Demonstrate separate counts or queued records where multiplicity matters |
| Custom USART module exposes a private API | Do not label it a complete standard Zephyr UART subsystem implementation |
| MCUboot examples can be mistaken for completed OTA | Separate image verification, transport, staging, test boot and health confirmation |

Existing sources and presentations are preserved. New changes are contained in
training/ and one root README navigation entry. GitHub's branch archive provides
a download of the repository and the new series.

## Source licenses

Preserve upstream notices and project-level licenses. New example code declares
Apache-2.0. The source maps and local module copies retain their origin. A signed
update laboratory must keep disposable private keys outside the Git repository.
