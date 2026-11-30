# Example 20: Static IRQ_CONNECT and masking

**QEMU Cortex-M3 only**

Show a build-time connection and a software-pended regular interrupt.

**How it works**

IRQ_CONNECT installs static metadata although the macro appears inside main. A normal irq_lock masks this kernel-aware interrupt until unlock. Setting the NVIC pending bit provides a reproducible notification without touching a physical peripheral.

**Expected observation**

The handler gives the token after unlock and main reports result 0.

**Try this change**

Break in the handler and inspect the generated ISR table. For real hardware select and service an actual peripheral source through its driver instead of reusing IRQ 20.


## Build

Run inside an initialized Zephyr workspace, from the repository root:

```sh
west build -p always -b qemu_cortex_m3 examples/day-05/all-topics/20_static_irq_connect -d build/day5-20
```

Then run `west build -d build/day5-20 -t run`.

For GPIO/UART projects configure the required devicetree aliases and pin routing first. `.example` overlays require a real controller label. Hardware behavior remains unverified.
