# Device model and driver instances: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: Device model and driver instances



- Open with the embedded problem: Two identical peripherals need separate state but should share one implementation.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward a zephyr device connects an api table, constant configuration, mutable runtime data, and initialization.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. A Zephyr device connects an API table, constant configuration, mutable runtime data, and initialization.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 08-device-model. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. Two identical peripherals need separate state but should share one implementation.
- Use the subsequent example as evidence for one behavior at a time. Share implementation functions, while keeping per-instance runtime data separate.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- A device object links a configured hardware instance to driver state and API; readiness reflects initialization success. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- config describes fixed instance properties. data holds state that changes while the program runs. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst

## Slide 6: Constant configuration and live data

One concept at a time

- A device object links a configured hardware instance to driver state and API; readiness reflects initialization success.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- The data pointer. The config pointer normally refers to constant instance configuration.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst

## Slide 7: The API function table

One concept at a time

- Immutable configuration holds instance parameters; mutable data holds state; an API table exposes operations.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Preserve output values when a read fails and document error codes.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst

## Slide 8: Register each device instance

One concept at a time

- Device definition macros generate instance objects and initialization metadata for enabled nodes.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Share implementation functions, while keeping per-instance runtime data separate.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst

## Slide 9: Check initialization success

One concept at a time

- DT_DRV_COMPAT selects matching instances and foreach macros generate one object per enabled instance.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Preserve output values when a read fails and document error codes.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst

## Slide 10: The smallest useful example

Excerpt: examples/minimal/src/td_counter.c, line 7

- The slide shows an excerpt only. Open the full examples/minimal/src/td_counter.c and inspect its inputs, declarations, target usage or execution behavior.
- config describes fixed instance properties. data holds state that changes while the program runs.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The minimal counter starts at 7. The practical app demonstrates independent device values 10 and 100.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst

## Slide 11: A practical embedded example

Excerpt: examples/practical/src/demo_driver.c, line 42

- The slide shows an excerpt only. Open the full examples/practical/src/demo_driver.c and inspect its inputs, declarations, target usage or execution behavior.
- DEVICE_DT_INST_DEFINE registers an instance. DT_INST_FOREACH_STATUS_OKAY expands the definition for enabled matching nodes.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The minimal counter starts at 7. The practical app demonstrates independent device values 10 and 100.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- Immutable configuration holds instance parameters; mutable data holds state; an API table exposes operations.
- The API table stores function pointers. The public wrapper dispatches the request to the implementation.
- Pause at the first operation that can fail. Ask what remains valid if it fails. Preserve output values when a read fails and document error codes.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- Device definition macros generate instance objects and initialization metadata for enabled nodes.
- For CMake, Kconfig and Devicetree changes, compare the source input with the resolved build artifact.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst

## Slide 14: Build and run the example

Target: native_sim/native/64. Set TD_REPO to the absolute repository path

- Run from the configured west workspace. The project README includes complete commands and hardware assumptions. Use a separate build directory when switching targets.
- The native route was selected for portable software behavior.
- For the practical example, change the source path and use a separate build output directory. Do the same for each exercise starter.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst

## Slide 15: What you should observe

Expected behavior, not captured console output

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. The minimal counter starts at 7. The practical app demonstrates independent device values 10 and 100.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- Guard a NULL output pointer before taking the data lock or writing through it, then return -EINVAL. The corrected minimal driver includes this guard. Its existing state remains untouched on failure.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Change the minimal td0 initial-value to 9. The solution also updates the demonstration check from 7 to 9 so the app still reflects its intended result.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: The practical driver already exposes checked read and write operations. The reference writes 42 to device A and reads device B independently. Trace wrapper, API table, instance data and return code.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Guard a NULL output pointer before taking the data lock or writing through it, then return -EINVAL. The corrected minimal driver includes this guard. Its existing state remains untouched on failure.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: The data pointer. The config pointer normally refers to constant instance configuration.
- Follow-up: Guard a NULL output pointer before taking the data lock or writing through it, then return -EINVAL. The corrected minimal driver includes this guard. Its existing state remains untouched on failure.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. The data pointer. The config pointer normally refers to constant instance configuration.
- device_is_ready checks initialization success. It does not prove that an external sensor is connected or healthy. Keep this constraint visible when the next topic adds concurrency or hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst

## Slide 22: References and practical limits

Use the pinned source and the project-specific guide

- Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst
