# Logging, printk and diagnostics: trainer notes

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Slide 1: Logging, printk and diagnostics



- Open with the embedded problem: A timing bug disappears when many synchronous debug prints are added.
- Ask learners to describe any similar failure they have seen. The session targets basic-C learners, and this module builds toward diagnostics expose internal behavior. zephyr logging adds levels, modules and configurable processing and backends.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 2: What you will learn

Prerequisite: basic C and the earlier lessons in the roadmap

- Spend a few minutes checking the prerequisite vocabulary. Diagnostics expose internal behavior. Zephyr logging adds levels, modules and configurable processing and backends.
- Have learners locate examples/minimal, examples/practical, exercises and solutions in 30-logging. Ask them to keep the answer folders closed until they have made a prediction.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 3: The embedded problem

Begin with the behavior the product needs

- Discuss a concrete trigger, then ask what the application must guarantee. A timing bug disappears when many synchronous debug prints are added.
- Use the subsequent example as evidence for one behavior at a time. A missing debug message can mean a compile-time filter removed it.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 4: The idea in simple words

Separate the real definition from the analogy

- Explain the definition before naming APIs. The analogy is a teaching aid and does not define scheduling, ownership or hardware semantics.
- printk is a simple output facility; logging adds module levels, backends and buffering choices. Ask a learner to explain where the analogy stops matching the implementation.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 5: How the pieces connect

Conceptual flow, not a measured timing trace

- Walk through the diagram in order. Have learners identify the owner or execution context at each boundary.
- Use a named log module and choose error, warning, information or debug level according to the event. Connect the terms to the corresponding code and files before introducing the next concept.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 6: Choose module and severity

One concept at a time

- printk is a simple output facility; logging adds module levels, backends and buffering choices.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- Yes. Formatting, buffering and transport consume time and memory. Measure under a documented logging configuration.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 7: Direct and deferred output

One concept at a time

- Deferred logging moves formatting/transport work, but buffers can fill and timing behavior changes.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A pointer logged for deferred processing must remain valid under the selected API contract.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 8: Record useful bounded evidence

One concept at a time

- Assertions catch violated assumptions and enter fatal handling; production failure policy must be defined.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A missing debug message can mean a compile-time filter removed it.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 9: Measure with the real log mode

One concept at a time

- Use the board runner and exact ELF; a probe connection alone does not prove the flashed image matches the source.
- Teaching move: ask learners to point to the matching object, configuration or API in the complete example. Explain what changes before and after the operation.
- A pointer logged for deferred processing must remain valid under the selected API contract.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 10: The smallest useful example

Excerpt: examples/minimal/src/main.c, line 6

- The slide shows an excerpt only. Open the full examples/minimal/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- Use a named log module and choose error, warning, information or debug level according to the event.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. Information, debug and warning messages follow configured filtering. Diagnostics reports counters and stack-query results.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 11: A practical embedded example

Excerpt: examples/practical/src/main.c, line 19

- The slide shows an excerpt only. Open the full examples/practical/src/main.c and inspect its inputs, declarations, target usage or execution behavior.
- Include sequence numbers and error codes. Keep message rate bounded in frequently executed paths.
- Ask learners to identify execution context, storage lifetime, checked return values and the expected observation. Information, debug and warning messages follow configured filtering. Diagnostics reports counters and stack-query results.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 12: Read the code step by step

Use the full file while explaining these boundaries

- Deferred logging moves formatting/transport work, but buffers can fill and timing behavior changes.
- printk is useful for small direct messages. Logging can defer processing, depending on configuration.
- Pause at the first operation that can fail. Ask what remains valid if it fails. A pointer logged for deferred processing must remain valid under the selected API contract.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 13: Files and configuration

Each file has a different responsibility

- Not every project needs every listed optional file. Inspect the actual directory rather than adding empty configuration files.
- Assertions catch violated assumptions and enter fatal handling; production failure policy must be defined.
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

- Read the expected observation as a prediction. Compare it with the actual console or hardware behavior. Information, debug and warning messages follow configured filtering. Diagnostics reports counters and stack-query results.
- Current run evidence is in training/VALIDATION.md and validation/native-results.json. Native results do not establish physical timing, DMA coherence, radio operation or power consumption.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 16: Common mistakes and diagnosis

Find the first incorrect assumption

- Use an ISR-safe atomic counter, then report snapshots from a thread. Compare behavior with the documented log level and backend rather than treating logging as free.
- Ask learners which file, API result, counter or physical measurement would distinguish the possible causes. Preserve evidence before changing several inputs at once.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 17: Exercise 1: understand

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: CONFIG_LOG_DEFAULT_LEVEL=4 allows debug by default, while the module declares its own debug level. Compare the resolved filters and observe each message. Build-time filtering can remove statements.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 18: Exercise 2: apply

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Aggregate counters over a bounded interval and log one summary in a worker. The diagnostics example exposes named worker and stack evidence. Keep high-rate event handling separate from formatted output.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 19: Exercise 3: debug or design

Attempt the task before opening its separate solution

- Give learners time to inspect the complete starting project. The EXERCISE.md supplies prerequisites, steps, hints, expected observations and acceptance criteria.
- Trainer answer: Use an ISR-safe atomic counter, then report snapshots from a thread. Compare behavior with the documented log level and backend rather than treating logging as free.
- The separate reference project and any solution.patch show the concrete source variant. Design or evidence tasks have a worked answer without an unnecessary firmware change.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 20: Knowledge check

Answer before revealing the trainer notes

- Answer: Yes. Formatting, buffering and transport consume time and memory. Measure under a documented logging configuration.
- Follow-up: Use an ISR-safe atomic counter, then report snapshots from a thread. Compare behavior with the documented log level and backend rather than treating logging as free.
- Ask for a specific API contract or generated artifact. A memorized term without the correct execution context or ownership rule is incomplete.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 21: Recap and next practice

Explain the behavior before adding more complexity

- Use the learner's own explanation to decide whether to progress. Yes. Formatting, buffering and transport consume time and memory. Measure under a documented logging configuration.
- Measure behavior with the actual logging mode used in the product. Output itself can alter scheduling and load. Keep this constraint visible when the next topic adds concurrency or hardware.

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## Slide 22: References and practical limits

Use the pinned source and the project-specific guide

- Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- Reference: https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

Sources:
- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst
