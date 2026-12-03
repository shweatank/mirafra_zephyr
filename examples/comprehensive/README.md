# TechDhaba Zephyr RTOS Masterclass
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
