# Example 26: Static threads without an application main

**Portable kernel example**

Connect the earlier no-main question to static thread registration.

**How it works**

K_THREAD_DEFINE creates thread metadata and stack storage. Zephyr initializes these workers during startup and the scheduler runs them. The entry functions are not ordinary calls from application main.

**Expected observation**

Four reports from each worker. Once they return and main has ended, idle work can continue.

**Try this change**

Add int main(void) that prints once and returns. Explain why the registered worker threads still execute.


## Build

Run inside an initialized Zephyr workspace, from the repository root:

```sh
west build -p always -b YOUR_BOARD examples/day-05/all-topics/26_static_threads_without_main -d build/day5-26
```

Then flash using `west flash -d build/day5-26`.

For GPIO/UART projects configure the required devicetree aliases and pin routing first. `.example` overlays require a real controller label. Hardware behavior remains unverified.
