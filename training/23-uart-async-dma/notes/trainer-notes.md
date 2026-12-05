# UART async API and DMA buffers: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: UART async API and DMA buffers



- Open with the embedded problem: An application changes a transmit buffer while DMA still reads it.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward the asynchronous uart api reports progress through events. a driver may use dma where the hardware and driver support it.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. The asynchronous UART API reports progress through events. A driver may use DMA where the hardware and driver support it.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 23-uart-async-dma. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. An application changes a transmit buffer while DMA still reads it.
- Use the subsequent example as evidence for one behavior at a time. Do not enable competing interrupt and asynchronous ownership on one peripheral.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- A DMA transfer has device/channel setup, source/destination blocks, request routing and completion handling. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- Keep a TX buffer valid and unchanged until completion or abort reports how much transferred. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 6: Keep TX storage alive

One concept at a time

- A DMA transfer has device/channel setup, source/destination blocks, request routing and completion handling.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- No. It reports a valid received range. UART_RX_BUF_RELEASED returns that buffer to the application.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 7: Receive offsets and lengths

One concept at a time

- DMA buffers must remain alive and satisfy alignment/cache requirements until completion or confirmed cancellation.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A receive timeout can report a partial range without releasing the whole buffer.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 8: Request and release RX buffers

One concept at a time

- A completion callback records status and signals a thread; error codes and callback context follow the driver contract.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Do not enable competing interrupt and asynchronous ownership on one peripheral.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 9: DMA memory requirements

One concept at a time

- A ping-pong pipeline processes one buffer while DMA fills another, with explicit ownership at each completion.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A receive timeout can report a partial range without releasing the whole buffer.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 10: The smallest useful example

Excerpt: examples/minimal/src/main.c, line 33

- The slide shows an excerpt only. Open the full examples/minimal/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- Keep a TX buffer valid and unchanged until completion or abort reports how much transferred.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. TX completion precedes buffer reuse. RX reports valid ranges and returns storage on buffer release.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 11: A practical embedded example

Excerpt: examples/practical/src/main.c, line 64

- The slide shows an excerpt only. Open the full examples/practical/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- Supply a spare buffer on UART_RX_BUF_REQUEST. Reuse a receive buffer only after UART_RX_BUF_RELEASED.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. TX completion precedes buffer reuse. RX reports valid ranges and returns storage on buffer release.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- DMA buffers must remain alive and satisfy alignment/cache requirements until completion or confirmed cancellation.
- UART_RX_RDY identifies an offset and length. Several ready events can refer to one driver-owned buffer.
- Pause at the first operation that can fail. Ask what remains valid if it fails. A receive timeout can report a partial range without releasing the whole buffer.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- A completion callback records status and signals a thread; error codes and callback context follow the driver contract.
- For CMake, Kconfig and Devicetree changes, compare the source input with the resolved build artifact.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 14: Build and run the example

Target: stm32f4_disco. Set TD_REPO to the absolute repository path

- Run from the configured west workspace. The project README includes complete commands and hardware assumptions. Use a separate build directory when switching targets.
- This route requires hardware or the additional QEMU/MCUboot dependencies. No physical-board execution is claimed.
- For the practical example, change the source path and use a separate build output directory. Do the same for each exercise starter.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 15: What you should observe

Expected behavior, not captured console output

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. TX completion precedes buffer reuse. RX reports valid ranges and returns storage on buffer release.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- RX_RDY reports a range and may occur several times per buffer. Only RX_BUF_RELEASED returns the buffer. The reference pool marks release there and supplies spare buffers on request.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Change the persistent TX string, start the transfer and wait for TX_DONE or TX_ABORTED before editing it again. A pointer to a returned local array is invalid.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Slow the copied-chunk consumer and check the existing dropped and errors counters. A rejected queue put drops its copied chunk, while the DMA buffer remains owned by the driver until release.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: RX_RDY reports a range and may occur several times per buffer. Only RX_BUF_RELEASED returns the buffer. The reference pool marks release there and supplies spare buffers on request.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: No. It reports a valid received range. UART_RX_BUF_RELEASED returns that buffer to the application.
- Follow-up: RX_RDY reports a range and may occur several times per buffer. Only RX_BUF_RELEASED returns the buffer. The reference pool marks release there and supplies spare buffers on request.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. No. It reports a valid received range. UART_RX_BUF_RELEASED returns that buffer to the application.
- DMA needs accessible memory, suitable alignment and correct cache handling. The asynchronous API alone does not guarantee a DMA implementation. Keep this constraint visible when the next topic adds concurrency or hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## Slide 22: References and practical limits

Use the pinned source and the project-specific guide

- Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst
