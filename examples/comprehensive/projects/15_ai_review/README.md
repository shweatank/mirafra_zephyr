# AI-assisted firmware review with evidence

## Objective
Use Claude/Copilot to review a bounded C parser, then validate suggested changes.

## Target and prerequisites
QEMU. Reference: Zephyr v4.2.0. Hardware baseline: nRF52840 DK unless overridden. No physical execution was performed by the author.

## Concepts
- A prompt supplies requirements, constraints and observed evidence.
- Generated patches need review, compilation and meaningful tests.
- Never include credentials or proprietary firmware in public prompts.

## Build and run
Run from the extracted pack root inside an activated Zephyr workspace.
```sh
west build -p always -b qemu_cortex_m3 projects/15_ai_review -d build/15_ai_review
west build -d build/15_ai_review -t run
```



## Expected behavior (not a captured result)
Valid input decodes to 4660; a one-byte input returns -EINVAL.

## Experiment and acceptance criteria
Ask AI for tests covering nulls, lengths 0/1/2/3 and byte extremes. Apply only reviewable changes, then preserve test evidence. The starter logs examples; it is not a complete test suite.

## Reference
https://docs.zephyrproject.org/4.2.0/develop/test/twister.html

## Native validation in this expanded edition
This project compiled and executed on native_sim/native/64 against v4.2.0. See ../../validation/15_ai_review_console.txt for actual output. This does not certify its QEMU or physical-board behavior.

