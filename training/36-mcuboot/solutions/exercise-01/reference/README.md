# Sysbuild, MCUboot and signed updates: exercise-01-solution

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Objective
MCUboot verifies and selects firmware images. Sysbuild coordinates multiple images such as the bootloader and application.

## Target and requirements
Board target: `stm32f4_disco`. Exact source commit: `413b789deb391d3a37d06b463288a5fe765ee57e`.

STM32F407 Discovery, Arm toolchain, ST-LINK and MCUboot/crypto modules from west update. The supplied 1 MiB flash layout reserves 128 KiB boot, 384 KiB slot 0, 384 KiB slot 1 and 128 KiB scratch. Read WORKFLOW.md before flashing. This layout replaces existing firmware regions.

Read the setup guide in `training/SETUP.md`. Set TD_REPO to the absolute clone path and run from an initialized west workspace. Keep build output outside the source folders.

```sh
west build -p always --sysbuild -b stm32f4_disco "$TD_REPO/training/36-mcuboot/solutions/exercise-01/reference" -d build/td-36-exercise-01-solution
west flash -d build/td-36-exercise-01-solution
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
The application prints its health decision and confirmation return code. This alone does not demonstrate an update or rollback.

## Debugging
1. Confirm the selected board and Zephyr revision.
2. Read configuration warnings before the compiler errors.
3. Inspect `.config` and `zephyr.dts` for the requested feature and device.
4. Check readiness and every relevant transfer/allocation return code.
5. Record actual output, injected condition and expected result separately.

## Validation
Read `training/VALIDATION.md` and `training/validation/native-results.json` for actual builds and execution. Hardware behavior is untested unless an explicit matching record says otherwise. A native build does not prove electrical I/O, DMA, radio behavior, MCUboot rollback, or current consumption.
