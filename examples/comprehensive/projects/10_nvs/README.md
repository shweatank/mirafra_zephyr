# Persistent configuration with NVS

## Objective
Persist a boot counter in the board storage partition.

## Target and prerequisites
Flash hardware. Reference: Zephyr v4.2.0. Hardware baseline: nRF52840 DK unless overridden. No physical execution was performed by the author.

## Concepts
- NVS stores ID/value records in a flash area.
- A dedicated partition avoids overwriting executable images.
- Do not write on every fast sensor update; account for endurance and power loss.

## Build and run
Run from the extracted pack root inside an activated Zephyr workspace.
```sh
west build -p always -b nrf52840dk/nrf52840 projects/10_nvs -d build/10_nvs
west flash -d build/10_nvs
```

Verify storage_partition in the generated DTS before flashing. This lab assumes uniform erase pages in its selected two-sector area. A full-chip erase resets the counter; a normal reset does not.

## Expected behavior (not a captured result)
Reset increments a persisted boot counter. First boot initializes an absent record.

## Experiment and acceptance criteria
Reset three times and show monotonic increments. Record the partition range and prove it does not overlap MCUboot slots.

## Reference
https://docs.zephyrproject.org/4.2.0/services/storage/nvs/nvs.html
