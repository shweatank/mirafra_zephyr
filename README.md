# Mirafra Zephyr RTOS training

Zephyr RTOS presentations, commented source code, labs and teaching notes created
for TechDhaba training by Prashant Soni.

## Start here

**New: [40-topic learning series](training/README.md)** — separate editable
PowerPoints and matching PDFs, simple explanations, 80 examples, and 120 exercises
with separate worked solutions. Follow the [roadmap](training/learning-roadmap.md)
and read the [current validation](training/VALIDATION.md) before a lab.

| Material | Location |
| --- | --- |
| Day 2 configuration notes | [Day 2 masterclass](notes/day-02/TechDhaba_Zephyr_Day2_Masterclass.md) |
| Day 3 threads and workqueues | [Presentation PDF](presentations/day-03/TechDhaba_Zephyr_Day3_Simple.pdf), [notes](notes/day-03/TechDhaba_Zephyr_Day3_Masterclass.md), [labs](examples/day-03) |
| Day 4 synchronization, IPC and memory | [Presentation PDF](presentations/day-04/TechDhaba_Zephyr_Day4_Simple.pdf) |
| Day 5 interrupts, timers and drivers | [Editable PowerPoint](presentations/day-05/TechDhaba_Zephyr_Day5_Simple.pptx), [PDF](presentations/day-05/TechDhaba_Zephyr_Day5_Simple.pdf), [notes](notes/day-05/TechDhaba_Zephyr_Day5_Masterclass.md) |
| Day 5 examples for every topic | [26 applications](examples/day-05/all-topics), [code guide](examples/day-05/all-topics/EXAMPLE_CODE_GUIDE.md), [78-section topic map](examples/day-05/all-topics/TOPIC_MAP.csv) |
| Day 7 firmware security, updates and capstone | [86-slide PowerPoint](presentations/day-07/TechDhaba_Zephyr_Day7.pptx), [14 example applications](examples/day-07), [complete slide notes](notes/day-07/TechDhaba_Zephyr_Day7_Slides_and_Notes.md), [setup and labs](examples/day-07/SETUP.md) |
| Day 8 advanced drivers, debugging and production readiness | [76-slide PowerPoint](presentations/day-08/TechDhaba_Zephyr_Day8.pptx), [12 example applications](examples/day-08), [slide notes](notes/day-08/TechDhaba_Zephyr_Day8_Slides_and_Notes.md), [code ZIP](downloads/TechDhaba_Zephyr_Day8_Examples.zip), [post draft](notes/day-08/TechDhaba_Zephyr_Day8_Post.md) |
| Custom STM32F407 USART2 driver | [Register-level driver module](examples/custom-drivers/stm32f407_uart), [wiring/build guide](examples/custom-drivers/stm32f407_uart/docs/SETUP_AND_WIRING.md), [code walkthrough](examples/custom-drivers/stm32f407_uart/docs/DRIVER_WALKTHROUGH.md), [complete ZIP](downloads/TechDhaba_STM32F407_Custom_UART_Driver.zip) |
| Simple custom STM32F407 GPIO driver | [Driver and two small examples](examples/custom-drivers/stm32f407_gpio), [34-slide PowerPoint](presentations/custom-drivers/TechDhaba_STM32F407_Custom_GPIO_Simple.pptx), [quick start](examples/custom-drivers/stm32f407_gpio/docs/QUICK_START.md), [complete ZIP](downloads/TechDhaba_STM32F407_Custom_GPIO_Complete.zip) |
| Earlier full training decks | [Masterclasses](presentations/masterclasses) |
| Boot ROM to main | [Boot presentation](presentations/boot), [breakpoint guide](notes/reference/Zephyr_Boot_Breakpoints_Step_by_Step.txt) |
| zbus, message queue and D-Bus | [zbus presentation](presentations/zbus) |
| MCUboot exercises and integration | [MCUboot examples](examples/mcuboot) |
| Broader Zephyr project collection | [Comprehensive projects](examples/comprehensive) |
| Original project archives | [ZIP downloads](downloads) |
| Every recovered source file | [Material catalog](MATERIALS.md) |

## Repository layout

- `presentations/`: existing PPTX decks and PDF slide versions, grouped by day or topic.
- `notes/`: masterclass text, code guides and boot debugging instructions.
- `examples/`: extracted source trees that can be browsed directly on GitHub.
- `downloads/`: project ZIPs, with Git history and a PEM private-key file omitted from the affected archives.
- `project-plans/`: the five-project summary spreadsheet.

Each project is independent. Read its README, board adaptation notes and configuration
before building. Some earlier collections deliberately include illustrative snippets
and upstream reference samples alongside complete applications.

## Building an example

Use an initialized Zephyr workspace, a compatible SDK/toolchain, and the board
target supported by the chosen example. Do not build this entire repository as one
application.

```sh
west build -p always -b YOUR_BOARD examples/day-05/all-topics/01_callback_context -d build/day5-context
west flash -d build/day5-context
```

The advanced Day 5 IRQ examples target the stock Zephyr 4.2 `qemu_cortex_m3`:

```sh
west build -p always -b qemu_cortex_m3 examples/day-05/all-topics/20_static_irq_connect -d build/day5-irq
west build -d build/day5-irq -t run
```

GPIO examples need the required `sw0` and/or `led0` aliases. UART examples need a
real `uartlab` alias, pinctrl, compatible wiring and driver API support. Their
`.example` overlays require editing before use. Follow each README's Zephyr version
and hardware assumptions, especially for DMA and MCUboot flash layouts.

## Checks and validation limits

Original archives were checked for ZIP integrity. Presentation packages were checked
for readable XML and slides. The exported Day 5 PowerPoint retains 78 slides and
24 editable tables. This upload does not establish firmware or hardware validation.

The Day 5 RX buffer ownership helper can be tested independently on a host with GCC:

```sh
gcc -std=c11 -Wall -Wextra -Werror examples/day-05/all-topics/tests/rx_pool_test.c -o /tmp/td_rx_pool_test
/tmp/td_rx_pool_test
```

That test passed when assembling this repository. It does not test Zephyr scheduling,
interrupts, DMA or a UART driver. Firmware builds, flashing and physical timing
remain subject to the project-level validation notes.

Day 8's 12 default applications were independently built and run on Zephyr v4.2.0
`native_sim/native/64`. Both native Ztest suites passed (12 cases total), as did
the portable host/helper checks. Read the [Day 8 validation record](examples/day-08/VALIDATION.md)
for the recorded outputs and the remaining physical-board exercises.

## Source and licensing

Existing upstream files and packs retain their original license and SPDX notices.
See the individual project LICENSE files and source headers. This repository does
not replace those licenses with a new blanket license.

The TF-M demonstration private-key file is omitted from this package. Configure
a disposable local lab signing key according to that sample's README and the
selected target's requirements. Keep private signing keys outside version control.

Source code and presentations retain their original content. The MCUboot integration
archive omits the Git history bundle and updates its clone instructions. The
comprehensive archive omits the TF-M PEM private key and adds setup guidance. The catalog
records the uploaded file sizes and SHA-256 digests.
