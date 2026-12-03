# Lab 3: A synthetic device driver

This device stores an integer in RAM. It teaches instance configuration, mutable
state, a private API table, devicetree binding, and automatic initialization.
It does not implement physical sensor registers, power management, or syscalls.

```sh
west build -p always -b native_sim/native/64 03_device_model -d build/day5-driver
west build -d build/day5-driver -t run
west build -d build/day5-driver -t initlevels
```

Expected: Initial value 10 and updated value 42. A hardware target can replace
native_sim. The app-local binding and app.overlay must remain within this app.

Exercises:

1. Change initial-value to 25 and rebuild.
2. Add a second enabled node with the same compatible and another initial value.
3. Obtain its device with DEVICE_DT_GET and verify the states stay independent.
4. Put a breakpoint in demo_init and explain why it runs before main.
5. Remove demo_driver.c from CMake and explain the resulting missing device.

The private API assumes the caller passes the correct demo device. For a public
Zephyr subsystem, use subsystem API metadata and syscall validation as required.
