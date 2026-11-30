# Mirafra Zephyr RTOS training

Zephyr RTOS source code and teaching notes created for TechDhaba by Prashant Soni.

## Available now

- [26 Day 5 example applications](examples/day-05/all-topics)
- [Day 5 complete code guide](examples/day-05/all-topics/EXAMPLE_CODE_GUIDE.md)
- [Day 5 topic-to-example map](examples/day-05/all-topics/TOPIC_MAP.csv)
- [Day 5 masterclass notes](notes/day-05/TechDhaba_Zephyr_Day5_Masterclass.md)
- [Day 3 threads and workqueue notes](notes/day-03/TechDhaba_Zephyr_Day3_Masterclass.md)
- [Day 2 configuration notes](notes/day-02/TechDhaba_Zephyr_Day2_Masterclass.md)
- [Additional commented code and boot-debugging guides](notes/reference)

Each application includes source, CMakeLists.txt, prj.conf, and a README. The examples
cover callbacks, ISR offloading, timers, initialization order, device instances, GPIO,
debounce, UART polling/interrupt/async operation, IRQ connection, and a combined event monitor.

## Build one example

Run inside a configured Zephyr workspace, from this repository's root:

```sh
west build -p always -b YOUR_BOARD examples/day-05/all-topics/01_callback_context -d build/day5-context
west flash -d build/day5-context
```

The advanced IRQ examples explicitly target stock Zephyr 4.2 qemu_cortex_m3:

```sh
west build -p always -b qemu_cortex_m3 examples/day-05/all-topics/20_static_irq_connect -d build/day5-irq
west build -d build/day5-irq -t run
```

GPIO and UART examples require correct devicetree aliases, pins, wiring, and driver
support. UART .example overlays require editing before use.

## Upload status

The text sources and guides above have been recovered and committed. The earlier
prepared binary collection includes 6 PowerPoint decks, 5 PDF presentations,
10 project ZIPs, and a project-plan spreadsheet. Those binary uploads, plus the
remaining extracted collections, are still pending because the execution workspace
disconnected during upload. They are not yet present in this repository.

The repository should not be interpreted as a complete upload of every earlier
presentation and archive until that remaining transfer finishes.

## Validation and licensing

The original Day 5 package's RX buffer ownership helper passed a GCC host test
during package assembly. This recovery did not run firmware builds, flash hardware,
or validate DMA, UART drivers, interrupts, or physical timing.

The supplied material contains teaching examples and illustrative fragments. Preserve
the existing SPDX and upstream license notices. No new blanket license replaces them.
