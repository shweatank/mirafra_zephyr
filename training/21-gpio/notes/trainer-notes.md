# GPIO, buttons and interrupts: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: GPIO, buttons and interrupts



- Open with the embedded problem: A mechanical button creates several electrical edges for one press.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward gpio controls or reads a digital pin. a gpio interrupt reports an edge or level through a callback.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. GPIO controls or reads a digital pin. A GPIO interrupt reports an edge or level through a callback.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 21-gpio. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. A mechanical button creates several electrical edges for one press.
- Use the subsequent example as evidence for one behavior at a time. Logical active and physical high differ for an active-low signal.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- GPIO configuration includes logical polarity; input reads and output writes must match the selected pin flags. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- A gpio_dt_spec carries the controller, pin and flags from Devicetree. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 6: Read the GPIO specification

One concept at a time

- GPIO configuration includes logical polarity; input reads and output writes must match the selected pin flags.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- The logical active state. The physical level follows the GPIO_ACTIVE_LOW or GPIO_ACTIVE_HIGH flag.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 7: Configure polarity and direction

One concept at a time

- An edge ISR only schedules delayed work; the worker samples the stable level after a debounce interval.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- The STM32F407 board aliases map led0 to PD12 and sw0 to PA0 in the pinned source.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 8: Keep the callback short

One concept at a time

- An edge ISR only schedules delayed work; the worker samples the stable level after a debounce interval.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Logical active and physical high differ for an active-low signal.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 9: Debounce in a worker

One concept at a time

- An edge ISR only schedules delayed work; the worker samples the stable level after a debounce interval.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- The STM32F407 board aliases map led0 to PD12 and sw0 to PA0 in the pinned source.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 10: The smallest useful example

Excerpt: examples/minimal/src/main.c, line 5

- The slide shows an excerpt only. Open the full examples/minimal/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- A gpio_dt_spec carries the controller, pin and flags from Devicetree.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. PD12 blinks. A debounced PA0 press produces one accepted event after the input settles.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 11: A practical embedded example

Excerpt: examples/practical/src/main.c, line 56

- The slide shows an excerpt only. Open the full examples/practical/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- A GPIO callback runs in interrupt context. Submit work to debounce and process the event.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. PD12 blinks. A debounced PA0 press produces one accepted event after the input settles.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- An edge ISR only schedules delayed work; the worker samples the stable level after a debounce interval.
- Configure the pin before use. _dt helpers apply the declared active polarity.
- Pause at the first operation that can fail. Ask what remains valid if it fails. The STM32F407 board aliases map led0 to PD12 and sw0 to PA0 in the pinned source.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- An edge ISR only schedules delayed work; the worker samples the stable level after a debounce interval.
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

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. PD12 blinks. A debounced PA0 press produces one accepted event after the input settles.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- In the callback call k_work_reschedule on persistent delayable work. In its handler read the settled pin and decide whether to accept the press. Never call k_msleep in the ISR.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Change the blink interval to 250 ms. For hardware selection, the supplied solution overlay sets led0 to orange_led_3, which resolves to PD13.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Maintain one ISR-safe raw-edge counter and one worker-owned accepted-press counter. A stable quiet interval produces one accepted event. Record both counts after several presses.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: In the callback call k_work_reschedule on persistent delayable work. In its handler read the settled pin and decide whether to accept the press. Never call k_msleep in the ISR.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: The logical active state. The physical level follows the GPIO_ACTIVE_LOW or GPIO_ACTIVE_HIGH flag.
- Follow-up: In the callback call k_work_reschedule on persistent delayable work. In its handler read the settled pin and decide whether to accept the press. Never call k_msleep in the ISR.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. The logical active state. The physical level follows the GPIO_ACTIVE_LOW or GPIO_ACTIVE_HIGH flag.
- Rescheduling delayable work after each edge can wait for a quiet interval. Confirm the electrical polarity and pull configuration. Keep this constraint visible when the next topic adds concurrency or hardware.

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
