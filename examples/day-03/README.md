# TechDhaba — Zephyr Day 3 Labs

Presenter: Prashant Soni. Reference API: Zephyr 4.2.0.

Read `TechDhaba_Zephyr_Day3_Masterclass.md` alongside these projects.
The guide contains the teaching sequence, lab walkthroughs, expected behavior,
configuration fragments, debugging questions, and assessment answers.

## Validation status

Sources and configuration were reviewed against official Zephyr 4.2 API
documentation. No Zephyr checkout, west, CMake, SDK, or simulator was available
in the authoring environment, so these applications were not built or run here.
Expected traces are illustrative, not captured hardware measurements.

## Build

Use an existing, functioning Zephyr 4.2 workspace. Keep its SDK and board setup.
The six kernel labs need no extra peripherals or overlays. Use a supported
single-core board with console output, or qemu_cortex_m3 if installed.
Do not run the sequence experiments on SMP and expect single-core ordering.

From a selected application directory:

```bash
west build -p always -b qemu_cortex_m3 .
west build -t run
```

On hardware, substitute the exact board target from your working Day 2 build:

```bash
west build -p always -b YOUR_BOARD .
west flash
```

`YOUR_BOARD` is a placeholder. `west build -t run` requires a simulator runner;
it is not the hardware flash command. Exit QEMU using its documented console
escape sequence (commonly Ctrl+A, then X).

For scheduler variants in lab 02:

```bash
west build -p always -b qemu_cortex_m3 . -- -DEXTRA_CONF_FILE=sleep.conf
west build -t run
```

Other fragments: yield.conf, equal.conf, sliced.conf, cooperative.conf.
For lab 03, use isolated.conf to move slow work to a dedicated queue.
For optional stack statistics, add analyzer.conf; avoid instrumentation during
strict ordering/timing experiments because its own thread changes the workload.

These are independent applications. Build one directory at a time. Each app's
prj.conf supplies its own configuration. Main priority 0 and configured queue
priorities are intentional teaching settings, not universal production advice.
