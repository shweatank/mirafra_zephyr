# ADC sampling and conversion: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: ADC sampling and conversion



- Open with the embedded problem: A raw ADC number is treated as a voltage without considering the configured scale.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward an adc converts an analog input into a digital sample according to its reference, gain, resolution and acquisition settings.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. An ADC converts an analog input into a digital sample according to its reference, gain, resolution and acquisition settings.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 27-adc. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. A raw ADC number is treated as a voltage without considering the configured scale.
- Use the subsequent example as evidence for one behavior at a time. Do not drive PA1 above the allowed MCU input voltage.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- ADC channels need gain, reference, acquisition time and input selection appropriate to the analog source. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- Configure a channel and a sequence before reading. adc_dt_spec can carry channel configuration from Devicetree. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 6: Configure channel and sequence

One concept at a time

- ADC channels need gain, reference, acquisition time and input selection appropriate to the analog source.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- No. It reports raw counts. Convert using the configured reference, gain and resolution.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 7: Counts need a voltage scale

One concept at a time

- ADC channels need gain, reference, acquisition time and input selection appropriate to the analog source.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Voltage conversion can be unavailable if the driver cannot supply a valid reference value. Check its return code.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 8: The PA1 input connection

One concept at a time

- ADC channels need gain, reference, acquisition time and input selection appropriate to the analog source.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Do not drive PA1 above the allowed MCU input voltage.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 9: Noise and measurement accuracy

One concept at a time

- ADC channels need gain, reference, acquisition time and input selection appropriate to the analog source.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Voltage conversion can be unavailable if the driver cannot supply a valid reference value. Check its return code.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 10: The smallest useful example

Excerpt: examples/minimal/src/main.c, line 13

- The slide shows an excerpt only. Open the full examples/minimal/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- Configure a channel and a sequence before reading. adc_dt_spec can carry channel configuration from Devicetree.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The app prints raw counts, conversion return code, and millivolts when conversion succeeds. Compare against a meter.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 11: A practical embedded example

Excerpt: examples/practical/src/main.c, line 16

- The slide shows an excerpt only. Open the full examples/practical/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- The supplied lab reads ADC1 channel 1 on PA1. Keep the voltage within the board input limits and share ground.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The app prints raw counts, conversion return code, and millivolts when conversion succeeds. Compare against a meter.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- ADC channels need gain, reference, acquisition time and input selection appropriate to the analog source.
- Resolution describes the number of digital levels. Reference and gain define the voltage scale.
- Pause at the first operation that can fail. Ask what remains valid if it fails. Voltage conversion can be unavailable if the driver cannot supply a valid reference value. Check its return code.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- ADC channels need gain, reference, acquisition time and input selection appropriate to the analog source.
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

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. The app prints raw counts, conversion return code, and millivolts when conversion succeeds. Compare against a meter.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- Use the configured ADC parameters through adc_raw_to_millivolts_dt and check its return code. If conversion is unsupported, report raw counts plus the missing reference information.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Apply ground, then a measured safe input. Record raw counts, configured resolution, reference assumptions and conversion return. Expected ideal values depend on the actual reference.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: The practical reference accumulates eight samples in int32_t, averages the raw values and calls adc_raw_to_millivolts_dt. Compare its result and noise spread with individual readings.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Use the configured ADC parameters through adc_raw_to_millivolts_dt and check its return code. If conversion is unsupported, report raw counts plus the missing reference information.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: No. It reports raw counts. Convert using the configured reference, gain and resolution.
- Follow-up: Use the configured ADC parameters through adc_raw_to_millivolts_dt and check its return code. If conversion is unsupported, report raw counts plus the missing reference information.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. No. It reports raw counts. Convert using the configured reference, gain and resolution.
- Oversampling and filtering can reduce some noise. They do not remove offset, reference error or invalid analog wiring. Keep this constraint visible when the next topic adds concurrency or hardware.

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
