# TechDhaba — 20 Zephyr + MCUboot examples

Prepared for Prashant Soni. Focus: observable experiments, commented C, and expected outcomes.

## Scope and validation

Examples 01–10 are separate Zephyr application source projects. Examples 11–20 are integration/security experiments and command recipes, not ten additional C applications. Each C lab includes main.c, CMakeLists.txt, prj.conf, sysbuild.conf and a README. No NXP board model was provided, so no flash addresses, board overlay, signing-key configuration or transport are invented. These are teaching templates reviewed against official documentation; they have NOT been compiled against a Zephyr checkout or tested on hardware here. APIs follow common Zephyr 4.x usage; verify symbols and sample filenames against your pinned release (including 4.2).

All rollback labs assume a confirmed App1 baseline and a swap-capable MCUboot build. They do not apply unchanged to overwrite-only, direct-XIP, RAM-load, encrypted-image, multi-image or external-flash configurations. App1/App2 mean versions of one application; image index 1 in multi-image APIs means another image pair, NOT the secondary slot of image index 0.

## Flash flow

| Event | Primary slot | Secondary slot |
|---|---|---|
| Before update | confirmed App1 | empty/stale |
| After upload | confirmed App1 | signed App2 |
| After test swap | unconfirmed App2 | retained App1 |
| App2 confirmed | accepted App2 | retained App1 |
| Reset without confirmation | App1 restored | App2 |

MCUboot, not the application, performs the swap. Slot trailers hold update state; never overwrite them casually. Scratch/move/offset swaps have different partition and spare-sector requirements. Scratch is not required by every algorithm. In offset-swap mode image placement in secondary is offset-aware; do not blindly write at slot1 base. Use your release's image-management writer.

## Build and run an application lab

Inside an initialized Zephyr workspace with the matching SDK and MCUboot module, use a real board target in place of BOARD_TARGET:

```bash
west build --sysbuild -b BOARD_TARGET /absolute/path/to/lab01_app1_baseline -d build-app1
west flash -d build-app1
```

This is INITIAL provisioning only: confirm the runner's erase behavior and the generated partition map first. The board must already define compatible MCUboot partitions and chosen code partition, or you must supply a validated overlay to both bootloader and application builds. Sysbuild enables MCUboot; it does not guarantee a usable partition layout or rollback algorithm for every board. Inspect each domain's generated .config and zephyr.dts.

Build a chosen App2 lab into a separate directory using the same board, partition layout, MCUboot configuration and signing trust root. Set signed image versions using the image-version mechanism supported by your release (commonly CONFIG_MCUBOOT_IMGTOOL_SIGN_VERSION in the application). Printed version text does not change the header. Locate the application domain's zephyr.signed.bin in the sysbuild output; do not upload merged.hex, the bootloader binary or zephyr.bin without the required MCUboot header/signature. Never flash App2 over App1 with a debugger when you intend to demonstrate an OTA swap.

For an end-to-end download workflow, use a separately configured MCUmgr transport or integrate lab logic into a copy of smp_svr. The standalone C labs do not enable MCUmgr, UART download, BLE or a shell. A baseline containing only lab01 cannot receive an upload by itself. When integrating, merge source logic into existing initialization; never add a second main(). Preserve the sample's management initialization and do not block it with a deliberate failure loop until services are initialized.

## Sources

- https://docs.zephyrproject.org/latest/doxygen/html/group__mcuboot__api.html
- https://docs.zephyrproject.org/latest/services/device_mgmt/dfu.html
- https://docs.zephyrproject.org/latest/samples/subsys/mgmt/mcumgr/smp_svr/README.html
- https://docs.mcuboot.com/design.html
- https://docs.mcuboot.com/imgtool.html

Latest documentation may describe features absent from your pinned version. Consult matching release documentation/source before changing Kconfig.

## 01 — App1 baseline

Initially flash this image with MCUboot. It deliberately accepts itself; use health-gated confirmation for real firmware. Build metadata must also carry version 1.0.0; the printed string does not set the signed image version.

Source: `lab01_app1_baseline/src/main.c`.

```c
#include <zephyr/kernel.h>       /* Thread delays and kernel APIs. */
#include <zephyr/dfu/mcuboot.h>  /* MCUboot state and upgrade APIs. */
#include <zephyr/sys/printk.h>   /* Console output. */
#include <zephyr/sys/reboot.h>   /* Software reset. */

static void heartbeat(void)
{
    while (1) {                         /* Keep the demonstration alive. */
        printk("Application alive\n");   /* Observe which firmware is running. */
        k_sleep(K_SECONDS(5));          /* Yield to other threads. */
    }
}


int main(void)
{
    printk("APP1 v1.0.0: baseline firmware\n");
    /* Baseline acceptance is deliberate for this teaching image only. */
    int err = boot_write_img_confirmed();
    printk("Baseline confirmation result: %d\n", err);
    heartbeat(); /* Continue normal application operation. */
    return 0;
}
```

## 02 — App2 confirms after a demonstration check

Upload this as a test image. Expect App2 to remain active after confirmation and a later reset. The placeholder check always succeeds and must be replaced.

Source: `lab02_app2_confirm/src/main.c`.

```c
#include <zephyr/kernel.h>       /* Thread delays and kernel APIs. */
#include <zephyr/dfu/mcuboot.h>  /* MCUboot state and upgrade APIs. */
#include <zephyr/sys/printk.h>   /* Console output. */
#include <zephyr/sys/reboot.h>   /* Software reset. */

static void heartbeat(void)
{
    while (1) {                         /* Keep the demonstration alive. */
        printk("Application alive\n");   /* Observe which firmware is running. */
        k_sleep(K_SECONDS(5));          /* Yield to other threads. */
    }
}


int main(void)
{
    printk("APP2 v2.0.0: trial firmware\n");
    if (!boot_is_img_confirmed()) { /* Only process an unconfirmed trial. */
        k_sleep(K_SECONDS(3));     /* Simulate initialization time. */
        bool healthy = true;      /* Replace with real subsystem checks. */
        if (healthy) {
            int err = boot_write_img_confirmed(); /* Accept this image. */
            printk("Confirmation returned %d\n", err);
            if (err != 0) {
                sys_reboot(SYS_REBOOT_COLD); /* Revert on confirmation failure. */
            }
        } else {
            sys_reboot(SYS_REBOOT_COLD); /* Reset without confirming. */
        }
    }
    heartbeat(); /* Continue normal application operation. */
    return 0;
}
```

## 03 — Failed trial rolls back

Upload using image test, never image confirm. On the test boot this image resets; the next boot should restore App1. Requires swap/test/revert support and an accepted baseline.

Source: `lab03_failed_trial/src/main.c`.

```c
#include <zephyr/kernel.h>       /* Thread delays and kernel APIs. */
#include <zephyr/dfu/mcuboot.h>  /* MCUboot state and upgrade APIs. */
#include <zephyr/sys/printk.h>   /* Console output. */
#include <zephyr/sys/reboot.h>   /* Software reset. */

static void heartbeat(void)
{
    while (1) {                         /* Keep the demonstration alive. */
        printk("Application alive\n");   /* Observe which firmware is running. */
        k_sleep(K_SECONDS(5));          /* Yield to other threads. */
    }
}


int main(void)
{
    printk("APP2: deliberate health-check failure\n");
    if (!boot_is_img_confirmed()) { /* Fail only the trial, not accepted boots. */
        k_sleep(K_SECONDS(3));
        printk("Resetting WITHOUT confirmation\n");
        sys_reboot(SYS_REBOOT_COLD); /* MCUboot restores confirmed App1. */
    }
    heartbeat(); /* Continue normal application operation. */
    return 0;
}
```

## 04 — App1 requests a test upgrade

Prerequisite: a complete compatible signed image is already in the secondary slot. This lab has no upload transport. The request does not validate or download the image. Run on a confirmed baseline, and ensure the staged firmware does not repeat this request on every boot.

Source: `lab04_request_test/src/main.c`.

```c
#include <zephyr/kernel.h>       /* Thread delays and kernel APIs. */
#include <zephyr/dfu/mcuboot.h>  /* MCUboot state and upgrade APIs. */
#include <zephyr/sys/printk.h>   /* Console output. */
#include <zephyr/sys/reboot.h>   /* Software reset. */

static void heartbeat(void)
{
    while (1) {                         /* Keep the demonstration alive. */
        printk("Application alive\n");   /* Observe which firmware is running. */
        k_sleep(K_SECONDS(5));          /* Yield to other threads. */
    }
}


int main(void)
{
    printk("Requesting a previously staged image\n");
    int err = boot_request_upgrade(BOOT_UPGRADE_TEST); /* Mark secondary pending. */
    if (err == 0) {
        sys_reboot(SYS_REBOOT_COLD); /* MCUboot validates and installs it. */
    }
    printk("Upgrade request failed: %d\n", err);
    heartbeat(); /* Continue normal application operation. */
    return 0;
}
```

## 05 — Permanent upgrade request

Prerequisite: secondary contains the signed replacement image. Compare with lab04: this request does not depend on subsequent app confirmation. A failed application may need a separate recovery path. MCUboot still performs its configured validation.

Source: `lab05_request_permanent/src/main.c`.

```c
#include <zephyr/kernel.h>       /* Thread delays and kernel APIs. */
#include <zephyr/dfu/mcuboot.h>  /* MCUboot state and upgrade APIs. */
#include <zephyr/sys/printk.h>   /* Console output. */
#include <zephyr/sys/reboot.h>   /* Software reset. */

static void heartbeat(void)
{
    while (1) {                         /* Keep the demonstration alive. */
        printk("Application alive\n");   /* Observe which firmware is running. */
        k_sleep(K_SECONDS(5));          /* Yield to other threads. */
    }
}


int main(void)
{
    /* Use only after deciding to give up trial-boot rollback for this update. */
    int err = boot_request_upgrade(BOOT_UPGRADE_PERMANENT);
    if (err == 0) {
        sys_reboot(SYS_REBOOT_COLD); /* Ask MCUboot to install permanently. */
    }
    printk("Permanent request failed: %d\n", err);
    heartbeat(); /* Continue normal application operation. */
    return 0;
}
```

## 06 — Inspect confirmation and next boot action

This observer intentionally does not confirm itself. If installed as an unconfirmed test image it should report a revert condition and revert on reset. A request state is not proof that the signature has been validated.

Source: `lab06_boot_state/src/main.c`.

```c
#include <zephyr/kernel.h>       /* Thread delays and kernel APIs. */
#include <zephyr/dfu/mcuboot.h>  /* MCUboot state and upgrade APIs. */
#include <zephyr/sys/printk.h>   /* Console output. */
#include <zephyr/sys/reboot.h>   /* Software reset. */

static void heartbeat(void)
{
    while (1) {                         /* Keep the demonstration alive. */
        printk("Application alive\n");   /* Observe which firmware is running. */
        k_sleep(K_SECONDS(5));          /* Yield to other threads. */
    }
}


int main(void)
{
    printk("Confirmed: %d\n", boot_is_img_confirmed());
    int action = mcuboot_swap_type(); /* Read next action, not last action. */
    switch (action) {
    case BOOT_SWAP_TYPE_NONE: printk("No swap pending\n"); break;
    case BOOT_SWAP_TYPE_TEST: printk("Test upgrade pending\n"); break;
    case BOOT_SWAP_TYPE_PERM: printk("Permanent upgrade pending\n"); break;
    case BOOT_SWAP_TYPE_REVERT: printk("Revert expected on reset\n"); break;
    case BOOT_SWAP_TYPE_FAIL: printk("Swap failure state\n"); break;
    default: printk("Other/error action: %d\n", action); break;
    }
    heartbeat(); /* Continue normal application operation. */
    return 0;
}
```

## 07 — Read primary image version

Requires the conventional slot0_partition devicetree label. Reading a header parses metadata; it does not authenticate that metadata or validate a signature. Read the primary here to avoid secondary-offset assumptions in offset-swap mode.

Source: `lab07_primary_header/src/main.c`.

```c
#include <zephyr/kernel.h>       /* Thread delays and kernel APIs. */
#include <zephyr/dfu/mcuboot.h>  /* MCUboot state and upgrade APIs. */
#include <zephyr/sys/printk.h>   /* Console output. */
#include <zephyr/sys/reboot.h>   /* Software reset. */

static void heartbeat(void)
{
    while (1) {                         /* Keep the demonstration alive. */
        printk("Application alive\n");   /* Observe which firmware is running. */
        k_sleep(K_SECONDS(5));          /* Yield to other threads. */
    }
}

#include <zephyr/storage/flash_map.h> /* Partition-ID macros. */

int main(void)
{
    struct mcuboot_img_header header; /* MCUboot parsed-header representation. */
    int err = boot_read_bank_header(FIXED_PARTITION_ID(slot0_partition),
                                   &header, sizeof(header));
    if (err == 0 && header.mcuboot_version == 1) {
        printk("Primary version %u.%u.%u+%u\n",
               (unsigned)header.h.v1.sem_ver.major,
               (unsigned)header.h.v1.sem_ver.minor,
               (unsigned)header.h.v1.sem_ver.revision,
               (unsigned)header.h.v1.sem_ver.build_num);
    } else {
        printk("Header read error=%d, or unsupported format\n", err);
    }
    heartbeat(); /* Continue normal application operation. */
    return 0;
}
```

## 08 — Confirm only if a required GPIO device is ready

Requires a board with a led0 alias. This validates software readiness and GPIO calls, not actual light output or electrical integrity. Add feedback hardware if that is a health requirement.

Source: `lab08_gpio_health/src/main.c`.

```c
#include <zephyr/kernel.h>       /* Thread delays and kernel APIs. */
#include <zephyr/dfu/mcuboot.h>  /* MCUboot state and upgrade APIs. */
#include <zephyr/sys/printk.h>   /* Console output. */
#include <zephyr/sys/reboot.h>   /* Software reset. */

static void heartbeat(void)
{
    while (1) {                         /* Keep the demonstration alive. */
        printk("Application alive\n");   /* Observe which firmware is running. */
        k_sleep(K_SECONDS(5));          /* Yield to other threads. */
    }
}

#include <errno.h>                   /* ENODEV. */
#include <zephyr/drivers/gpio.h>       /* GPIO APIs. */
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);

int main(void)
{
    if (!device_is_ready(led.port)) { /* Validate the GPIO controller. */
        printk("Required GPIO controller unavailable\n");
        if (!boot_is_img_confirmed()) {
            sys_reboot(SYS_REBOOT_COLD); /* Reject an unhealthy trial. */
        }
        return -ENODEV;
    }
    int err = gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
    if (err == 0) {
        err = gpio_pin_set_dt(&led, 1); /* Drive the logical active level. */
    }
    if (err != 0) {
        printk("GPIO operation failed: %d\n", err);
        if (!boot_is_img_confirmed()) { sys_reboot(SYS_REBOOT_COLD); }
        return err;
    }
    if (!boot_is_img_confirmed()) {
        err = boot_write_img_confirmed(); /* Accept only after required checks. */
        if (err != 0) { sys_reboot(SYS_REBOOT_COLD); }
    }
    heartbeat(); /* Continue normal application operation. */
    return 0;
}
```

## 09 — Watchdog resets a hung trial

Requires a watchdog0 alias and driver supporting the requested window and reset mode. Test that the watchdog does not cause a reboot loop during MCUboot swap; persistent watchdogs require bootloader feeding or board-specific handling. This lab deliberately does not feed or disable the watchdog.

Source: `lab09_watchdog_rollback/src/main.c`.

```c
#include <zephyr/kernel.h>       /* Thread delays and kernel APIs. */
#include <zephyr/dfu/mcuboot.h>  /* MCUboot state and upgrade APIs. */
#include <zephyr/sys/printk.h>   /* Console output. */
#include <zephyr/sys/reboot.h>   /* Software reset. */

static void heartbeat(void)
{
    while (1) {                         /* Keep the demonstration alive. */
        printk("Application alive\n");   /* Observe which firmware is running. */
        k_sleep(K_SECONDS(5));          /* Yield to other threads. */
    }
}

#include <errno.h>                     /* Error constants. */
#include <zephyr/drivers/watchdog.h>     /* Hardware watchdog APIs. */

int main(void)
{
    if (boot_is_img_confirmed()) { /* Demonstrate the failure only on a trial. */
        printk("Already accepted; skipping intentional watchdog failure\n");
    } else {
        const struct device *wdt = DEVICE_DT_GET(DT_ALIAS(watchdog0));
        if (!device_is_ready(wdt)) { return -ENODEV; }
        struct wdt_timeout_cfg timeout = {
            .window = { .min = 0, .max = 5000 }, /* Nominal 5-second timeout. */
            .callback = NULL,                  /* Hardware reset, no callback. */
            .flags = WDT_FLAG_RESET_SOC,        /* Request SoC reset. */
        };
        int channel = wdt_install_timeout(wdt, &timeout);
        if (channel < 0) { return channel; }
        int err = wdt_setup(wdt, 0); /* Start the hardware watchdog. */
        if (err != 0) { return err; }
        printk("Trial: not feeding watchdog and not confirming image\n");
        while (1) { k_sleep(K_SECONDS(1)); } /* Simulated stalled application. */
    }
    heartbeat(); /* Continue normal application operation. */
    return 0;
}
```

## 10 — Button approval with a deadline

Requires sw0 alias and suitable board pull configuration. For clarity this accepts a held button and has no debounce; a product should require a debounced new press after startup. Hardware readiness/setup failures return without confirming; a user reset or independently configured watchdog is needed to revert in those paths.

Source: `lab10_button_accept/src/main.c`.

```c
#include <zephyr/kernel.h>       /* Thread delays and kernel APIs. */
#include <zephyr/dfu/mcuboot.h>  /* MCUboot state and upgrade APIs. */
#include <zephyr/sys/printk.h>   /* Console output. */
#include <zephyr/sys/reboot.h>   /* Software reset. */

static void heartbeat(void)
{
    while (1) {                         /* Keep the demonstration alive. */
        printk("Application alive\n");   /* Observe which firmware is running. */
        k_sleep(K_SECONDS(5));          /* Yield to other threads. */
    }
}

#include <errno.h>                   /* Error constants. */
#include <zephyr/drivers/gpio.h>       /* Button GPIO access. */
static const struct gpio_dt_spec button = GPIO_DT_SPEC_GET(DT_ALIAS(sw0), gpios);

int main(void)
{
    if (!boot_is_img_confirmed()) {
        if (!gpio_is_ready_dt(&button)) { return -ENODEV; }
        int err = gpio_pin_configure_dt(&button, GPIO_INPUT);
        if (err != 0) { return err; }
        bool approved = false;
        int64_t deadline = k_uptime_get() + 15000; /* 15-second approval window. */
        printk("Press sw0 to accept trial firmware\n");
        while (k_uptime_get() < deadline) {
            int pressed = gpio_pin_get_dt(&button); /* Logical, honors ACTIVE_LOW. */
            if (pressed < 0) { break; }             /* Treat read error as rejection. */
            if (pressed > 0) { approved = true; break; }
            k_sleep(K_MSEC(20));                    /* Poll without busy-waiting. */
        }
        if (approved) {
            err = boot_write_img_confirmed();      /* Persist acceptance. */
            if (err == 0) { printk("Trial accepted\n"); }
            else { sys_reboot(SYS_REBOOT_COLD); }
        } else {
            sys_reboot(SYS_REBOOT_COLD);            /* Timeout/error: revert. */
        }
    }
    heartbeat(); /* Continue normal application operation. */
    return 0;
}
```

## 11 — Serial MCUmgr test upgrade

Prerequisite: App1 and App2 both contain a working serial SMP image-management server, compatible signed images, and a host MCUmgr client. Configure a connection named dev for the actual port and baud. The following syntax is for the Go mcumgr CLI; other clients differ.

```bash
# Upload the signed replacement; let image management choose the inactive slot.
mcumgr -c dev image upload /absolute/path/to/app2/zephyr.signed.bin
# Read the returned versions and hashes; select the actual App2 hash.
mcumgr -c dev image list
# Replace APP2_HASH with the hash of the uploaded image.
mcumgr -c dev image test APP2_HASH
# Reset into MCUboot to perform installation.
mcumgr -c dev reset
```

Expected: App2 runs as a trial. If using lab02 behavior it self-confirms; if deliberately testing host confirmation, omit self-confirmation and run `mcumgr -c dev image confirm` after checking health. Run image list again. Do not combine a failing-trial lab with an expectation of manual confirmation before its immediate reset.

## 12 — BLE OTA using the same boot logic

Build the release-matching smp_svr Bluetooth configuration and verify advertisements, SMP service visibility, host connection and upload. Use a BLE-capable MCUmgr client, select the signed image, upload, mark test, reset, reconnect and confirm only after checks. Serial port connection dev from example 11 is not automatically a BLE connection. Do not assume an NXP board has a Bluetooth controller; it may require an external controller and transport.

Expected: same swap and confirmation behavior as serial. BLE is the transport, not the swap algorithm. Configure pairing/access control appropriate to the product; signature validation authenticates firmware but does not by itself authorize every management operation.

## 13 — Wrong signing key is rejected

1. Provision a baseline MCUboot that trusts lab key A.
2. Generate separate lab key B and build/sign App2 with B without changing MCUboot's trusted key.
3. Upload App2, request a test and reset.
4. Observe the image-management error or MCUboot signature rejection. Confirm App1 remains bootable.

```bash
# Run from the MCUboot repository root; these are disposable lab keys.
python3 scripts/imgtool.py keygen -k lab-A.pem -t ecdsa-p256
python3 scripts/imgtool.py keygen -k lab-B.pem -t ecdsa-p256
```

The bootloader's configured verification algorithm must match. Configure signing and the trusted public key through your release's build integration. Merely generating keys does not configure either build. Do not include private keys in source archives or on target flash.

## 14 — Corrupted signed image is rejected

Make a disposable copy and alter a byte inside its signed payload, leaving headers/lengths intact. The script locates payload start from the MCUboot header rather than guessing an address.

```python
from pathlib import Path
import struct
p = Path('app2.signed.bin')
b = bytearray(p.read_bytes())
if len(b) < 32:
    raise ValueError('File too short')
magic = struct.unpack_from('<I', b, 0)[0]
if magic != 0x96F3B83D:
    raise ValueError('Not a conventional MCUboot signed image')
header_size = struct.unpack_from('<H', b, 8)[0]
image_size = struct.unpack_from('<I', b, 12)[0]
if image_size == 0 or header_size + image_size > len(b):
    raise ValueError('Invalid payload bounds')
b[header_size + image_size // 2] ^= 0x01
Path('app2.corrupted.bin').write_bytes(b)
```

Upload corrupted copy and request a test. Expected: rejection during management verification or boot validation, with original App1 remaining bootable. Capture actual logs; successful transport upload alone is not successful authentication. This script assumes a conventional unencrypted signed image.

## 15 — Interrupted upload

Start a new App2 upload, interrupt the connection halfway, then reset without requesting a test. Expected: confirmed App1 boots; incomplete secondary must not be activated. Restart upload using the client's supported restart/resume mechanism and finish before image test. Do not request a test after every received chunk. A saved byte offset alone is insufficient to implement safe persistent resume: validate image identity, writer state, flash alignment and integrity.

## 16 — Reset/power loss during a swap

On a recoverable lab board with known-good App1/App2, request a test, then interrupt power during MCUboot swap. Restore power and capture boot logs. Expected: the selected algorithm resumes or recovers according to its supported flash assumptions, ultimately booting a valid image. Repeat at different points, verify data/configuration partitions, and keep a debugger recovery method. This is a destructive fault-injection experiment for a lab device, not proof of universal power-failure safety. Watchdog resets and flash-driver behavior must be included in qualification.

## 17 — Signed older version versus anti-rollback

Try installing an older image signed with the trusted key. Without an appropriate anti-rollback policy it may still be authentic and accepted. Signature verification answers who signed the image; it does not automatically prove freshness.

Create a security-counter-bearing image using your release's imgtool signing integration. The `--security-counter` value is meaningful only if the bootloader enforces it using the intended trusted monotonic storage. Do not assume setting the signed version or adding a counter alone prevents downgrade. MCUboot's software version-based downgrade prevention has algorithm restrictions; check the design for your exact version. Test counter update timing so that authorized trial rollback is still possible until confirmation.

Expected: a fully configured policy rejects an image below the accepted security floor. Do not advance irreversible counters on a trial before the recovery policy allows it.

## 18 — Preserve NVS/settings across firmware updates

Place configuration in a dedicated storage partition outside both image slots and any scratch area. With App1 save settings such as device_name and reporting_interval, then perform a test upgrade to App2 and reload them. Verify both successful upgrade and rollback.

Expected: image swapping preserves that separate partition, provided update/provisioning code does not mass-erase it. MCUboot does not automatically roll back NVS data. Make App2's data schema readable by App1 or defer destructive migration until acceptance. Prefer versioned, copy-on-write records for trial migration. Test incomplete records and power loss independently from image rollback.

## 19 — Custom UART/HTTP downloader architecture

Use this integration sequence, rather than copying a signed file to a guessed flash address:

1. Verify device/product compatibility and reserve the update operation; serialize against MCUmgr and other writers.
2. Select the correct inactive image area and placement for the chosen algorithm.
3. Initialize the release-matching flash_img writer with the correct partition/offset and erase strategy.
4. Feed contiguous signed-image chunks, checking every return value, maximum size and declared transfer length.
5. Flush the final buffered chunk using the writer's final-flush API.
6. Check exact transfer completion and integrity; let configured MCUboot validation authenticate before execution.
7. Only then call boot_request_upgrade(BOOT_UPGRADE_TEST), check its return and reset.
8. On the trial boot perform meaningful health checks and confirm only if they pass.

The flash_img API stores image data; it does not provide an HTTP client or an update protocol. Offset-swap secondary placement is special, and writer APIs vary by release. This example is an integration plan, deliberately not a board-independent raw flash-write function. For a practical working transport start with the release's smp_svr image-management implementation.

## 20 — Multi-image update: application plus another firmware component

This is different from App1/App2 versions in one slot pair. A dual-image system has image pair 0 and image pair 1, each with its own primary/secondary storage and build support.

```c
/* Integration fragment: both complete, compatible images are already staged. */
/* Include <zephyr/dfu/mcuboot.h>; run only in a configured multi-image system. */
int err0 = boot_request_upgrade_multi(0, BOOT_UPGRADE_TEST);
int err1 = 0;
if (err0 == 0) {
    err1 = boot_request_upgrade_multi(1, BOOT_UPGRADE_TEST);
}
if (err0 == 0 && err1 == 0) {
    /* Reboot only according to your platform's coordinated-update protocol. */
} else {
    /* Do not reboot blindly: image0 may already be marked pending. */
    /* Reconcile pending states using the platform's recovery transaction. */
}
```

These two calls are not an atomic transaction. Configure MCUboot image dependencies and platform coordination before attempting this. Confirm each image only after checking cross-component compatibility, using the appropriate owner and image index. An API index is not a CPU identity unless your platform maps it that way. Do not apply this fragment to a single-image board or confuse slot1 with image index 1.

## Troubleshooting and evidence

| Observation | Check |
|---|---|
| Upload times out | Transport/port, concurrent terminal ownership, client settings, server initialization |
| Image rejected | Signing trust root/algorithm, corruption, header, size, dependency, security policy |
| No swap | Pending state, correct secondary placement, boot mode and logs |
| App2 always reverts | Health failure, missing confirmation, confirm error, watchdog before confirmation |
| App2 never reverts | Already confirmed, permanent request, overwrite-only mode, reset never occurs |
| Swap reset loop | Watchdog persistence, bootloader feeding, flash/partition mismatch |
| Configuration vanished | Storage overlaps update slots or provisioning mass erase |

For each experiment record: exact Zephyr/MCUboot revisions; board target; generated partition map; boot mode; both signed image hashes and versions; before/after image list; boot logs; confirmation results; expected versus observed behavior. A successful printed banner is not enough to qualify rollback.
