# UART polling and interrupt I/O: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: UART polling and interrupt I/O



- Open with the embedded problem: A polling receive loop consumes CPU time while waiting for serial bytes.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward uart sends serial bytes. polling checks readiness directly, while interrupt i/o reacts when the peripheral needs attention.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. UART sends serial bytes. Polling checks readiness directly, while interrupt I/O reacts when the peripheral needs attention.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 22-uart-poll-irq. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. A polling receive loop consumes CPU time while waiting for serial bytes.
- Use the subsequent example as evidence for one behavior at a time. Do not attach RS-232 voltage levels to STM32 TTL pins.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- UART polling is simple but blocking; IRQ and async modes require their distinct buffer/callback contracts. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- Match baud rate, data bits, stop bits and parity between peers. Cross TX to RX and share ground. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst

## Slide 6: Agree on serial settings

One concept at a time

- UART polling is simple but blocking; IRQ and async modes require their distinct buffer/callback contracts.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- No. Assign one owner or introduce a deliberate multiplexer with a defined framing protocol.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst

## Slide 7: Polling input and output

One concept at a time

- UART polling is simple but blocking; IRQ and async modes require their distinct buffer/callback contracts.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Multiple readers of the same UART can consume each other's bytes.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst

## Slide 8: Service the interrupt FIFO

One concept at a time

- UART polling is simple but blocking; IRQ and async modes require their distinct buffer/callback contracts.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Do not attach RS-232 voltage levels to STM32 TTL pins.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst

## Slide 9: Give the peripheral one owner

One concept at a time

- UART polling is simple but blocking; IRQ and async modes require their distinct buffer/callback contracts.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Multiple readers of the same UART can consume each other's bytes.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst

## Slide 10: The smallest useful example

Excerpt: examples/minimal/src/main.c, line 14

- The slide shows an excerpt only. Open the full examples/minimal/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- Match baud rate, data bits, stop bits and parity between peers. Cross TX to RX and share ground.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. A terminal receives the greeting. The IRQ example reports bytes without a polling receive loop.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst

## Slide 11: A practical embedded example

Excerpt: examples/practical/src/main.c, line 35

- The slide shows an excerpt only. Open the full examples/practical/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- An interrupt callback updates IRQ state and services the peripheral FIFO until the relevant condition is handled.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. A terminal receives the greeting. The IRQ example reports bytes without a polling receive loop.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- UART polling is simple but blocking; IRQ and async modes require their distinct buffer/callback contracts.
- uart_poll_in reports whether a byte was available. uart_poll_out can wait while the transmitter becomes ready.
- Pause at the first operation that can fail. Ask what remains valid if it fails. Multiple readers of the same UART can consume each other's bytes.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- UART polling is simple but blocking; IRQ and async modes require their distinct buffer/callback contracts.
- For CMake, Kconfig and Devicetree changes, compare the source input with the resolved build artifact.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst

## Slide 14: Build and run the example

Target: stm32f4_disco. Set TD_REPO to the absolute repository path

- Run from the configured west workspace. The project README includes complete commands and hardware assumptions. Use a separate build directory when switching targets.
- This route requires hardware or the additional QEMU/MCUboot dependencies. No physical-board execution is claimed.
- For the practical example, change the source path and use a separate build output directory. Do the same for each exercise starter.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst

## Slide 15: What you should observe

Expected behavior, not captured console output

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. A terminal receives the greeting. The IRQ example reports bytes without a polling receive loop.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- Disable shell, console, logging backends and other consumers of the laboratory UART, or move the lab to another verified instance. The provided project disables console ownership.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Change the greeting bytes in persistent storage and keep the configured 115200 8N1 terminal. Trace uart_poll_out for each transmitted byte.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: The IRQ callback drains RX into a bounded queue. Add the reporting count in the consumer context and account for rejected queue puts. Inspect state through a debugger when the console is disabled.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Disable shell, console, logging backends and other consumers of the laboratory UART, or move the lab to another verified instance. The provided project disables console ownership.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: No. Assign one owner or introduce a deliberate multiplexer with a defined framing protocol.
- Follow-up: Disable shell, console, logging backends and other consumers of the laboratory UART, or move the lab to another verified instance. The provided project disables console ownership.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. No. Assign one owner or introduce a deliberate multiplexer with a defined framing protocol.
- Use a separate UART instance or disable console consumers when a laboratory application owns the console UART. Keep this constraint visible when the next topic adds concurrency or hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst

## Slide 22: References and practical limits

Use the pinned source and the project-specific guide

- Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
