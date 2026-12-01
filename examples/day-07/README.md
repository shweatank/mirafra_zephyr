# TechDhaba Zephyr RTOS Day 7 — example code

Firmware Security, Updates & Capstone Deployment  
Presenter: Prashant Soni · API baseline: Zephyr **v4.2.0**

Start with [SETUP.md](SETUP.md), then use the table below. Each application has
its own `CMakeLists.txt`, `prj.conf`, complete C sources and README. Build one
application at a time. The 86-slide deck's original snippets are teaching
excerpts; the code here supplies their includes, declarations and support logic.

The [slide-to-code map](SLIDE_CODE_MAP.csv) accounts for every slide containing
code or a command transcript. [The lab guide](LAB_GUIDE.md) covers the five
practical exercises. [Validation](VALIDATION.md) records what was actually run.

| Application | Topic | Target / requirement |
| --- | --- | --- |
| [01_signed_ota](01_signed_ota) | Signed MCUboot image and BLE SMP update | `nrf52840dk/nrf52840` |
| [02_pipeline](02_pipeline) | Sensor, dispatcher, telemetry and event queues | `native_sim/native/64` |
| [03_sensor](03_sensor) | Sensor API with the RW612 P3T1755 | `frdm_rw612/rw612` |
| [04_i2c_sync](04_i2c_sync) | Synchronous I2C register read | `frdm_rw612/rw612` |
| [05_spi_sync](05_spi_sync) | Synchronous SPI transaction | `YOUR_BOARD` |
| [06_i2c_async](06_i2c_async) | I2C callback and persistent buffer ownership | `frdm_rw612/rw612` |
| [07_spi_async](07_spi_async) | SPI callback and persistent buffer ownership | `YOUR_BOARD` |
| [08_nvs_settings](08_nvs_settings) | NVS mount, schema validation and retained settings | `native_sim/native/64` |
| [09_ble_telemetry](09_ble_telemetry) | Eight-byte encrypted BLE notifications | `nrf52840dk/nrf52840` |
| [10_mqtt_tls](10_mqtt_tls) | MQTT client with TLS CA and hostname verification | `YOUR_NETWORK_BOARD` |
| [11_runtime_pm](11_runtime_pm) | Balanced runtime PM get and put | `native_sim/native/64` |
| [12_userspace_mpu](12_userspace_mpu) | User thread, memory domain and object permission | `qemu_cortex_m3` |
| [13_dt_driver](13_dt_driver) | Devicetree binding and DEVICE_DT_DEFINE | `native_sim/native/64` |
| [14_update_coordination](14_update_coordination) | Serialize storage with update work | `native_sim/native/64` |


Shared adapters live in [common](common). The pipeline can run with console
telemetry and synthetic readings before hardware is available; enabling the
sensor/BLE/NVS fragments changes those adapters to the real APIs. The signed
OTA application is separate so boot recovery can be studied independently.
Joining it to the monitor is a capstone integration task, including real update
callbacks, flash ownership, required health checks and a board-approved layout.

## Quick host checks

```sh
python3 examples/day-07/tools/run_host_checks.py
```

## Presentation

[Editable PowerPoint](../../presentations/day-07/TechDhaba_Zephyr_Day7.pptx) ·
[Slide text and speaker notes](../../notes/day-07/TechDhaba_Zephyr_Day7_Slides_and_Notes.md) ·
[Native editable presentation](https://chatgpt.com/space/page_75b6e650b33c8191b7e3b1b8fcb7d011)

The native link requires access to the owner's ChatGPT account. The PPTX in this
repository is the portable copy. Do not commit private signing keys, Wi-Fi
credentials or broker passwords. This pack contains no release keys.
