# GPIO callback and deferred work

A native GPIO emulator injects ten rising edges. The callback increments an atomic counter and submits work. The worker exchanges and drains the counter.

## Build and run

Use [SETUP.md](../SETUP.md) with a Zephyr **v4.2.0** workspace. Set the absolute
`TD_DAY8` path and run from the west workspace root:

```sh
west build -p always -b native_sim/native/64 "$TD_DAY8/02_gpio_deferred" -d build/day8-02_gpio_deferred
build/day8-02_gpio_deferred/zephyr/zephyr.exe -no-rt -stop_at=3
```

## Observe and explain

Expect total=10 and pending=0. A native emulated callback is not evidence of a physical interrupt context or real interrupt latency.

Read [src/main.c](src/main.c), [prj.conf](prj.conf) and `CMakeLists.txt`. Shared
driver, emulator and policy code lives in [common](../common). Follow the
[lab guide](../LAB_GUIDE.md) and record actual observations. See
[VALIDATION.md](../VALIDATION.md) for the checks performed when publishing.

## Porting boundary

The native board route validates software behavior. For physical hardware,
select a real controller and pinctrl, use the real peripheral protocol, check
API/PM support and retain target measurements. Synthetic GPIO injection and
register values are not board wiring or a datasheet replacement.
