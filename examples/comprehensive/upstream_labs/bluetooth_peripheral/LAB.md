# BLE temperature peripheral

Class D: upstream integration lab; hardware validation not performed here.
Pinned Zephyr v4.2.0 commit: 413b789deb391d3a37d06b463288a5fe765ee57e.
Original source: samples/bluetooth/peripheral_ht
Reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0/samples/bluetooth/peripheral_ht

The reference_source folder is an unmodified source snapshot for study. Build from the original workspace location because shared include paths, snippets and sibling files may be required.

## Prerequisites and target selection
Read the pinned README.rst, sample.yaml, all relevant board overlays and Kconfig. Candidate targets from its own metadata: qemu_cortex_m3, qemu_x86, nrf51dk/nrf51822, nrf52dk/nrf52832, mimxrt1020_evk, mimxrt1060_evk/mimxrt1062/qspi, mimxrt1050_evk/mimxrt1052/hyperflash, mimxrt1060_evk@A/mimxrt1062/qspi, mimxrt1060_evk@B/mimxrt1062/qspi, mimxrt1060_evk@C/mimxrt1062/qspi, frdm_k64f, rd_rw612_bga.
The command below is a starting configuration, not an assertion that it works on every board. Apply the documented configuration fragments/sysbuild flags for the selected sample variant. Never substitute STM32F407 or RW612 blindly.

```sh
west build -p always -b qemu_cortex_m3 "$ZEPHYR_BASE/samples/bluetooth/peripheral_ht" -d build/upstream_bluetooth_peripheral
```
Use west flash -d build/upstream_bluetooth_peripheral only after validating the target, probe, memory layout and sample prerequisites. Simulator samples may use the run target instead.

## Walkthrough
1. Trace main/entry, initialization, callback context and buffer ownership in reference_source.
2. List every required CONFIG_ symbol and hardware node. Read the generated .config and zephyr.dts.
3. Identify success/error return paths and the expected output described in the upstream README.
4. Build on the documented target and save the complete log; then run the experiment below.

## Experiment and evidence
Demonstrate ble temperature peripheral. Capture actual output, configuration, target revision, external wiring/tools and at least one deliberate error case. Expected behavior is defined in the pinned upstream README; it is not a captured run supplied by this pack.

## Common mistakes
Missing external modules/blobs, unsupported board capabilities, incorrect pinctrl, conflicting console ownership, missing transport configuration and invalid memory partitions. Inspect these before changing API calls.
