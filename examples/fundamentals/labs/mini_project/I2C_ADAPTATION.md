# Replacing simulated acquisition with TMP117

The default mini-project deliberately uses a simulated source and runs without
a sensor. `i2c.overlay` and `i2c.conf` describe optional hardware. Adding them
alone does not change acquisition. First complete lab06_i2c on the board.

1. Copy the I2C includes, `i2c_dt_spec`, read and signed conversion from lab06.
2. In main, check `i2c_is_ready_dt` before opening start_gate. On failure,
   keep workers blocked, report the failure, and choose a recovery policy.
3. In produce, replace only the `milli_c` simulation with a checked read.
   Do not enqueue an uninitialized value after a failed transaction.
4. Add a validity/status field if consumers need error notifications.
5. Account for I2C transaction time and the controller driver's timeout.
   The queue's 5 ms timeout does not bound I2C transfer duration.
6. Build from the application directory:

```sh
west build -p always -d build/stm32 -b stm32f4_disco/stm32f407xx . -- \
  -DEXTRA_CONF_FILE=i2c.conf -DDTC_OVERLAY_FILE=i2c.overlay
west flash -d build/stm32 -r openocd
```

A binary semaphore coalesces overdue sampling ticks. Count overruns or use a
counted queue if every sampling request must be preserved. Queue depth and
priorities in this teaching example are starting values, not timing guarantees.
