# TechDhaba Zephyr RTOS Day 8

**Advanced Drivers, Debugging and Production Readiness**  
Prashant Soni · API baseline **Zephyr v4.2.0**

Day 8 is an advanced extension to the original seven-day outline. It continues
the Day 7 capstone with a custom driver, an actual I2C emulator, ownership
examples, fault-driven tests and reproducible engineering evidence.

Start with [SETUP.md](SETUP.md), then [LAB_GUIDE.md](LAB_GUIDE.md). Every example
has complete source and independent CMake/configuration inputs.

| Example | Focus |
| --- | --- |
| [01_custom_i2c_driver](01_custom_i2c_driver) | Custom I2C device driver |
| [02_gpio_deferred](02_gpio_deferred) | GPIO callback and deferred work |
| [03_slab_fifo](03_slab_fifo) | Slab/FIFO buffer ownership |
| [04_ring_parser](04_ring_parser) | Single-producer ring and bounded parser |
| [05_config_snapshot](05_config_snapshot) | Consistent settings snapshot |
| [06_bounded_retry](06_bounded_retry) | Bounded retry policy |
| [07_queue_latency](07_queue_latency) | Defined queue timing interval |
| [08_diagnostics](08_diagnostics) | Thread names, logs and stack query |
| [09_fault_debug](09_fault_debug) | Controlled fatal/debug exercise |
| [10_driver_runtime_pm](10_driver_runtime_pm) | Runtime PM inside the custom driver |
| [11_health_supervisor](11_health_supervisor) | Progress-based health supervision |
| [12_driver_capstone](12_driver_capstone) | Integrated driver acquisition pipeline |


[tests/driver](tests/driver) exercises the production driver through a real Zephyr
I2C emulator. [tests/policy](tests/policy) tests the production parser/retry/health
helpers. [SLIDE_CODE_MAP.csv](SLIDE_CODE_MAP.csv) links all 31 code/command slides
to their complete source files.

## Quick checks

```sh
python3 examples/day-08/tools/run_host_checks.py
```

This needs Python 3 and host GCC, with no extra Python packages. Zephyr builds
need the official workspace dependencies and a native Linux toolchain.

## Presentation and notes

[76-slide editable PowerPoint](../../presentations/day-08/TechDhaba_Zephyr_Day8.pptx) ·
[Complete slide notes](../../notes/day-08/TechDhaba_Zephyr_Day8_Slides_and_Notes.md) ·
[Native editable presentation](https://chatgpt.com/space/page_ee92fe39904081918bff798db78dbc3c)

The native link requires the owner's access; the PPTX is the portable repository
copy. Read [VALIDATION.md](VALIDATION.md) for actual build/run scope. A
[detailed post draft](../../notes/day-08/TechDhaba_Zephyr_Day8_Post.md) is included
with the training notes.
