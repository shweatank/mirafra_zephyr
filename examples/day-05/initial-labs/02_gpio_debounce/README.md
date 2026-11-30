# Lab 2: GPIO callbacks and teaching debounce

Requires a real GPIO controller with both-edge interrupts and an enabled `sw0`
alias. `led0` is optional. Check your board DTS and schematic. The GPIO driver
normally already owns its hardware IRQ, so do not reconnect that IRQ in app code.

```sh
west build -p always -b YOUR_BOARD 02_gpio_debounce -d build/day5-gpio
west flash -d build/day5-gpio
```

Replace YOUR_BOARD with your actual Zephyr board target. Watch the board console.
Expected: accepted logical state changes, press count, and raw edge count. With
an active-low button, logical 1 still means active/pressed. Both edges reset a
30 ms delayed work timeout. Workqueue load can add delay.

This is a teaching debounce policy. A new edge can race a running handler.
For strict quiet-interval guarantees, add a last-edge timestamp/generation check
or a sampled state machine. Measure the switch rather than treating 30 ms as a
universal specification. Disconnecting a floating input is not a valid test.
