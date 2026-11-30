# Sleep duty cycle and measurement baseline

Class C: hardware-dependent application.
Target: nrf52840dk/nrf52840; reference Zephyr v4.2.0. Native simulation validation is separately recorded in validation/.

## Build/run
```sh
west build -p always -b nrf52840dk/nrf52840 projects/28_power_baseline -d build/28_power_baseline
west flash -d build/28_power_baseline
```
Read the commented source, CMakeLists.txt and prj.conf. No overlay is needed unless this folder supplies one or explicitly requests board adaptation.

## Expected behavior, not a captured result
Application alternates bounded active work and sleeping; no current figure is claimed.

## Exercise and acceptance
Measure supply current, then separately add a board-supported PM configuration and compare the waveform. Disconnect debugger/USB effects appropriately.

## Debugging
Check every return value and configuration warning. Use matching ELF/.config/DTS. The source defines thread/ISR context in comments; do not move blocking calls into callbacks without checking their execution context.
