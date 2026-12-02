# Defined queue timing interval

Twenty records capture cycles immediately before put and after get. The sample reports accumulated statistics outside the hot path.

## Build and run

Use [SETUP.md](../SETUP.md) with a Zephyr **v4.2.0** workspace. Set the absolute
`TD_DAY8` path and run from the west workspace root:

```sh
west build -p always -b native_sim/native/64 "$TD_DAY8/07_queue_latency" -d build/day8-07_queue_latency
build/day8-07_queue_latency/zephyr/zephyr.exe -no-rt -stop_at=3
```

## Observe and explain

It includes scheduling and potentially blocked put time. Native cycles may be zero and cannot certify MCU or ISR latency.

Read [src/main.c](src/main.c), [prj.conf](prj.conf) and `CMakeLists.txt`. Shared
driver, emulator and policy code lives in [common](../common). Follow the
[lab guide](../LAB_GUIDE.md) and record actual observations. See
[VALIDATION.md](../VALIDATION.md) for the checks performed when publishing.

## Porting boundary

The native board route validates software behavior. For physical hardware,
select a real controller and pinctrl, use the real peripheral protocol, check
API/PM support and retain target measurements. Synthetic GPIO injection and
register values are not board wiring or a datasheet replacement.
