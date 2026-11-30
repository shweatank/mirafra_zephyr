# Example 09: PRE_KERNEL to APPLICATION ordering

**Portable kernel example**

Observe init levels and priority ordering without using unavailable early services.

**How it works**

The linker arranges init entries. Zephyr executes each according to level and priority. The two POST_KERNEL callbacks demonstrate lower init priority numbers running first within the same level. These are not thread priorities.

**Expected observation**

The marker string is 12PQA. Other drivers and system init routines also run between these markers.

**Try this change**

Swap the two POST_KERNEL priorities. Also run west build -d build/day5-09 -t initlevels.


## Build

Run inside an initialized Zephyr workspace, from the repository root:

```sh
west build -p always -b YOUR_BOARD examples/day-05/all-topics/09_initialization_order -d build/day5-09
```

Then flash using `west flash -d build/day5-09`.

For GPIO/UART projects configure the required devicetree aliases and pin routing first. `.example` overlays require a real controller label. Hardware behavior remains unverified.
