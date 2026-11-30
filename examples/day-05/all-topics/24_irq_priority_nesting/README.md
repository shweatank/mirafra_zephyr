# Example 24: Interrupt priorities and nesting

**QEMU Cortex-M3 only**

Show that a more urgent hardware interrupt can interrupt an ISR.

**How it works**

The low ISR appends 1, pends a more urgent IRQ, then appends 3. The high handler appends 2 using an atomic slot allocation. The resulting array records actual callback order. Both IRQ priorities are normal kernel-aware priorities. These numbers are unrelated to application thread priorities.

**Expected observation**

The trace is 1, 2, 3 when the high IRQ interrupts the low handler.

**Try this change**

Change the high IRQ to a less urgent priority, such as 4. Expect 1, 3, 2 and the intentionally strict original-order check to return -EIO. Restore priority 1 for the original example.


## Build

Run inside an initialized Zephyr workspace, from the repository root:

```sh
west build -p always -b qemu_cortex_m3 examples/day-05/all-topics/24_irq_priority_nesting -d build/day5-24
```

Then run `west build -d build/day5-24 -t run`.

For GPIO/UART projects configure the required devicetree aliases and pin routing first. `.example` overlays require a real controller label. Hardware behavior remains unverified.
