# Power management and production checks: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: Power management and production checks



- Open with the embedded problem: A device sleeps in software but still draws excessive current from active peripherals.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward system power management selects supported cpu power states. device power management controls individual device activity.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/pm/index.rst

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. System power management selects supported CPU power states. Device power management controls individual device activity.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 39-power-production. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/pm/index.rst

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. A device sleeps in software but still draws excessive current from active peripherals.
- Use the subsequent example as evidence for one behavior at a time. Do not claim a current saving from a simulator state transition.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/pm/index.rst

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- Idle can select supported power states; entering them depends on policy, enabled devices and wake constraints. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/pm/index.rst

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- A blocked application can allow idle time. The actual CPU state depends on the board policy and wake constraints. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/pm/index.rst

## Slide 6: Create an idle opportunity

One concept at a time

- Idle can select supported power states; entering them depends on policy, enabled devices and wake constraints.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- No. It proves the software state transition. The driver, board circuitry and physical measurements establish the current effect.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/pm/index.rst

## Slide 7: Balance runtime PM operations

One concept at a time

- System PM concerns the CPU/system state; device PM suspends/resumes specific peripherals.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Debug probes, console UARTs and board LEDs can affect measured current.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/pm/index.rst

## Slide 8: Verify the real wake path

One concept at a time

- Runtime PM balances usage references; every successful get needs a matching put.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Do not claim a current saving from a simulator state transition.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/pm/index.rst

## Slide 9: Bound recovery and measure margins

One concept at a time

- A wake source must remain powered/routed through the selected sleep state; a configured GPIO IRQ may be insufficient.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Debug probes, console UARTs and board LEDs can affect measured current.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/pm/index.rst

## Slide 10: The smallest useful example

Excerpt: examples/minimal/src/main.c, line 2

- The slide shows an excerpt only. Open the full examples/minimal/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- A blocked application can allow idle time. The actual CPU state depends on the board policy and wake constraints.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The practical runtime-PM device returns 42 and reports suspended after balanced transactions. Physical power remains a board test.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/pm/index.rst

## Slide 11: A practical embedded example

Excerpt: examples/practical/src/main.c, line 5

- The slide shows an excerpt only. Open the full examples/practical/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- Verify wake sources and device-resume behavior. A software suspended state does not prove a power rail changed.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The practical runtime-PM device returns 42 and reports suspended after balanced transactions. Physical power remains a board test.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/pm/index.rst

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- System PM concerns the CPU/system state; device PM suspends/resumes specific peripherals.
- Runtime PM balances device get and put operations around activity. Propagate failures while keeping usage counts balanced.
- Pause at the first operation that can fail. Ask what remains valid if it fails. Debug probes, console UARTs and board LEDs can affect measured current.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/pm/index.rst

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- Runtime PM balances usage references; every successful get needs a matching put.
- For CMake, Kconfig and Devicetree changes, compare the source input with the resolved build artifact.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/pm/index.rst

## Slide 14: Build and run the example

Target: native_sim/native/64. Set TD_REPO to the absolute repository path

- Run from the configured west workspace. The project README includes complete commands and hardware assumptions. Use a separate build directory when switching targets.
- The native route was selected for portable software behavior.
- For the practical example, change the source path and use a separate build output directory. Do the same for each exercise starter.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/pm/index.rst

## Slide 15: What you should observe

Expected behavior, not captured console output

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. The practical runtime-PM device returns 42 and reports suspended after balanced transactions. Physical power remains a board test.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/pm/index.rst

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- Check whether the PM callback actually disables clocks or controls the physical power rail. Measure current with board LEDs, probe and console effects documented. A state flag alone is insufficient.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/pm/index.rst

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: The baseline performs 1000 us of bounded busy work, then sleeps for two seconds. Compare this activity schedule, but do not infer physical current from simulation.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/pm/index.rst

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Exercise the device get/read/put path with an injected read failure. Verify every successful get has a matching put and that the final software PM state returns to suspended.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/pm/index.rst

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Check whether the PM callback actually disables clocks or controls the physical power rail. Measure current with board LEDs, probe and console effects documented. A state flag alone is insufficient.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/pm/index.rst

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: No. It proves the software state transition. The driver, board circuitry and physical measurements establish the current effect.
- Follow-up: Check whether the PM callback actually disables clocks or controls the physical power rail. Measure current with board LEDs, probe and console effects documented. A state flag alone is insufficient.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/pm/index.rst

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. No. It proves the software state transition. The driver, board circuitry and physical measurements establish the current effect.
- Production readiness includes bounded recovery, update handling, diagnostics and measured resource margins under realistic load. Keep this constraint visible when the next topic adds concurrency or hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/pm/index.rst

## Slide 22: References and practical limits

Use the pinned source and the project-specific guide

- Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/pm/index.rst

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/pm/index.rst
