# MQTT client with TLS CA and hostname verification

Provide your broker hostname, trusted public CA, provisioned interface, route/DNS and valid clock. Certificates and connectivity are environment-specific. Publishes labelled synthetic payloads at QoS 0. Reconnection policy is left visible in the source for extension.

## Build

Activate the Zephyr workspace environment and set the absolute `TD_DAY7` path as
shown in [SETUP.md](../SETUP.md). Run from the west workspace root:

```sh
west build -p always -b YOUR_NETWORK_BOARD "$TD_DAY7/10_mqtt_tls" -d build/day7-10_mqtt_tls
```

Run `tools/prepare_ca.py` and set the broker hostname/network configuration first, as shown in SETUP.md. No broker endpoint or certificate is invented.

## Read the source

Start at [src/main.c](src/main.c), then inspect [prj.conf](prj.conf) and the local
CMake file. Shared logic/adapters are in [common](../common).

## Verify

Record the target, generated `.config` and `zephyr.dts`, return codes and serial
output. For simulator applications use `zephyr.exe -stop_at=N` with a suitable
simulated duration. For hardware use `west flash -d BUILD_DIRECTORY` with the
correct probe and monitor the configured console.

See [VALIDATION.md](../VALIDATION.md) for actual checks. Board wiring, timing,
radio operation, MCUboot recovery and physical power behavior require hardware
verification. [LAB_GUIDE.md](../LAB_GUIDE.md) gives exercises and evidence.
