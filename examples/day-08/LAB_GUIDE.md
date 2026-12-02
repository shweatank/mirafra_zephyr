# Day 8 labs and evidence

## Lab 1 — driver migration and error behavior

1. Compare the Linux responsibility mapping on slides 7–18 with `td_reg.c`.
2. Build app 01 and show both devices with independent sample values.
3. Trace the typed API, driver, I2C controller and emulator call path.
4. Run all six driver tests. Explain output preservation and PM balance on error.
5. Add one synthetic register operation and a test of its return/output contract.

Record: protocol, data ownership, exact command, configuration and test output.

## Lab 2 — bounded ownership and streaming

1. Run app 03. Account for allocate, enqueue, dequeue and free at each site.
2. Verify all four slab blocks return after the tested run.
3. Run app 04 and both valid/corrupted parser tests.
4. Exercise invalid lengths and fragments at every frame boundary.
5. Choose how your product would recover from a partial ring-buffer put.

Record: buffer count/size, lifetime, overflow policy and actual evidence.

## Lab 3 — controlled fatal debugging

1. Build app 09 with injection disabled and keep its exact executable/ELF.
2. Rebuild with `fatal.conf`, attach the appropriate debugger and break at
   `fault_site` before continuing.
3. Capture the deliberate kernel panic reason, current thread and call stack.
4. On a supported target, enable the coredump fragment and decode a complete log
   with the exact ELF as described in tools/COREDUMP.md.

Record: target, debug options, executable digest and debugger observations.
Distinguish a panic from a CPU/MPU exception. No hardware fault is fabricated.

## Lab 4 — timing and supervision

1. Run app 07 and identify its start/end boundaries and twenty-sample count.
2. Explain the limits of a zero native cycle delta.
3. Measure the defined interval on a real MCU under a representative workload.
4. Compare a run with logging inside the hot path and one that reports afterward.
5. Run app 11 and show it withholds feeding after the worker stops progressing.

Record: target/clock, workload, instrumentation, sample count and limits.

## Lab 5 — integrated review and release evidence

1. Run app 12 and explain what happens on read failure or a full queue.
2. Retain the ELF, map, generated config/DTS, source revision and actual logs.
3. Create an explicit manifest with `tools/package_manifest.py`.
4. Verify the package, change a disposable file and prove verification rejects it.
5. Use tools/REVIEW_CHECKLIST.md to prepare a focused patch description.

Record: reproducible inputs, measured results, unresolved board gaps and the
next validation step. A hash manifest is not an image signature or certification.
