# Day 7 validation record

Validation date: 2 December 2026. Zephyr **v4.2.0**, commit
`413b789deb391d3a37d06b463288a5fe765ee57e`; Linux x86-64 host GCC 14.2,
CMake 4.5.1, Ninja 1.13.2, west 1.5.0. Native target: `native_sim/native/64`.

## Executed and passed

- Portable production helpers compiled with GCC `-std=c11 -Wall -Wextra
  -Werror -fsanitize=undefined`: alarm hysteresis boundaries, min/max values,
  config schema/range/length handling and signed little-endian telemetry.
- Zephyr Ztest: **2 passed, 0 failed**, executed from the built native simulator
  binary. Both config validation and the four hysteresis boundaries passed.
- Pipeline 02: synthetic data reached telemetry; selected alarm transitions
  reached a separate consumer; queue counters were visible.
- Pipeline fault variant: a 30-second accelerated run with the slow telemetry
  consumer produced nonzero lost-telemetry counts without unbounded queues.
- NVS 08: two simulator invocations used the same flash file. The first changed
  period 1000 → 2000 ms; the second restored 2000 ms and changed it back to 1000.
- Runtime PM 11: virtual device suspend/resume transitions and three successful
  balanced operations were observed. No real power measurement is claimed.
- DT driver 13: native emulated parent initialized, and the custom device returned
  `virtual_count=1` through its registered API.
- Coordination 14: storage requested ownership during the simulated update and
  acquired the owner after it was released.
- Image utility: the release-pinned MCUboot imgtool signed a synthetic payload;
  local verification accepted it and rejected both a different key and a modified
  payload. This tests the utility, not an MCUboot boot on hardware.
- Python tool syntax, telemetry decoder and all **27 slide-code map** references.
- PPTX export: **86 slides and 86 speaker-note parts**; every notes part retains
  Notes and Sources. All package XML parsed and ZIP integrity passed.

## Build and compilation scope

| Application | Check actually performed | Remaining scope |
| --- | --- | --- |
| 01 signed OTA | C app target compiled using an explicit native-only BOOTLOADER_MCUBOOT=n override | Arm sysbuild/sign/flash and BLE OTA recovery not run |
| 02 pipeline | Full native build and baseline execution | Real RW612 sensor/radio/flash integration not run |
| 03 sensor | Full native build with compile harness | No peripheral emulator or physical sensor read |
| 04 I2C sync | C app target compiled with harness | Hardware firmware link/run not performed |
| 05 SPI sync | C app target compiled with harness | Wiring, command protocol and hardware run not performed |
| 06 I2C async | C app target compiled with harness | Driver async capability and completion timing untested |
| 07 SPI async | C app target compiled with harness | Driver async capability and DMA timing untested |
| 08 NVS | Full native build and retained-file execution | Physical flash endurance/power-loss behavior untested |
| 09 BLE | Full native build | No HCI radio connection or encrypted notification test |
| 10 MQTT TLS | Full native build with a generated public CA include | No provisioned interface, broker session or TLS handshake |
| 11 runtime PM | Full native build and virtual-device execution | Physical PM behavior untested |
| 12 MPU/userspace | API/source review only | Userspace target build and protection-fault test not run |
| 13 DT driver | Full native build and virtual-counter execution | Not a hardware sensor driver implementation |
| 14 coordination | Full native build and simulated concurrency execution | Does not intercept actual MCUmgr writers or prove physical PM locks |

The native bus overlay is a **compile harness**, with no peripheral emulators.
The raw I2C/SPI apps' full native firmware links therefore cannot resolve the
emulator child-device references. The app-library compilation target passed;
that result is deliberately not reported as a successful firmware link or run.
The native-only OTA override is a C/API compile check and must never be used to
claim a bootable secure image. Use the real sysbuild commands in SETUP.md.

## Environment limits

Twister discovered the test plan but its multiprocessing manager could not
create a local socket (`PermissionError: Operation not permitted`) in this
execution environment. The same Ztest suite was built and run directly, passing
both cases. No Twister pass is claimed. Run the documented Twister command on
your normal Zephyr host.

No Arm SDK/probe or physical board was available for this check. MCUboot swap,
wireless transfer, watchdog recovery, MPU faults, real sensor transactions,
cryptographic trust provisioning and physical current require target testing.

The CA include used to compile MQTT is generated locally and excluded from Git.
The reader supplies a trusted CA matching their broker. All disposable signing
keys and generated firmware/flash images stayed outside the committed tree.
