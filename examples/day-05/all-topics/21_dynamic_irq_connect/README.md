# Example 21: Runtime irq_connect_dynamic

**QEMU Cortex-M3 only**

Connect the interrupt handler using a runtime IRQ number.

**How it works**

The architecture must support dynamic interrupts and the option must be enabled. The example disables and clears the source before connection. It does not replace a currently active driver IRQ.

**Expected observation**

One software-pended interrupt wakes main, which reports result 0.

**Try this change**

Compare the generated software ISR table with the static example. Do not disconnect or replace a handler while its source can still run.


## Build

Run inside an initialized Zephyr workspace, from the repository root:

```sh
west build -p always -b qemu_cortex_m3 examples/day-05/all-topics/21_dynamic_irq_connect -d build/day5-21
```

Then run `west build -d build/day5-21 -t run`.

For GPIO/UART projects configure the required devicetree aliases and pin routing first. `.example` overlays require a real controller label. Hardware behavior remains unverified.
