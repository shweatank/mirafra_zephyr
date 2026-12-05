# GDB, faults and root-cause analysis: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: GDB, faults and root-cause analysis



- Open with the embedded problem: A board resets intermittently and the last console line does not identify the cause.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward debugging connects an observed failure to the execution state and the input that caused it.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. Debugging connects an observed failure to the execution state and the input that caused it.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 38-debugging. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. A board resets intermittently and the last console line does not identify the cause.
- Use the subsequent example as evidence for one behavior at a time. A reset may come from a watchdog, software request, power loss or fault. Collect reset-cause evidence.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- Use the board runner and exact ELF; a probe connection alone does not prove the flashed image matches the source. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- Keep the matching ELF and build configuration. Symbols from a different image can mislead the investigation. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 6: Keep the matching symbols

One concept at a time

- Use the board runner and exact ELF; a probe connection alone does not prove the flashed image matches the source.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- The exact firmware ELF and build identity, plus available register state and a reproducible trigger.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 7: Stop at the first wrong state

One concept at a time

- Watchpoints catch accesses with limited hardware resources; optimization can remove source-level variables.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Native execution cannot validate a physical ST-LINK or OpenOCD session.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 8: Read the fault registers

One concept at a time

- Thread-aware views depend on debugger/RTOS integration; inspect stacks and blocked objects to explain scheduling.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A reset may come from a watchdog, software request, power loss or fault. Collect reset-cause evidence.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 9: Control the fault trigger

One concept at a time

- Stack diagnostics measure configured/observed usage, not every future path; include worst-case interrupts and logging.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Native execution cannot validate a physical ST-LINK or OpenOCD session.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 10: The smallest useful example

Excerpt: examples/minimal/src/main.c, line 8

- The slide shows an excerpt only. Open the full examples/minimal/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- Keep the matching ELF and build configuration. Symbols from a different image can mislead the investigation.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The safe app prints reading=31000 alarm=1. Fatal injection is opt-in and intentionally terminates the simulator.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 11: A practical embedded example

Excerpt: examples/practical/src/main.c, line 7

- The slide shows an excerpt only. Open the full examples/practical/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- For a fault, record PC, LR, stack pointer and architecture fault registers before guessing at the cause.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. The safe app prints reading=31000 alarm=1. Fatal injection is opt-in and intentionally terminates the simulator.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- Watchpoints catch accesses with limited hardware resources; optimization can remove source-level variables.
- Use breakpoints to stop at a relevant boundary, inspect arguments, and follow the first incorrect state.
- Pause at the first operation that can fail. Ask what remains valid if it fails. Native execution cannot validate a physical ST-LINK or OpenOCD session.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- Thread-aware views depend on debugger/RTOS integration; inspect stacks and blocked objects to explain scheduling.
- For CMake, Kconfig and Devicetree changes, compare the source input with the resolved build artifact.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 14: Build and run the example

Target: native_sim/native/64. Set TD_REPO to the absolute repository path

- Run from the configured west workspace. The project README includes complete commands and hardware assumptions. Use a separate build directory when switching targets.
- The native route was selected for portable software behavior.
- For the practical example, change the source path and use a separate build output directory. Do the same for each exercise starter.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 15: What you should observe

Expected behavior, not captured console output

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. The safe app prints reading=31000 alarm=1. Fatal injection is opt-in and intentionally terminates the simulator.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- Match the failing image build identity to its ELF before symbolization. Preserve PC/LR/SP and architecture fault status. Reproduce the first incorrect operation instead of interpreting an unrelated symbol map.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Run the native ELF/executable under a compatible GDB, break at policy_input, inspect reading=31000 and the call stack. On STM32 use west debug with the matching probe and ELF.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Pass `-- -DEXTRA_CONF_FILE=fatal.conf` when building the practical app. Run it in an isolated native session and expect k_panic to terminate with a fatal report. A successful nonzero fatal result is the intended observation.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Match the failing image build identity to its ELF before symbolization. Preserve PC/LR/SP and architecture fault status. Reproduce the first incorrect operation instead of interpreting an unrelated symbol map.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: The exact firmware ELF and build identity, plus available register state and a reproducible trigger.
- Follow-up: Match the failing image build identity to its ELF before symbolization. Preserve PC/LR/SP and architecture fault status. Reproduce the first incorrect operation instead of interpreting an unrelated symbol map.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. The exact firmware ELF and build identity, plus available register state and a reproducible trigger.
- Fault injection should be deliberate and isolated. The supplied default application avoids the fatal path until explicitly enabled. Keep this constraint visible when the next topic adds concurrency or hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 22: References and practical limits

Use the pinned source and the project-specific guide

- Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst
