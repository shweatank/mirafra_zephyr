# SPI transfers and chip select: exercise-02-solution

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Objective
SPI shifts bits between a controller and peripheral using a clock and a device-select signal.

## Target and requirements
Board target: `stm32f4_disco`. Exact source commit: `413b789deb391d3a37d06b463288a5fe765ee57e`.

Wire SPI2 MOSI PC3 directly to MISO PC2. SCK is PB10. No external slave or CS wire is required for this loopback. The overlay removes ADC ownership of PA6 and reserves SPI pins through pinctrl.

Read the setup guide in `training/SETUP.md`. Set TD_REPO to the absolute clone path and run from an initialized west workspace. Keep build output outside the source folders.

```sh
west build -p always -b stm32f4_disco "$TD_REPO/training/25-spi/solutions/exercise-02/reference" -d build/td-25-exercise-02-solution
west flash -d build/td-25-exercise-02-solution
```

For physical serial output use a terminal such as `python -m serial.tools.miniterm YOUR_PORT 115200` and reset the board. YOUR_PORT must name the actual host serial port. An application that disables the console uses its described LED, UART peer, debugger or counter evidence instead.

## Read the project
- `src/main.c`: execution flow, API calls and checked results.
- `CMakeLists.txt`: source selection and build requirements.
- `prj.conf`: software feature requests.
- `boards/`, `app.overlay` and `dts/bindings/`, when present: hardware selection and validated properties.
- `include/`, `common/` or `module/`, when present: public interfaces, shared logic, and reusable implementation.
- `Kconfig`, when present: definitions for custom configuration symbols.

## Expected observations, not a captured result
The wired PC3-PC2 loopback returns match=1. The practical app reports the first mismatched byte if comparison fails.

## Debugging
1. Confirm the selected board and Zephyr revision.
2. Read configuration warnings before the compiler errors.
3. Inspect `.config` and `zephyr.dts` for the requested feature and device.
4. Check readiness and every relevant transfer/allocation return code.
5. Record actual output, injected condition and expected result separately.

## Validation
Read `training/VALIDATION.md` and `training/validation/native-results.json` for actual builds and execution. Hardware behavior is untested unless an explicit matching record says otherwise. A native build does not prove electrical I/O, DMA, radio behavior, MCUboot rollback, or current consumption.
