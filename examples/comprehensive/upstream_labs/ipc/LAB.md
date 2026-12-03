# Two-core IPC service lifecycle

Class D: upstream integration lab; hardware validation not performed here.
Pinned Zephyr v4.2.0 commit: 413b789deb391d3a37d06b463288a5fe765ee57e.
Original source: samples/subsys/ipc/ipc_service/icmsg
Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0/samples/subsys/ipc/ipc_service/icmsg

The reference_source folder is an unmodified source snapshot for study. Build from the original workspace location because shared include paths, snippets and sibling files may be required.

## Prerequisites and target selection
Read the pinned README.rst, sample.yaml, all relevant board overlays and Kconfig. Candidate targets from its own metadata: nrf5340dk/nrf5340/cpuapp, nrf5340bsim/nrf5340/cpuapp, nrf54l15dk/nrf54l15/cpuapp.
The command below is a starting configuration, not an assertion that it works on every board. Apply the documented configuration fragments/sysbuild flags for the selected sample variant. Never substitute STM32F407 or RW612 blindly.

```sh
west build -p always --sysbuild -b nrf5340dk/nrf5340/cpuapp "$ZEPHYR_BASE/samples/subsys/ipc/ipc_service/icmsg" -d build/upstream_ipc
```
Use west flash -d build/upstream_ipc only after validating the target, probe, memory layout and sample prerequisites. Simulator samples may use the run target instead.

## Walkthrough
1. Trace main/entry, initialization, callback context and buffer ownership in reference_source.
2. List every required CONFIG_ symbol and hardware node. Read the generated .config and zephyr.dts.
3. Identify success/error return paths and the expected output described in the upstream README.
4. Build on the documented target and save the complete log; then run the experiment below.

## Experiment and evidence
Demonstrate two-core ipc service lifecycle. Capture actual output, configuration, target revision, external wiring/tools and at least one deliberate error case. Expected behavior is defined in the pinned upstream README; it is not a captured run supplied by this pack.

## Common mistakes
Missing external modules/blobs, unsupported board capabilities, incorrect pinctrl, conflicting console ownership, missing transport configuration and invalid memory partitions. Inspect these before changing API calls.
