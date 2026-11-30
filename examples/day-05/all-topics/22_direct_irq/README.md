# Example 22: A direct ISR without kernel calls

**QEMU Cortex-M3 only**

Observe a direct interrupt entry separately from zero-latency behavior.

**How it works**

The ISR declaration and connection use the direct macros. The handler changes one aligned word and returns zero. The selected normal priority still follows normal masking. The volatile single-writer observation is Cortex-M-specific, not a general SMP synchronization technique.

**Expected observation**

A count of 1. No semaphore, work submission or printing occurs in the direct handler.

**Try this change**

Compare masking with the next example. Do not conclude that every direct ISR is a zero-latency interrupt.


## Build

Run inside an initialized Zephyr workspace, from the repository root:

```sh
west build -p always -b qemu_cortex_m3 examples/day-05/all-topics/22_direct_irq -d build/day5-22
```

Then run `west build -d build/day5-22 -t run`.

For GPIO/UART projects configure the required devicetree aliases and pin routing first. `.example` overlays require a real controller label. Hardware behavior remains unverified.
