# Rust and C interoperability in Zephyr

## Objective
Investigate Zephyr Rust support and evaluate an FFI boundary without inventing stable bindings.

## Target and prerequisites
Guided upstream integration. Reference: Zephyr v4.2.0. Hardware baseline: nRF52840 DK unless overridden. No physical execution was performed by the author.

## Concepts
- Rust language safety does not automatically make an unsafe C boundary safe.
- Bindings, supported APIs and build integration depend on the pinned module revision.
- Inspect lifetime, pointer validity, alignment, ownership and thread context at every FFI boundary.

## Build and run
Run from the extracted pack root inside an activated Zephyr workspace.
Use INTEGRATION.md; this folder intentionally has no standalone CMake application.

This project is a guided integration lab, not a standalone Zephyr Rust application. Follow INTEGRATION.md and the pinned checkout documentation. Do not use the generic application build command for this folder.

## Expected behavior (not a captured result)
A supported upstream Rust sample builds on its documented target; preserve the module revision and build log.

## Experiment and acceptance criteria
Compare a C buffer API with a safe Rust wrapper design. Document ownership and why each unsafe operation is needed. Run the upstream sample before attempting a custom binding.

## Reference
https://docs.zephyrproject.org/4.2.0/develop/languages/rust/index.html
