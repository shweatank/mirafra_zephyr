# Custom STM32F407 UART driver: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: Custom STM32F407 UART driver



- Open with the embedded problem: We want to see how clock rate, baud configuration and RX interrupts form a reusable UART driver.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward this teaching module provides a private supervisor api backed by direct stm32f407 usart2 register access.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. This teaching module provides a private supervisor API backed by direct STM32F407 USART2 register access.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 29-custom-uart. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. We want to see how clock rate, baud configuration and RX interrupts form a reusable UART driver.
- Use the subsequent example as evidence for one behavior at a time. This private driver does not implement all Zephyr UART subsystem operations or DMA.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- Immutable configuration holds instance parameters; mutable data holds state; an API table exposes operations. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- USART2 uses PA2 for TX and PA3 for RX with the required alternate function. The APB clock rate affects the baud divisor. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 6: Pins and peripheral clock

One concept at a time

- Immutable configuration holds instance parameters; mutable data holds state; an API table exposes operations.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- No. It is a deliberately limited private API. Its README documents supported operations and missing features.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 7: Calculate the baud divisor

One concept at a time

- Device definition macros generate instance objects and initialization metadata for enabled nodes.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- For a physical loopback join PA2 to PA3. Use compatible 3.3 V logic and a common ground for an external peer.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 8: Status, errors and receive data

One concept at a time

- DT_DRV_COMPAT selects matching instances and foreach macros generate one object per enabled instance.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- This private driver does not implement all Zephyr UART subsystem operations or DMA.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 9: Private API and ownership

One concept at a time

- A driver source must actually be compiled and its Kconfig enabled; a devicetree binding alone does not link code.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- For a physical loopback join PA2 to PA3. Use compatible 3.3 V logic and a common ground for an external peer.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 10: The smallest useful example

Excerpt: examples/minimal/module/drivers/td_uart_hw.c, line 6

- The slide shows an excerpt only. Open the full examples/minimal/module/drivers/td_uart_hw.c and inspect its inputs, declarations, target usage or execution behavior.
- USART2 uses PA2 for TX and PA3 for RX with the required alternate function. The APB clock rate affects the baud divisor.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The echo lab returns input. The PA2-PA3 loopback lab validates its transmitted pattern through the private API.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 11: A practical embedded example

Excerpt: examples/practical/module/drivers/td_uart_stm32f407.c, line 253

- The slide shows an excerpt only. Open the full examples/practical/module/drivers/td_uart_stm32f407.c and inspect its inputs, declarations, target usage or execution behavior.
- Read status and data in the documented sequence. RX error handling and buffer overflow need explicit counters and policy.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The echo lab returns input. The PA2-PA3 loopback lab validates its transmitted pattern through the private API.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- Device definition macros generate instance objects and initialization metadata for enabled nodes.
- For this driver OVER8 is zero. BRR approximates peripheral clock divided by baud, subject to divisor range and error checks.
- Pause at the first operation that can fail. Ask what remains valid if it fails. For a physical loopback join PA2 to PA3. Use compatible 3.3 V logic and a common ground for an external peer.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- DT_DRV_COMPAT selects matching instances and foreach macros generate one object per enabled instance.
- For CMake, Kconfig and Devicetree changes, compare the source input with the resolved build artifact.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 14: Build and run the example

Target: stm32f4_disco. Set TD_REPO to the absolute repository path

- Run from the configured west workspace. The project README includes complete commands and hardware assumptions. Use a separate build directory when switching targets.
- This route requires hardware or the additional QEMU/MCUboot dependencies. No physical-board execution is claimed.
- For the practical example, change the source path and use a separate build output directory. Do the same for each exercise starter.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 15: What you should observe

Expected behavior, not captured console output

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. The echo lab returns input. The PA2-PA3 loopback lab validates its transmitted pattern through the private API.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- Use clock_control_get_rate on the USART peripheral clock source. The CPU core clock can differ from APB1. The supplied module keeps the baud calculation helper separate so its input and range checks can be tested.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Modify only the echo greeting, then trace the private API wrapper, driver TX operation, hardware try_tx helper and USART data register write. Keep the buffer lifetime valid.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: For OVER8=0, BRR approximates PCLK/baud. For an illustrative PCLK=42 MHz and baud=115200, rounding yields 365 and actual baud about 115068.5. Read the real PCLK and enforce the driver error limit before using this result.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Use clock_control_get_rate on the USART peripheral clock source. The CPU core clock can differ from APB1. The supplied module keeps the baud calculation helper separate so its input and range checks can be tested.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: No. It is a deliberately limited private API. Its README documents supported operations and missing features.
- Follow-up: Use clock_control_get_rate on the USART peripheral clock source. The CPU core clock can differ from APB1. The supplied module keeps the baud calculation helper separate so its input and range checks can be tested.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. No. It is a deliberately limited private API. Its README documents supported operations and missing features.
- Keep the private API distinct from the standard Zephyr UART subsystem. Disable stock USART2 ownership and console conflicts. Keep this constraint visible when the next topic adds concurrency or hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 22: References and practical limits

Use the pinned source and the project-specific guide

- Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts
- Reference: https://www.st.com/resource/en/reference_manual/rm0090-stm32f407-advanced-armbased-32bit-mcus-stmicroelectronics.pdf

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts
