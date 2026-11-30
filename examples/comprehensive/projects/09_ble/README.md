# BLE advertising, GATT and notifications

## Objective
Expose a readable and notifiable counter through a custom GATT service.

## Target and prerequisites
BLE hardware. Reference: Zephyr v4.2.0. Hardware baseline: nRF52840 DK unless overridden. No physical execution was performed by the author.

## Concepts
- GAP advertising allows discovery; GATT defines services and characteristics.
- A connected client must enable the CCC descriptor before notifications.
- This unpaired teaching service is not a production security design.

## Build and run
Run from the extracted pack root inside an activated Zephyr workspace.
```sh
west build -p always -b nrf52840dk/nrf52840 projects/09_ble -d build/09_ble
west flash -d build/09_ble
```

Use an nRF52840 DK and a BLE GATT client such as nRF Connect. Scan for TechDhabaCounter, connect, read the custom characteristic and enable notifications. Disconnect/reconnect behavior is an extension; reboot to restart advertising in this starter.

## Expected behavior (not a captured result)
A four-byte little-endian counter changes once per second. No client means notification errors can be expected.

## Experiment and acceptance criteria
Capture UUID, read value and at least five notifications. Add security permissions and pairing only after defining a threat model.

## Reference
https://docs.zephyrproject.org/4.2.0/connectivity/bluetooth/api/gatt.html
