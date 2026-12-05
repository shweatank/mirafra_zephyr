# Power management and production checks: exercise-02-solution

TechDhaba · Prashant Soni · Zephyr v4.2.0

## Objective
System power management selects supported CPU power states. Device power management controls individual device activity.

## Target and requirements
Board target: `native_sim/native/64`. Exact source commit: `413b789deb391d3a37d06b463288a5fe765ee57e`.

No external wiring for the native route. The input or device is synthetic where stated.

Read the setup guide in `training/SETUP.md`. Set TD_REPO to the absolute clone path and run from an initialized west workspace. Keep build output outside the source folders.

```sh
west build -p always -b native_sim/native/64 "$TD_REPO/training/39-power-production/solutions/exercise-02/reference" -d build/td-39-exercise-02-solution
build/td-39-exercise-02-solution/zephyr/zephyr.exe -no-color -stop_at=8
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
The practical runtime-PM device returns 42 and reports suspended after balanced transactions. Physical power remains a board test.

## Debugging
1. Confirm the selected board and Zephyr revision.
2. Read configuration warnings before the compiler errors.
3. Inspect `.config` and `zephyr.dts` for the requested feature and device.
4. Check readiness and every relevant transfer/allocation return code.
5. Record actual output, injected condition and expected result separately.

## Validation
Read `training/VALIDATION.md` and `training/validation/native-results.json` for actual builds and execution. Hardware behavior is untested unless an explicit matching record says otherwise. A native build does not prove electrical I/O, DMA, radio behavior, MCUboot rollback, or current consumption.
