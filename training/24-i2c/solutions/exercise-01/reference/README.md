# I2C and sensor communication: exercise-01-solution

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Objective
I2C lets a controller address devices on shared clock and data lines. The device protocol defines which bytes to transfer.

## Target and requirements
Board target: `stm32f4_disco`. Exact source commit: `413b789deb391d3a37d06b463288a5fe765ee57e`.

External TMP102, normal 12-bit mode, address 0x48 with ADD0 tied to ground. Connect SCL to PB6, SDA to PB9, compatible 3.3 V supply and common ground. Provide suitable pull-ups. The board codec already uses this I2C bus at 0x4A.

Read the setup guide in `training/SETUP.md`. Set TD_REPO to the absolute clone path and run from an initialized west workspace. Keep build output outside the source folders.

```sh
west build -p always -b stm32f4_disco "$TD_REPO/training/24-i2c/solutions/exercise-01/reference" -d build/td-24-exercise-01-solution
west flash -d build/td-24-exercise-01-solution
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
A connected TMP102 produces signed milli-Celsius values. A missing device produces an error with valid=0.

## Debugging
1. Confirm the selected board and Zephyr revision.
2. Read configuration warnings before the compiler errors.
3. Inspect `.config` and `zephyr.dts` for the requested feature and device.
4. Check readiness and every relevant transfer/allocation return code.
5. Record actual output, injected condition and expected result separately.

## Validation
Read `training/VALIDATION.md` and `training/validation/native-results.json` for actual builds and execution. Hardware behavior is untested unless an explicit matching record says otherwise. A native build does not prove electrical I/O, DMA, radio behavior, MCUboot rollback, or current consumption.
