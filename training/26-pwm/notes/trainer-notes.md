# PWM and LED brightness: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: PWM and LED brightness



- Open with the embedded problem: A product needs adjustable LED brightness instead of only on and off.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward pwm repeats a digital pulse with a selected period and active duration.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. PWM repeats a digital pulse with a selected period and active duration.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 26-pwm. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. A product needs adjustable LED brightness instead of only on and off.
- Use the subsequent example as evidence for one behavior at a time. Human brightness perception is nonlinear. A linear duty ramp does not guarantee a perceptually linear fade.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- PWM APIs use a channel period and pulse width; physical behavior depends on polarity and controller resolution. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- Duty cycle is pulse duration divided by period. Keep pulse duration between zero and the period. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 6: Period, pulse and duty cycle

One concept at a time

- PWM APIs use a channel period and pulse width; physical behavior depends on polarity and controller resolution.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- 250 microseconds. The frequency is 1 kHz.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 7: Frequency and resolution

One concept at a time

- PWM APIs use a channel period and pulse width; physical behavior depends on polarity and controller resolution.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A successful API return needs waveform confirmation on real hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 8: Select a timer channel

One concept at a time

- PWM APIs use a channel period and pulse width; physical behavior depends on polarity and controller resolution.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Human brightness perception is nonlinear. A linear duty ramp does not guarantee a perceptually linear fade.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 9: One owner for the PWM pin

One concept at a time

- PWM APIs use a channel period and pulse width; physical behavior depends on polarity and controller resolution.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A successful API return needs waveform confirmation on real hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 10: The smallest useful example

Excerpt: examples/minimal/src/main.c, line 7

- The slide shows an excerpt only. Open the full examples/minimal/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- Duty cycle is pulse duration divided by period. Keep pulse duration between zero and the period.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. PD12 receives a 1 kHz PWM waveform. The minimal duty is 25 percent and the practical fade changes pulse duration.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 11: A practical embedded example

Excerpt: examples/practical/src/main.c, line 7

- The slide shows an excerpt only. Open the full examples/practical/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- Use a pwm_dt_spec to select the timer channel and polarity from Devicetree.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. PD12 receives a 1 kHz PWM waveform. The minimal duty is 25 percent and the practical fade changes pulse duration.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- PWM APIs use a channel period and pulse width; physical behavior depends on polarity and controller resolution.
- Frequency is the reciprocal of the period. Changing frequency can change timer resolution and peripheral limits.
- Pause at the first operation that can fail. Ask what remains valid if it fails. A successful API return needs waveform confirmation on real hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- PWM APIs use a channel period and pulse width; physical behavior depends on polarity and controller resolution.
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

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. PD12 receives a 1 kHz PWM waveform. The minimal duty is 25 percent and the practical fade changes pulse duration.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- Reserve TIM4 CH1/PD12 for PWM. Remove GPIO writes to PD12 and check the resolved pinctrl. A pin can only implement the selected hardware function at one time.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: At period 1 ms, use pulse 250 us for 25 percent duty. The supplied minimal reference already implements it. Measure period and active width with a scope.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: The practical reference produces 21 bounded steps, waits 50 ms between steps and returns at zero duty. A separate thread can continue while the fade sleeps.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Reserve TIM4 CH1/PD12 for PWM. Remove GPIO writes to PD12 and check the resolved pinctrl. A pin can only implement the selected hardware function at one time.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: 250 microseconds. The frequency is 1 kHz.
- Follow-up: Reserve TIM4 CH1/PD12 for PWM. Remove GPIO writes to PD12 and check the resolved pinctrl. A pin can only implement the selected hardware function at one time.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. 250 microseconds. The frequency is 1 kHz.
- The STM32 lab uses TIM4 channel 1 on PD12. PWM owns that pin, so a GPIO driver must not also control it. Keep this constraint visible when the next topic adds concurrency or hardware.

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
