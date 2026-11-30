# Example 23: A zero-latency IRQ while normal IRQs are locked

**QEMU Cortex-M3 only**

Observe the kernel masking distinction without calling kernel services from the handler.

**How it works**

On the supported Cortex-M3 setup, the configured zero-latency priority remains unmasked by ordinary irq_lock. The handler only updates its dedicated word and returns zero. This does not measure physical latency or establish an SMP-safe handoff.

**Expected observation**

The word is already 1 while the normal kernel interrupt lock remains held.

**Try this change**

Compare with Example 20. Never add printk, k_sem_give, k_work_submit or a kernel lock to this handler. A real peripheral still requires its own source-servicing sequence.


## Build

Run inside an initialized Zephyr workspace, from the repository root:

```sh
west build -p always -b qemu_cortex_m3 examples/day-05/all-topics/23_zero_latency_irq -d build/day5-23
```

Then run `west build -d build/day5-23 -t run`.

For GPIO/UART projects configure the required devicetree aliases and pin routing first. `.example` overlays require a real controller label. Hardware behavior remains unverified.
