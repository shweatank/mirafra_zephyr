# Example 25: Queue overflow and a visible loss policy

**Portable kernel example**

Demonstrate a producer that is faster than its consumer.

**How it works**

The producer creates one record every 10 ms. The consumer waits 100 ms after each received record. An eight-record queue fills and records are dropped, which creates visible sequence gaps.

**Expected observation**

A rising drop count and gaps in accepted sequence numbers.

**Try this change**

Increase queue depth, then run longer. Explain why extra space cannot fix a permanent throughput mismatch.


## Build

Run inside an initialized Zephyr workspace, from the repository root:

```sh
west build -p always -b YOUR_BOARD examples/day-05/all-topics/25_queue_overload -d build/day5-25
```

Then flash using `west flash -d build/day5-25`.

For GPIO/UART projects configure the required devicetree aliases and pin routing first. `.example` overlays require a real controller label. Hardware behavior remains unverified.
