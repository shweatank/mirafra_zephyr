# Single-producer ring and bounded parser

A synthetic frame arrives one byte at a time. The consumer keeps parser state across chunks and accepts length 1 through 8. The XOR check is a training checksum.

## Build and run

Use [SETUP.md](../SETUP.md) with a Zephyr **v4.2.0** workspace. Set the absolute
`TD_DAY8` path and run from the west workspace root:

```sh
west build -p always -b native_sim/native/64 "$TD_DAY8/04_ring_parser" -d build/day8-04_ring_parser
build/day8-04_ring_parser/zephyr/zephyr.exe -no-rt -stop_at=3
```

## Observe and explain

Expect one frame with payload length 2 and first sample 42. This does not authenticate data or implement UART/DMA reception.

Read [src/main.c](src/main.c), [prj.conf](prj.conf) and `CMakeLists.txt`. Shared
driver, emulator and policy code lives in [common](../common). Follow the
[lab guide](../LAB_GUIDE.md) and record actual observations. See
[VALIDATION.md](../VALIDATION.md) for the checks performed when publishing.

## Porting boundary

The native board route validates software behavior. For physical hardware,
select a real controller and pinctrl, use the real peripheral protocol, check
API/PM support and retain target measurements. Synthetic GPIO injection and
register values are not board wiring or a datasheet replacement.
