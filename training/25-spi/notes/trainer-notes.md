# SPI transfers and chip select: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: SPI transfers and chip select



- Open with the embedded problem: A connected SPI device returns only 0xFF because chip select or clock mode is wrong.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward spi shifts bits between a controller and peripheral using a clock and a device-select signal.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. SPI shifts bits between a controller and peripheral using a clock and a device-select signal.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 25-spi. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. A connected SPI device returns only 0xFF because chip select or clock mode is wrong.
- Use the subsequent example as evidence for one behavior at a time. SPI loopback does not prove communication with a real external peripheral.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- SPI transactions need mode, frequency, word size and CS behavior; keep TX/RX buffers valid through completion. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- Match CPOL, CPHA, word width and maximum frequency to the peripheral protocol. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 6: Choose the clock mode

One concept at a time

- SPI transactions need mode, frequency, word size and CS behavior; keep TX/RX buffers valid through completion.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- The controller must generate clock edges. Dummy transmit bytes provide those clocks while the device returns data.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 7: Generate clocks to receive data

One concept at a time

- SPI transactions need mode, frequency, word size and CS behavior; keep TX/RX buffers valid through completion.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Check pin conflicts, including the board ADC pin configuration, before wiring.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 8: Chip-select transaction boundaries

One concept at a time

- SPI transactions need mode, frequency, word size and CS behavior; keep TX/RX buffers valid through completion.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- SPI loopback does not prove communication with a real external peripheral.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 9: The STM32 loopback wiring

One concept at a time

- SPI transactions need mode, frequency, word size and CS behavior; keep TX/RX buffers valid through completion.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Check pin conflicts, including the board ADC pin configuration, before wiring.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 10: The smallest useful example

Excerpt: examples/minimal/src/main.c, line 8

- The slide shows an excerpt only. Open the full examples/minimal/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- Match CPOL, CPHA, word width and maximum frequency to the peripheral protocol.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The wired PC3-PC2 loopback returns match=1. The practical app reports the first mismatched byte if comparison fails.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 11: A practical embedded example

Excerpt: examples/practical/src/main.c, line 8

- The slide shows an excerpt only. Open the full examples/practical/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- Keep chip select asserted for the transaction length required by the device. Check controller support for advanced CS behavior.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The wired PC3-PC2 loopback returns match=1. The practical app reports the first mismatched byte if comparison fails.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- SPI transactions need mode, frequency, word size and CS behavior; keep TX/RX buffers valid through completion.
- A full-duplex transfer clocks a receive bit while sending a transmit bit. Sending dummy bytes can generate clocks for a read.
- Pause at the first operation that can fail. Ask what remains valid if it fails. Check pin conflicts, including the board ADC pin configuration, before wiring.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- SPI transactions need mode, frequency, word size and CS behavior; keep TX/RX buffers valid through completion.
- For CMake, Kconfig and Devicetree changes, compare the source input with the resolved build artifact.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 14: Build and run the example

Target: stm32f4_disco. Set TD_REPO to the absolute repository path

- Run from the configured west workspace. The project README includes complete commands and hardware assumptions. Use a separate build directory when switching targets.
- This route requires hardware or the additional QEMU/MCUboot dependencies. No physical-board execution is claimed.
- For the practical example, change the source path and use a separate build output directory. Do the same for each exercise starter.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 15: What you should observe

Expected behavior, not captured console output

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. The wired PC3-PC2 loopback returns match=1. The practical app reports the first mismatched byte if comparison fails.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- An open MISO can float or hold a level. The TX completion only proves the controller shifted data. Restore the verified loopback or use a real peripheral protocol and independent device response.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: The reference changes the transmit pattern. With PC3 wired to PC2, every returned byte must match at the selected mode and frequency.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: The practical solution increases the block from 64 to 96 bytes and retains the first-mismatch report. Increase only within the controller, stack and test limits.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: An open MISO can float or hold a level. The TX completion only proves the controller shifted data. Restore the verified loopback or use a real peripheral protocol and independent device response.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: The controller must generate clock edges. Dummy transmit bytes provide those clocks while the device returns data.
- Follow-up: An open MISO can float or hold a level. The TX completion only proves the controller shifted data. Restore the verified loopback or use a real peripheral protocol and independent device response.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. The controller must generate clock edges. Dummy transmit bytes provide those clocks while the device returns data.
- The supplied lab loops SPI2 MOSI PC3 to MISO PC2 and uses PB10 as SCK. This checks byte transfer without inventing a sensor protocol. Keep this constraint visible when the next topic adds concurrency or hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 22: References and practical limits

Use the pinned source and the project-specific guide

- Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts
