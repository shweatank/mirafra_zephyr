# Controlled fatal/debug exercise

The default app prints instructions and returns. Adding fatal.conf deliberately invokes k_panic at a named noinline call site. Optional coredump.conf needs supported architecture/backend configuration.

## Build and run

Use [SETUP.md](../SETUP.md) with a Zephyr **v4.2.0** workspace. Set the absolute
`TD_DAY8` path and run from the west workspace root:

```sh
west build -p always -b native_sim/native/64 "$TD_DAY8/09_fault_debug" -d build/day8-09_fault_debug
build/day8-09_fault_debug/zephyr/zephyr.exe -no-rt -stop_at=3
```

## Observe and explain

Default execution is safe. The fatal variant is expected to terminate or halt at a fatal event, not pass as a normal app run.

Read [src/main.c](src/main.c), [prj.conf](prj.conf) and `CMakeLists.txt`. Shared
driver, emulator and policy code lives in [common](../common). Follow the
[lab guide](../LAB_GUIDE.md) and record actual observations. See
[VALIDATION.md](../VALIDATION.md) for the checks performed when publishing.

## Porting boundary

The native board route validates software behavior. For physical hardware,
select a real controller and pinctrl, use the real peripheral protocol, check
API/PM support and retain target measurements. Synthetic GPIO injection and
register values are not board wiring or a datasheet replacement.
