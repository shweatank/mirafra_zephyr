# Example 10: Device config, data, API and two instances

**Portable kernel example**

Exercise a real device-object definition backed by synthetic RAM state.

**How it works**

The YAML binding validates initial-value. CMake compiles the driver. DT_INST_FOREACH_STATUS_OKAY creates one device per enabled matching node. Each instance owns its const config and mutable data. main checks readiness and calls the private API.

**Expected observation**

demo0 starts at 10 and demo1 at 100. Updating demo0 to 42 leaves demo1 at 100.

**Try this change**

Change one initial-value, inspect zephyr.dts, and place a breakpoint in demo_init. This is a private supervisor API, not a complete hardware driver or userspace subsystem.


## Build

Run inside an initialized Zephyr workspace, from the repository root:

```sh
west build -p always -b YOUR_BOARD examples/day-05/all-topics/10_device_model_instances -d build/day5-10
```

Then flash using `west flash -d build/day5-10`.

For GPIO/UART projects configure the required devicetree aliases and pin routing first. `.example` overlays require a real controller label. Hardware behavior remains unverified.
