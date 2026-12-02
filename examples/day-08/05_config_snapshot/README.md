# Consistent settings snapshot

A mutex protects the whole settings structure. A writer validates before replacement, while the reader copies under the same lock and uses its local snapshot outside the lock.

## Build and run

Use [SETUP.md](../SETUP.md) with a Zephyr **v4.2.0** workspace. Set the absolute
`TD_DAY8` path and run from the west workspace root:

```sh
west build -p always -b native_sim/native/64 "$TD_DAY8/05_config_snapshot" -d build/day8-05_config_snapshot
build/day8-05_config_snapshot/zephyr/zephyr.exe -no-rt -stop_at=3
```

## Observe and explain

Expect a successful valid update and -EINVAL for invalid settings. Two individually atomic fields would not guarantee a consistent pair.

Read [src/main.c](src/main.c), [prj.conf](prj.conf) and `CMakeLists.txt`. Shared
driver, emulator and policy code lives in [common](../common). Follow the
[lab guide](../LAB_GUIDE.md) and record actual observations. See
[VALIDATION.md](../VALIDATION.md) for the checks performed when publishing.

## Porting boundary

The native board route validates software behavior. For physical hardware,
select a real controller and pinctrl, use the real peripheral protocol, check
API/PM support and retain target measurements. Synthetic GPIO injection and
register values are not board wiring or a datasheet replacement.
