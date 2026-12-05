# Current delivery validation

Recorded **6 December 2026**. Trainer: **Prashant Soni, TechDhaba**.

Baseline: Zephyr **v4.2.0**, commit
`413b789deb391d3a37d06b463288a5fe765ee57e`.

## What passed

| Check | Actual result | Evidence |
| --- | --- | --- |
| Portable examples and solution variants | 87 unique native configure/build/run groups passed, covering 145 source-equivalent project paths | [native-results.json](validation/native-results.json), [logs](validation/native-logs) |
| Ztest policy suites | Three minimal threshold cases and six practical policy cases passed through direct native execution | Console records in native-results.json |
| Intentional fatal exercise | The opt-in k_panic variant produced the expected nonzero fatal termination | Separate behavior_check= intentional-fatal record |
| Networking | UDP and TCP loopback echoed the expected payload, including the longer TCP solution payload | Echo-match behavior checks and console logs |
| Persistence | NVS boot count and named settings survived two runs with the same simulated flash file | First/second console records |
| Capstone | Normal synthetic pipeline reported one invalid reading and zero drops; overload variant reported one invalid accepted record and six rejected puts | Capstone run records |
| STM32F407 compile checks | 28 unique projects/solution variants built for stm32f4_disco with SDK 0.17.2, covering 45 source-equivalent paths | [arm-results.json](validation/arm-results.json), [logs](validation/arm-logs) |
| MCUboot | Two sysbuild bootloader/application pairs built and signed for STM32F407; imgtool verified both image signatures | [boot-results.json](validation/boot-results.json), [resolved configurations and logs](validation/boot-logs) |
| FRDM-RW612 BLE compile checks | Three unique builds passed, covering both examples and all five source-equivalent example/solution paths; required NXP blob hashes verified | [ble-results.json](validation/ble-results.json), [logs](validation/ble-logs) |
| Presentation packages | 40 editable PPTX files, 22 slides and 22 native speaker-note parts each | [delivery-check.json](validation/delivery-check.json) |
| Matching PDFs | 40 PDFs, 880 pages in total; slide text matched the PPTX text and no extracted text extended beyond the page | delivery-check.json |
| Course navigation | Authored topic/index links and exercise/reference folder requirements checked | delivery-check.json |

The 87 native groups include the deliberately fatal exercise. It passed its
specific expected-fatal check and is not reported as a normal successful
application termination.

Source-equivalent paths share an actual build/run only when the relevant source,
headers, configuration, overlays, bindings and CMake/Kconfig contents have the
same recorded hash. The JSON lists every covered path. This avoids presenting
145 duplicate executions as 145 independent builds.

## Execution environments

- Native: Linux x86-64, host GCC 14.2.0, `native_sim/native/64`.
- Arm: Zephyr SDK 0.17.2, Arm GCC 12.2.0, `stm32f4_disco`.
- Modules: revisions pinned by the v4.2.0 west manifest. STM32 builds used its
  CMSIS/CMSIS 6 and hal_stm32 revisions. Sysbuild additionally used the pinned
  MCUboot, Mbed TLS and zcbor modules.
- FRDM-RW612: hal_nxp revision `7a52cbb7cb56db3a276cbd617db3ea7cc3435d12`.
  The BLE and BLE/802.15.4 combo firmware hashes match the module's blob metadata.
  Firmware blobs were used outside the repository and are obtained with the
  documented west command.
- Presentation: native editable text and shapes, exported to PPTX, finalized
  with package/layout/font/note checks, and converted to PDF with LibreOffice.

Every final page was rendered during PDF export and checked for text retention
and page bounds. Representative full-size slides and multi-slide review sheets
were visually inspected for layout and readability. This is an automated
whole-series check plus sampled visual inspection, not a claim that a human
individually inspected all 880 final slides.

## What remains untested

| Area | Exact limit |
| --- | --- |
| Physical STM32 board | Builds passed, but no board was flashed or electrically tested in this session |
| UART/DMA | Register/API builds do not prove timing, error recovery, DMA transfer, cache behavior or wiring on a board |
| I2C/SPI/ADC/PWM | No physical sensor transaction, loopback wire, analog input or waveform was measured |
| FRDM-RW612 BLE | Compile checks passed; advertising, connection, GATT access, pairing and notifications were not executed on a physical radio |
| MCUboot runtime | Signed builds and signature checks passed; physical boot, trial staging, rollback, power interruption and OTA transport were not executed |
| Debugging | No physical ST-LINK/OpenOCD/GDB probe session or fault-register capture was performed |
| Power | Runtime-PM software behavior was simulated; no board current or power rail was measured |
| Twister | Ztest binaries ran directly; a Twister orchestration run is not claimed |

The native, STM32, sysbuild and BLE categories cover all 200 example/reference
paths: 80 examples and 120 solution reference projects. The 120 unique build
groups share evidence across identical relevant source/configuration trees.
Exercise starters containing deliberate compile/configuration faults are
learning inputs, not claimed successful firmware builds.

## Reproduce

Read [SETUP.md](SETUP.md). Validation output folders must remain outside the
source repository:

```sh
python training/tools/validate_native.py --zephyr /absolute/path/to/zephyr \
  --build-root /absolute/path/to/native-builds --solutions

python training/tools/validate_arm.py --workspace /absolute/path/to/zephyr-workspace \
  --sdk /absolute/path/to/zephyr-sdk-0.17.2 --build-root /absolute/path/to/arm-builds

python training/tools/validate_boot.py --workspace /absolute/path/to/zephyr-workspace \
  --sdk /absolute/path/to/zephyr-sdk-0.17.2 --build-root /absolute/path/to/boot-builds

python training/tools/validate_ble.py --workspace /absolute/path/to/zephyr-workspace \
  --sdk /absolute/path/to/zephyr-sdk-0.17.2 --build-root /absolute/path/to/ble-builds

python training/tools/check_delivery.py
```

`--resume` on the native/Arm runner reuses recorded passing content hashes and
only performs newly required or failed checks. Omit it for an independent rerun.
Persistent native applications use an isolated backing file per validation group.
Compiled firmware binaries and private signing keys are intentionally excluded
from the repository. The MCUboot workshop uses its standard development key
outside this training tree; use a controlled separate key workflow for a real
product.
