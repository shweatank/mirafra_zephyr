# TechDhaba Zephyr connected applications

Baseline: upstream Zephyr v4.2.0. Reference board: nrf52840dk/nrf52840.

## Validation status
The examples were reviewed against the API baseline and statically inspected. They have not been compiled with the Zephyr SDK or tested on hardware in this environment. Execute the lab acceptance tests before classroom or product deployment.

## Build
From the extracted examples directory, in an initialized Zephyr workspace:
```sh
west build -p always -b nrf52840dk/nrf52840 01_zbus
west flash
```
Substitute 02_ble_custom, 03_raw_nvs, 04_settings or 07_capstone.
For the module demo:
```sh
west build -p always -b nrf52840dk/nrf52840 05_module_app -- -DZEPHYR_EXTRA_MODULES=$PWD/td_utils
```
For the MCUboot demo:
```sh
west build -p always -b nrf52840dk/nrf52840 --sysbuild 06_mcuboot_app
west flash
```
## Storage ownership
03_raw_nvs mounts storage_partition directly. 04_settings and 07_capstone use settings as the sole owner. Never combine their raw mounts over the same region. Use disposable lab flash contents. Ordinary west flash can preserve storage depending on runner behavior. Full chip erase destroys configuration and bonds.

## Capstone protocol
Service UUID: 8f150001-7a42-4c31-9b51-66778899aabb.
Counter UUID: 8f150002-7a42-4c31-9b51-66778899aabb (read + notify).
Period UUID: 8f150003-7a42-4c31-9b51-66778899aabb (encrypted write).
Both values use unsigned 32-bit little endian encoding. Period range: 100..60000 ms. Successful write means accepted in RAM. Console reports save result. Use a status protocol in production.

## Adaptation
STM32F407 has no integrated BLE controller. Use supported external HCI hardware or a BLE-capable board. NXP and STM32 targets need compatible drivers, flash geometry, storage_partition and board-specific boot/slot support. Do not apply the illustrative partition .txt directly.

## Recipes
Files ending in .txt are replacement recipes or conceptual references, not complete standalone C translation units. The complete applications use src/main.c. The boot health check intentionally returns true after a delay and must be replaced for real products. The boot lab does not implement DFU transport.

## Security
Development MCUboot keys are not production keys. The BLE capstone requires encryption for configuration, but does not implement authenticated MITM-resistant provisioning or product authorization.
