# Source baseline and adaptation notes

All authored firmware targets the APIs in **Zephyr v4.2.0** (commit
`413b789deb391d3a37d06b463288a5fe765ee57e`). The source was read directly while
writing the examples. The full presentation retains its per-slide references.

- Zephyr: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0
- SMP reference app/config/board list: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr
- MCUboot design: https://docs.mcuboot.com/design.html
- Zephyr sysbuild: https://docs.zephyrproject.org/4.2.0/build/sysbuild/index.html
- FRDM-RW612 board: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0/boards/nxp/frdm_rw612
- NVS example: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0/samples/subsys/nvs
- API headers: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0/include/zephyr
- MQTT publisher reference: https://github.com/zephyrproject-rtos/zephyr/tree/v4.2.0/samples/net/mqtt_publisher

The BLE SMP advertising UUIDs and connection-recycling pattern follow the
upstream SMP sample. The implementation is newly authored; upstream projects
retain their licenses. No upstream example private key is distributed.

Practical changes from the compact slide excerpts:

- NVS geometry is discovered and validated rather than assuming 4 KiB erases.
  The standalone pack reserves `storage_partition`; the slide's
  `app_store_partition` was an assumed application-overlay label.
- Persistent config uses an explicit 12-byte little-endian format instead of
  storing compiler struct layout, so schema and representation are visible.
- BLE notifications check link security and subscription before sending; CCC
  permissions require encryption. Pairing/operator authorization remain separate.
- SPI async uses the actual v4.2 `spi_transceive_cb` API.
- Buffers remain alive after an async wait deadline until completion. No timeout
  is presented as cancellation.
- The monitor's settings snapshot is immutable after workers start. A runtime
  settings interface needs a validated queue and synchronized update path.
