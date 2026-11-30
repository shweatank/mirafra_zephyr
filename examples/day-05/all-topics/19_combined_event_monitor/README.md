# Example 19: Timer and button records reach one worker

**Hardware GPIO, optional sw0**

Combine event producers without performing reporting in the ISR.

**How it works**

Both callback paths send the same fixed-size event type. Each source has its own sequence counter. main is the processing worker. Without sw0 the program runs with timer events only. The raw button input is intentionally not debounced.

**Expected observation**

source 0 reports periodic timer events and source 1 reports active button edges when a supported button exists.

**Try this change**

Use Example 13 to replace raw button events with accepted stable transitions. Keep event producers non-blocking and count rejected records.


## Build

Run inside an initialized Zephyr workspace, from the repository root:

```sh
west build -p always -b YOUR_BOARD examples/day-05/all-topics/19_combined_event_monitor -d build/day5-19
```

Then flash using `west flash -d build/day5-19`.

For GPIO/UART projects configure the required devicetree aliases and pin routing first. `.example` overlays require a real controller label. Hardware behavior remains unverified.
