from pathlib import Path
import json,shutil,textwrap
R=Path('/workspace/scratch/464b911bdd1c/output/zephyr_masterclass');Z=Path('/tmp/techdhaba-zephyr-v4.2.0')
shutil.copy(R.parent/'zephyr_workshop/SETUP.md',R/'SETUP.md')
p=R/'SETUP.md';s=p.read_text();s=s[:s.index('## Validation status')]+'''## Actual validation route used here
The source tag v4.2.0 resolved to commit 413b789deb391d3a37d06b463288a5fe765ee57e. Kernel applications were built with the host toolchain on native_sim/native/64. Detailed per-project results, configure/build logs and console transcripts are in validation/.
No physical board, BLE radio, analog, flash update, power measurement, Rust toolchain or QEMU execution was tested. Passing native simulation does not prove these behaviors.

## Native simulator reproduction
After installing build dependencies and setting ZEPHYR_BASE to the pinned checkout:
```sh
export ZEPHYR_TOOLCHAIN_VARIANT=host
cmake -S projects/01_boot -B build/native_boot -GNinja -DBOARD=native_sim/native/64 -DZEPHYR_MODULES=
cmake --build build/native_boot
build/native_boot/zephyr/zephyr.exe -no-color -stop_at=6
```
The empty module list is intentional for the hardware-independent examples; do not copy it into hardware or external-module projects. A host build needs a usable host gcc and native simulator prerequisites. Regular user builds may use west from a fully initialized workspace.
''';p.write_text(s)
(R/'BOARD_ADAPTATION.md').write_text('''# Board adaptation: keep target assumptions explicit

## QEMU and native simulation
qemu_cortex_m3 remains the teaching target for portable kernel examples. This task actually tested native_sim/native/64 with host GCC. These are different architectures and execution environments; native success does not certify QEMU timing or a Cortex-M MPU/fault path.

## STM32F407 Discovery
The v4.2.0 board target is stm32f4_disco. Start with hello_world and led0 from its DTS. Inspect clocks, pinctrl, chosen console and interrupt routing before UART/I2C/I2S work. Verify ST-LINK/runner support with west flash --context and west debug --context. The MCU does not supply a BLE controller merely because CONFIG_BT is enabled: external controller transport and its wiring/configuration are separate integration work. Do not copy nRF flash slots or storage offsets.

## FRDM-RW612
The pinned board.yml defines frdm_rw612 with SoC rw612. The pinned board guide documents J10 console at 115200/8N1 and J-Link as its default runner setup. Check your actual probe firmware and USB port.
Wireless support requires the module blobs documented by the pinned board:
```sh
west blobs fetch hal_nxp
west build -p always -b frdm_rw612 "$ZEPHYR_BASE/samples/hello_world" -d build/rw_hello
west build -p always -b frdm_rw612 "$ZEPHYR_BASE/samples/net/wifi/shell" -d build/rw_wifi
```
The guide documents monolithic BLE/Wi-Fi blobs linked into the image. Confirm its selected configuration and current licensing requirements. Console availability does not prove radio firmware or network readiness. MCUboot/TF-M memory layout and signing vary with the chosen upstream/vendor configuration.

## Hardware checklist per application
Record exact board revision, DTS pins, voltage/pullups, controller driver, enabled clocks, probe/runner, console, flash partition ranges and external device datasheet. Confirm real errors with instrumented evidence. Avoid copying any optional RTC jumper change: the RW612 guide notes its RTC sub-second wiring change affects Ethernet; read the hardware guide before altering it.

Primary pinned sources:
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/doc/index.rst
https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0/boards/st/stm32f4_disco
''')
# Reusable external module example, narrow pure policy library.
p=R/'modules/td_policy';(p/'zephyr').mkdir(parents=True,exist_ok=True);(p/'include').mkdir(exist_ok=True);(p/'src').mkdir(exist_ok=True)
(p/'zephyr/module.yml').write_text('name: td_policy\nbuild:\n  cmake: .\n  kconfig: Kconfig\n')
(p/'Kconfig').write_text('config TD_POLICY\n    bool "TechDhaba alarm policy"\n    default y\n')
(p/'CMakeLists.txt').write_text('zephyr_library()\nzephyr_library_sources_ifdef(CONFIG_TD_POLICY src/td_policy.c)\nzephyr_include_directories(include)\n')
(p/'include/td_policy.h').write_text('#pragma once\n#include <stdbool.h>\nbool td_alarm_high(int milli_c, int threshold);\n')
(p/'src/td_policy.c').write_text('#include "td_policy.h"\nbool td_alarm_high(int milli_c, int threshold)\n{\n    return milli_c >= threshold;\n}\n')
(p/'README.md').write_text('''# Out-of-tree policy module (B: integration extension)
Add the absolute path to this directory through ZEPHYR_EXTRA_MODULES when configuring a consumer application. Enable CONFIG_TD_POLICY=y, include td_policy.h and call td_alarm_high. Preserve the module directory layout; the descriptor paths are relative to its root. This module extension was not separately compiled; the equivalent threshold behavior is tested in projects/12_ztest.
''')
# Preprocessor helper reuses compile_commands.json arguments safely, no shell string evaluation.
p=R/'tools';p.mkdir(exist_ok=True)
(p/'preprocess.py').write_text('''"""Replay one actual compilation as preprocessing. Usage: preprocess.py BUILD SOURCE_SUFFIX."""
import json,pathlib,shlex,subprocess,sys
build=pathlib.Path(sys.argv[1]);suffix=sys.argv[2]
entries=json.loads((build/'compile_commands.json').read_text())
matches=[e for e in entries if e['file'].endswith(suffix)]
if len(matches)!=1: raise SystemExit(f"Expected one compilation entry, found {len(matches)}")
e=matches[0];args=e.get('arguments') or shlex.split(e['command']);out=[];i=0
while i<len(args):
 a=args[i]
 if a in ['-o','-MF','-MT','-MQ']:i+=2;continue
 if a in ['-c','-MD','-MMD','-MP']:i+=1;continue
 out.append(a);i+=1
out.append('-E')
raise SystemExit(subprocess.run(out,cwd=e['directory']).returncode)
''')
# Capstones stay separate from standalone application claims.
caps=[
('sensor_bus','Queue + zbus sensor node',['05_msgq','06_zbus','08_i2c','30_sensor_capstone'],'Validate seq ordering, invalid samples, queue overload and reconnection.'),
('ble_persistence','BLE sensor with persistent configuration',['09_ble','27_settings','08_i2c'],'Set a threshold, reset, reload it, and verify CCC subscription and invalid-sensor behavior.'),
('two_board_ble','Two-board BLE command and completion ACK',['09_ble'],'Use the copied central/peripheral upstream labs for connection discovery. Add bounded command payloads, sequence IDs, subscription, completion ACK, duplicate suppression, timeout and reconnect. No completed custom central command client is bundled.'),
('update','Signed update, confirmation and rollback',['11_mcuboot'],'Stage with upstream SMP server. Prove test boot, missing-confirmation rollback, confirmed persistence and bad-key rejection.'),
('low_power','Measured low-power sensor node',['28_power_baseline','08_i2c'],'Measure active/idle/radio periods with suitable equipment. Record actual board current and debugger effects.'),
('driver_test','Driver binding and behavioral tests',['24_virtual_driver','12_ztest'],'Test two DTS instances and invalid API pointers; add a driver-specific ztest suite before claiming driver coverage.'),
('mqtt_recovery','Connected sensor with MQTT recovery',['30_sensor_capstone'],'Integrate the upstream MQTT publisher and Wi-Fi lab. Disconnect broker/link and verify bounded queue policy, backoff and recovery.'),
('integrated','Integrated product-style node',['30_sensor_capstone','25_button','27_settings','11_mcuboot'],'Add one feature at a time: real sensor, button, BLE, configuration, watchdog, diagnostics, update. Define component health, recovery ownership and acceptance before integration.')]
for slug,title,parts,criteria in caps:
 p=R/'capstones'/slug;p.mkdir(parents=True,exist_ok=True)
 p.joinpath('SPEC.md').write_text(f'''# {title}
Class B/D: integration specification, not a claimed completed combined product.

## Components
'''+ '\n'.join('- projects/'+x for x in parts)+f'''

## Objective
Integrate independently understood components behind explicit contracts. See Module 24 for corresponding topic examples.

## Implementation sequence
1. Build and execute every baseline component on its own documented target.
2. Define typed input/output records, execution context, buffer ownership and failure policy.
3. Add one adapter at a time; resolve Kconfig, DTS, memory layout and stack requirements.
4. Inject sensor/link/storage failures; capture actual observations.
5. Add regression tests before adding the next component.

## Acceptance criteria
{criteria}
Save configuration, wiring/partitions, logs, test output and measured evidence. No success is implied merely by compiling an aggregate application.
''')
# Exercise and interview index.
mods=json.loads((R/'masterclass_content.json').read_text())
q=['# Assessments and practical checkpoints','']
for m in mods:q += [f'## {m["id"]}. {m["name"]}',m['question'],'','Answer: '+m['answer'],'','Practical: run the related project, deliberately introduce a relevant failure, then justify recovery using ownership, timing and return-value evidence.','']
(R/'ASSESSMENTS.md').write_text('\n'.join(q))
(R/'README.md').write_text('''# TechDhaba Zephyr RTOS Masterclass
Presenter: Prashant Soni. Baseline: Zephyr v4.2.0.

## Start here
1. Topic_Inventory.md / Topic_Inventory.csv: all 24 modules and 235 requirement entries, listed first.
2. Detailed_Handbook.md: explanations and an illustrative code/config/command example per entry.
3. SETUP.md and BOARD_ADAPTATION.md: host, board and validation assumptions.
4. projects/: 31 complete C application source folders and one guided Rust integration lab. A source-complete project may still require its documented hardware or toolchain.
5. upstream_labs/: 30 pinned upstream integration labs with original source snapshots and instructions to build from the actual workspace paths.
6. capstones/: eight explicit integration specifications. One queue/zbus synthetic capstone is supplied as a complete application in projects/30_sensor_capstone; the specifications do not claim all combined products are implemented.
7. modules/td_policy/: reusable module extension. tools/preprocess.py: actual-command preprocessing helper.
8. validation/: real native-simulator build and console evidence plus the final coverage audit.

## Example classification
A complete standalone application. B extension to another application. C hardware-dependent application. D conceptual or upstream integration example.
Topic snippets are B/D fragments; use project source for complete compilation units. They are not 235 separately built applications. Some architecture/build topics use shell, Kconfig, CMake or DTS rather than artificial C examples.

## Limits
Native simulation cannot validate physical clocks, interrupts, power, radio, flash layout, analog input or secure boot. Hardware/upstream integration remains unexecuted unless validation explicitly says otherwise. Edge AI is a rule-based pipeline starter; Rust is an upstream integration lab. Full image upload uses the SMP lab, not the confirmation-only application alone.

Read THIRD_PARTY_NOTICES.md for the source snapshots. No production signing keys or radio blobs are bundled.
''')
print('Support guides, module, capstones and assessment index created.')
