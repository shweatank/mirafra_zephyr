# Zephyr RTOS Day 7 — Firmware Security, Updates & Capstone Deployment

Prashant Soni · TechDhaba · Zephyr v4.2.0 API baseline

Editable deck: [PowerPoint](../../presentations/day-07/TechDhaba_Zephyr_Day7.pptx)

Full text and speaker notes extracted from the saved 86-slide PowerPoint. Code excerpts are expanded in [the example pack](../../examples/day-07/README.md).


## Slide 1


TECHDHABA


Zephyr RTOS
Day 7


Firmware security, updates
and capstone deployment


Prashant Soni


2 December 2026


### Speaker notes


Notes
Open with a failed-update story: an installed device must recover without a technician attaching a debugger. Today participants connect boot trust, update state and application health.
Use Zephyr v4.2.0 as the API baseline. Board-specific boot protection and power behavior depend on the installed BSP. Keep the capstone on the familiar FRDM-RW612 where the hardware is available.


Sources
Training scope: Zephyr Training TOC_17_11_26.docx, Day 7 and Capstone Project
https://docs.mcuboot.com/design.html




## Slide 2


START HERE


What you will be able to do


Build on the threads, connectivity, storage and tests from Days 1–6


Explain how a bootloader decides whether firmware may run.


Build a signed application and inspect its update metadata.


Demonstrate a test update, confirmation and recovery.


Integrate a sensor, NVS and wireless telemetry in a capstone.


Explain how power management and memory protection fit.


### Speaker notes


Notes
Ask learners which failure they fear most: a corrupted image, a wrong image, a crash after update or a dead battery during download. Return to those cases in the final demo.
These outcomes describe the training objective. Hardware acceptance evidence comes from the lab exercises, rather than from viewing a successful build.


Sources
Training scope: Zephyr Training TOC_17_11_26.docx, Day 7 and Capstone Project




## Slide 3


COURSE MAP


Day 7 learning path


Concepts first, then commands, integration and failure testing


01


Boot trust and image layout


02


Signing, sysbuild and the first deployment


03


Wireless updates, confirmation and recovery


04


Smart IoT Monitoring capstone


05


Power, MPU and driver migration


06


Labs, debugging and acceptance evidence


### Speaker notes


Notes
The main session follows items 01 through 04, then demonstrates power management. Use the MPU and migration exercises as extensions when participants already understand the application.
Suggested delivery: about six guided hours plus breaks. Adapt lab time to flash speed, host tools and board readiness.


Sources
Training scope: Zephyr Training TOC_17_11_26.docx, Day 7 and Capstone Project




## Slide 4


TRAINING SETUP


Choose the right hardware route


Use one API baseline and make board-specific changes explicit


| Route | Purpose | What to verify |

| --- | --- | --- |

| FRDM-RW612 | Primary capstone reference | Flash layout, radio firmware, sensor binding and MCUboot build. |

| nRF52840 DK | Upstream BLE update reference | The v4.2.0 SMP sample lists this target in its test configuration. |

| STM32F407 | Kernel and bus extension | External wireless hardware and a reviewed update layout are needed. |

Code is source-checked training material. Builds and physical-board validation remain lab activities.


### Speaker notes


Notes
FRDM-RW612 has BLE and Wi-Fi hardware, but hardware availability alone does not establish complete support for every sample configuration.
The upstream sample.yaml is build-oriented evidence, not proof that these exact exercises ran on our hardware. Avoid copying Nordic controller-specific tuning into the RW612 port.
Keep all lab changes on development hardware and preserve an initial recovery image.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/sample.yaml
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/frdm_rw612_common.dtsi
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/overlay-bt.conf




## Slide 5


TRAINING SETUP


Reuse what you built in Days 1–6


Day 7 combines existing modules into a recoverable device


Existing building blocks


New integration work


Devicetree and Kconfig describe the build.


Threads, queues and workqueues move work.


Drivers acquire data from hardware.


NVS and logging preserve useful state.


Add signed boot and an update endpoint.


Define when a new release is healthy.


Coordinate flash writes with normal operation.


Capture evidence for recovery and deployment.


### Speaker notes


Notes
Ask learners to identify the owner of each shared resource before adding update code. A flash driver may be thread-safe while two modules still use overlapping partitions.
Revisit the cooperative scheduling lesson: a thread doing long computation without blocking can delay the update worker. Keep the capstone threads preemptible and bounded.


Sources
Training scope: Zephyr Training TOC_17_11_26.docx, Day 7 and Capstone Project
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/README.rst




## Slide 6


01 BOOT TRUST


Use precise security terms


Each mechanism answers a different question


| Mechanism | Question it answers | Typical place |

| --- | --- | --- |

| Hash | Did these bytes change? | Image integrity check. |

| Digital signature | Did a trusted key authorize these bytes? | Bootloader image verification. |

| Encryption | Who can read the contents? | Storage or transport confidentiality. |

| TLS or BLE link security | Who is the peer, and how is traffic protected? | Network or radio connection. |

### Speaker notes


Notes
A hash in an image can detect corruption but an attacker who changes both the bytes and an unprotected hash can produce a consistent pair. A trusted signature establishes authorization through the configured verification key.
A valid image signature does not make every management command safe. The management connection needs its own access policy. Encryption is optional and solves a separate confidentiality problem.


Sources
https://docs.mcuboot.com/design.html
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/share/sysbuild/images/bootloader/Kconfig
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/overlay-bt.conf




## Slide 7


01 BOOT TRUST


Start with a small threat model


Teaching scenario: a remotely installed environmental monitor


What can go wrong


What the design must provide


A download stops halfway through.


An attacker submits modified firmware.


A signed release crashes after boot.


An older vulnerable release gets replayed.


Keep a bootable image during staging.


Check the signature before execution.


Test the release before confirming it.


Define an explicit downgrade policy.


### Speaker notes


Notes
These are proposed design requirements for the capstone. A signature check is only one layer of the solution.
Recovery after a bad new release and security-driven rejection of old releases must work together. The recovery release must remain allowed by the product's policy.


Sources
https://docs.mcuboot.com/design.html
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/share/sysbuild/images/bootloader/Kconfig




## Slide 8


01 BOOT TRUST


Trust comes from a protected first verifier


A conceptual chain for a product that verifies every executable stage


authenticates


verifies


Hardware root
or protected ROM


Protected MCUboot
verification key


Signed application
image


Installing MCUboot does not automatically protect MCUboot from replacement.


### Speaker notes


Notes
The exact first stage differs by chip and provisioning. Some products use ROM-based signature validation. Others rely on protected bootloader flash. The RW612 security flow needs device-specific documentation and provisioning steps.
If an attacker can replace the verifier or its trusted key, application signing alone cannot preserve the chain. Treat debug access, flash protection and key provisioning as separate deployment work.


Sources
https://docs.mcuboot.com/design.html
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/frdm_rw612_common.dtsi




## Slide 9


01 BOOT TRUST


Keep the private signing key off the device


The build system signs. The bootloader verifies


Release signer
Private key


Signed firmware
Public artifact


Device bootloader
Trusted public key


Use a separate lab key. Protect production keys with a controlled signing service or equivalent access controls.


### Speaker notes


Notes
The private key authorizes new firmware. The device normally needs public verification material, not the private release key.
MCUboot source distributions include demonstration keys. Those keys are public and must not become the basis for a production trust decision. Plan key rotation and recovery before deployment.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/share/sysbuild/images/bootloader/Kconfig
https://docs.mcuboot.com/design.html




## Slide 10


01 BOOT TRUST


Separate the bootloader from the updater


Both are necessary for a practical wireless update


MCUboot


Running Zephyr application


Runs during boot.


Reads image metadata and update state.


Verifies and selects an executable image.


Applies the configured recovery strategy.


Receives data through an update transport.


Writes the staged image into flash.


Requests a test boot or permanent update.


Checks health and confirms a good release.


### Speaker notes


Notes
MCUboot is a bootloader. A running application commonly uses MCUmgr to receive an image over BLE, serial or UDP.
A downloader must preserve the active image and respect partition and write-alignment constraints. Use the supported image management path rather than hand-writing arbitrary flash offsets.


Sources
https://docs.mcuboot.com/design.html
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/README.rst
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/dfu/mcuboot.h




## Slide 11


01 BOOT TRUST


Compare boot paths with and without MCUboot


Simplified Cortex-M paths. SoC ROM and secure firmware can add earlier stages


Reset or ROM
handover


Zephyr startup


Application main()


Reset or ROM
handover


MCUboot selects
and validates image


Zephyr startup
then main()


The bootloader hands over to startup code, which prepares Zephyr before main().


### Speaker notes


Notes
The upper row illustrates a direct application boot. The lower row inserts MCUboot before the application's reset entry.
MCUboot does not call application main directly. Startup establishes memory, architecture and kernel state first. Secure-world firmware can add another handover.


Sources
https://docs.mcuboot.com/design.html
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/kernel/init.c




## Slide 12


01 BOOT TRUST


Understand the signed image structure


Image metadata tells the verifier what it is checking


Header
Version, sizes
and flags


Firmware payload
Executable bytes
and initial data


TLV records
Hash, signature
and other metadata


A slot also reserves trailer space for update state. Reserve this space when checking capacity.


### Speaker notes


Notes
TLV means type, length, value. Protected TLVs participate in authenticated material as defined by the image format.
The complete slot is larger than the maximum usable image. Headers, signature records, trailer state and algorithm-specific reservations consume space.


Sources
https://docs.mcuboot.com/design.html
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/dfu/mcuboot.h




## Slide 13


01 BOOT TRUST


Keep update slots separate from application data


Every flash owner needs a defined region and erase policy


Firmware regions


Persistent application regions


Bootloader region contains the verifier.


Primary slot contains the active image.


Secondary slot stages the candidate.


Some modes need a scratch region.


NVS stores settings and selected state.


BLE bonds need settings storage.


A filesystem needs its own region.


Erase boundaries must respect every owner.


### Speaker notes


Notes
A partition defines ownership. It does not automatically enforce access control against code with flash access.
Do not mount independent NVS and LittleFS instances on the same bytes. The upstream Bluetooth overlay enables filesystem features. Remove them or allocate dedicated partitions when porting the capstone.


Sources
https://docs.mcuboot.com/design.html
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/frdm_rw612_common.dtsi
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/overlay-bt.conf
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/nvs/nvs.rst




## Slide 14


01 BOOT TRUST


Inspect the FRDM-RW612 reference flash map


Zephyr v4.2.0 board definitions use external flash offsets


| Region | Offset | Size | Next boundary |

| --- | --- | --- | --- |

| MCUboot | 0x00000000 | 128 KiB | 0x00020000 |

| Primary slot | 0x00020000 | 3 MiB | 0x00320000 |

| Secondary slot | 0x00320000 | 3 MiB | 0x00620000 |

| Storage | 0x00620000 | 58 MiB − 128 KiB | 0x04000000 |

Offsets are relative to the flash device. Inspect the generated zephyr.dts before using an address.


### Speaker notes


Notes
These values come from frdm_rw612_common.dtsi at v4.2.0. One MiB is 1,048,576 bytes. 128 KiB is 0x20000 bytes.
Primary ends at 0x320000. Secondary ends at 0x620000. Storage ends at 64 MiB. A local overlay or BSP revision can change the map.
The layout alone does not prove the MCUboot binary fits or a selected swap mode works on the board.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/frdm_rw612_common.dtsi




## Slide 15


01 BOOT TRUST


Select the update mode deliberately


The recovery lab assumes a mode that retains an earlier image


| Mode | Main behavior | Recovery implication |

| --- | --- | --- |

| Swap using move / offset | Moves image data between slots. | Test and revert support. Check sector reservations. |

| Swap using scratch | Uses a separate scratch region. | Test and revert support. Needs scratch geometry. |

| Overwrite only | Replaces the primary image. | Previous image is not retained for revert. |

| Direct XIP / RAM load | Executes from a slot or loads to RAM. | Linking and revert support depend on mode. |

### Speaker notes


Notes
The v4.2.0 sysbuild default is swap using move. Offset mode is experimental in that version. A smaller binary is not sufficient reason to switch recovery models.
Direct XIP with revert is separate from Direct XIP without revert. RAM load requires a compatible memory layout. Verify the generated configuration used by the lab.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/share/sysbuild/images/bootloader/Kconfig
https://docs.mcuboot.com/design.html




## Slide 16


01 BOOT TRUST


Follow test, confirmation and recovery


After MCUboot starts v2 in test mode, the application decides whether to confirm


passes


fails or times out


Test image v2
Run health checks


Health passes
Confirm v2


No confirmation
Reset and revert


Revert happens on a later boot. A hang needs a watchdog or another reset mechanism.


### Speaker notes


Notes
The update has already uploaded and MCUboot has started a test candidate. This diagram isolates the application's health decision.
A passed health gate calls the confirmation API and checks its return code. The next reset should retain v2. A failed or missing gate leaves the image unconfirmed, and a reset permits the bootloader to revert in the selected mode.
A watchdog or another reset source is required to recover from a hang after bootloader handover.


Sources
https://docs.mcuboot.com/design.html
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/dfu/mcuboot.h




## Slide 17


01 BOOT TRUST


Separate recovery from downgrade prevention


A valid older signature alone does not make a release acceptable


Recovery after a failed test boot


Prevention of vulnerable downgrades


Keep a known good fallback image.


Require confirmation after health checks.


Reset an unresponsive candidate.


Keep the fallback allowed by policy.


Define accepted versions or security counters.


Protect policy state against rollback.


Check the configured boot mechanism.


Test rejection of a valid older image.


### Speaker notes


Notes
Version comparison, security counters and hardware rollback protection have different assumptions. Image signing alone does not imply all of them.
An irreversible security-counter change can disallow an earlier release. Plan recovery and counter advancement together.


Sources
https://docs.mcuboot.com/design.html
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/share/sysbuild/images/bootloader/Kconfig




## Slide 18


02 BUILD AND SIGN


Sysbuild coordinates separate build domains


Bootloader and application settings belong to different scopes


Sysbuild
SB_CONFIG_*


MCUboot domain
Algorithm and verification key


Application domain
MCUmgr, sensors and storage


Flash both domains for the initial installation. Later updates normally replace only the application.


### Speaker notes


Notes
Sysbuild manages separate child builds. SB_CONFIG settings belong to sysbuild. Each domain has its own generated .config and artifacts.
The two arrows indicate child builds. Use domains.yaml to resolve actual directories. The app name influences its output path.


Sources
https://docs.zephyrproject.org/4.2.0/build/sysbuild/index.html
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/share/sysbuild/images/bootloader/Kconfig
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/README.rst




## Slide 19


02 BUILD AND SIGN


Keep the lab application in its own folder


Run shell commands from the west workspace root


mkdir -p apps keys
cp -R zephyr/samples/subsys/mgmt/mcumgr/smp_svr \
  apps/day7_smp

# Put these assignments in apps/day7_smp/VERSION:
VERSION_MAJOR = 1
VERSION_MINOR = 0
PATCHLEVEL = 0
VERSION_TWEAK = 0
EXTRAVERSION =


Read the example


Copy the sample to keep edits local.


The folder name identifies the app domain.


VERSION provides release identity.


Keep the signing key out of source control.


### Speaker notes


Notes
The VERSION assignments are file contents, not shell commands. Make a separate VERSION file before building.
Keep the copied sample's configuration files and source together. A production release records its manifest, toolchain and signing identity in addition to the version.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/README.rst
https://docs.zephyrproject.org/4.2.0/build/version/index.html




## Slide 20


02 BUILD AND SIGN


Separate sysbuild and application settings


Check both scopes when changing signing or image management


# apps/day7_smp/sysbuild.conf
SB_CONFIG_BOOTLOADER_MCUBOOT=y
SB_CONFIG_BOOT_SIGNATURE_TYPE_ECDSA_P256=y

# apps/day7_smp/prj.conf includes:
CONFIG_BOOTLOADER_MCUBOOT=y
CONFIG_IMG_MANAGER=y
CONFIG_MCUMGR=y
CONFIG_MCUMGR_GRP_IMG=y
CONFIG_FLASH=y
CONFIG_FLASH_MAP=y


Read the example


SB_CONFIG_* configures the system build.


CONFIG_* configures the application.


The sample supplies other dependencies.


Keep its complete prj.conf.


### Speaker notes


Notes
This slide is a teaching excerpt, not a replacement configuration file. The copied sample includes additional stack and networking dependencies.
The build command supplies an absolute key path. Verify the MCUboot .config contains the selected signature algorithm and key configuration.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/share/sysbuild/images/bootloader/Kconfig
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/prj.conf




## Slide 21


02 BUILD AND SIGN


Generate a disposable ECDSA lab key


Use the MCUboot imgtool from this west workspace


# Run at the west workspace root.
mkdir -p keys
LAB_KEY="$PWD/keys/day7-ec256.pem"

python3 bootloader/mcuboot/scripts/imgtool.py \
  keygen -k "$LAB_KEY" -t ecdsa-p256

# The next build uses the same LAB_KEY variable.
# Never commit this private key to the repository.


Read the example


Install workspace Python requirements first.


Use a new key only for this training.


Keep the same key for v1 and v2.


A different key requires a deliberate trust change.


### Speaker notes


Notes
imgtool belongs to the MCUboot checkout selected by west. Run its help from the workspace if the command is missing.
Rebuilding a verifier with a different public key and then flashing only an application signed by that key will fail. The bootloader's trusted key and release signer must agree.
Do not present this local unencrypted PEM workflow as a production signing service. It is a lab setup.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/share/sysbuild/images/bootloader/Kconfig
https://docs.mcuboot.com/imgtool.html




## Slide 22


02 BUILD AND SIGN


Build and install the first signed image


Reference target: nrf52840dk/nrf52840 with the upstream BLE sample


west build --sysbuild -p always \
  -d build/day7-v1 -b nrf52840dk/nrf52840 \
  apps/day7_smp -- \
  -DEXTRA_CONF_FILE=overlay-bt.conf \
  -DSB_CONFIG_BOOT_SIGNATURE_TYPE_ECDSA_P256=y \
  -DSB_CONFIG_BOOT_SIGNATURE_KEY_FILE="$LAB_KEY"

west flash -d build/day7-v1


Read the example


The first flash installs both domains.


Keep the same west manifest for all versions.


Select the probe if several are attached.


Confirm v1 through the image manager.


### Speaker notes


Notes
These commands assume a working Zephyr v4.2.0 workspace, an installed compatible SDK, the copied sample and an existing LAB_KEY variable.
Build evidence in upstream sample.yaml establishes the reference target. It is not physical execution evidence for our generated deck.
After initial installation, confirm v1 if needed and read back image state before using it as the recovery baseline. Use the manager's image list and confirm actions.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/README.rst
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/sample.yaml
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/share/sysbuild/images/bootloader/Kconfig




## Slide 23


02 BUILD AND SIGN


Inspect artifacts before flashing again


Resolve actual domain names through build/day7-v1/domains.yaml


| Artifact | What to inspect |

| --- | --- |

| mcuboot/zephyr/.config | Signature type, key configuration and selected mode. |

| day7_smp/zephyr/.config | Image support, transport and application features. |

| day7_smp/zephyr/zephyr.dts | Flash regions and chosen code partition. |

| day7_smp/zephyr/zephyr.signed.bin | Signed application image for upload. |

| domains.yaml and runners.yaml | Domain directories, runners and flashing order. |

### Speaker notes


Notes
The table paths are relative to build/day7-v1 and use the copied folder's expected domain name. If domains.yaml reports another name, use the reported path.
Never upload an ELF or an unsigned binary just because it is the newest file. Select the image type expected by the update tool.
Record an artifact digest and release identity. Do not confuse an external file digest with MCUboot's image hash used by a client for selecting an image.


Sources
https://docs.zephyrproject.org/4.2.0/build/sysbuild/index.html
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/README.rst




## Slide 24


02 BUILD AND SIGN


Build v2 without replacing the fallback


Change the copied application's VERSION file before building


# apps/day7_smp/VERSION now describes v2:
VERSION_MAJOR = 2
VERSION_MINOR = 0
PATCHLEVEL = 0
VERSION_TWEAK = 0
EXTRAVERSION =

west build --sysbuild -p always \
  -d build/day7-v2 -b nrf52840dk/nrf52840 \
  apps/day7_smp -- \
  -DEXTRA_CONF_FILE=overlay-bt.conf \
  -DSB_CONFIG_BOOT_SIGNATURE_TYPE_ECDSA_P256=y \
  -DSB_CONFIG_BOOT_SIGNATURE_KEY_FILE="$LAB_KEY"


Read the example


Keep the v1 build directory intact.


Give v2 an observable behavior change.


Upload the signed v2 application later.


Do not run west flash for the OTA exercise.


### Speaker notes


Notes
The VERSION block belongs in a file, separately from the shell command. Add a new startup log or an application behavior change so the class can distinguish v2 from v1.
A second complete flash would bypass the transport exercise and might erase or replace the very state used to demonstrate recovery.
The update tool expects a new image hash. Re-uploading an identical image does not demonstrate a genuine upgrade.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/README.rst
https://docs.zephyrproject.org/4.2.0/build/sysbuild/index.html




## Slide 25


02 BUILD AND SIGN


Inspect and verify the signed candidate


Host verification catches packaging and key mistakes before an upload


IMAGE=build/day7-v2/day7_smp/zephyr/zephyr.signed.bin

python3 bootloader/mcuboot/scripts/imgtool.py \
  dumpinfo "$IMAGE"

python3 bootloader/mcuboot/scripts/imgtool.py \
  verify -k "$LAB_KEY" "$IMAGE"

# Check version, image size, hash and signature records.


Read the example


Use the path reported by the build.


Check that the image version changed.


Verify with the intended key.


The device remains the final boot authority.


### Speaker notes


Notes
Some imgtool versions support a public verification key as the input to verify. In this lab the same local key file is available. Consult the bundled help for the installed revision.
Host verification does not establish that partition sizes, security counters or flash contents are correct on the target. Bootloader logs and image state are still required.
The v2 application payload must fit the configured mode's usable capacity, including its metadata and reserved trailer requirements.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/README.rst
https://docs.mcuboot.com/imgtool.html




## Slide 26


03 WIRELESS UPDATES


MCUmgr moves the image to the device


SMP is the management protocol. MCUboot makes the next boot decision


BLE / serial / UDP


write


Host or phone
MCUmgr client


Running application
SMP image manager


Secondary flash slot
Signed candidate


After upload, request a test boot and reset. MCUboot then evaluates the staged candidate.


### Speaker notes


Notes
SMP stands for Simple Management Protocol. The term SMP here does not refer to symmetric multiprocessing.
The management server runs inside a Zephyr application. Authentication, authorization and bounded resource use belong to the transport and command policy.
Image management can stage the data while the active firmware continues running, subject to the flash controller's execution and timing constraints.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/README.rst
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/prj.conf




## Slide 27


03 WIRELESS UPDATES


Use a BLE management service


A BLE connection and the correct GATT service are both required


Device side


Client side


Enable Bluetooth peripheral support.


Start the SMP service and advertising.


Accept image-management requests.


Report progress, errors and image state.


Scan for the correct device.


Connect and discover the SMP service.


Read existing image state.


Upload the signed candidate in chunks.


### Speaker notes


Notes
The upstream Bluetooth sample advertises the SMP service UUID and device name, then restarts advertising as connections become available.
A device name is a convenience label, not an authenticated identity. Bind the management policy to a trusted peer or suitable commissioning process.
The capstone telemetry service and management service can share a BLE connection but still need distinct data models and permissions.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/overlay-bt.conf
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/src/bluetooth.c




## Slide 28


03 WIRELESS UPDATES


Protect access to update commands


The upstream sample overlay explicitly enables an unauthenticated transport


What image signing provides


What the product must add


Rejects unauthorized executable bytes.


Detects corruption during boot verification.


Supports a release authorization policy.


Leaves the management endpoint's policy separate.


Require authenticated update access.


Protect sensitive management commands.


Limit access to reset, shell and erase features.


Preserve a controlled recovery path.


### Speaker notes


Notes
The exact upstream overlay calls its Bluetooth transport unauthenticated. Its shell, filesystem and storage-erase features are useful for training but require a deliberate product policy.
A signed maliciously repeated request can still waste bandwidth or storage endurance if any nearby peer can invoke update commands. Authorization and rate limits solve a different problem from signature verification.
Use Zephyr's version-specific transport security options and application authorization hooks. This deck does not claim that adding one Kconfig symbol completes a secure product.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/overlay-bt.conf
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/prj.conf
https://docs.mcuboot.com/design.html




## Slide 29


03 WIRELESS UPDATES


Run the complete update sequence


Use a swap mode with test and revert support for this lab


1


Read and save v1 image state


2


Upload the signed v2 application


3


List images and select the v2 hash


4


Mark v2 for a test boot, then reset


5


Observe v2 and run its health checks


6


Confirm v2, then reset once more


### Speaker notes


Notes
During the final reset, verify that v2 stays active after confirmation. This distinguishes a permanent accepted update from a single temporary boot.
For the recovery branch, repeat with a deliberately unconfirmed candidate, reset and verify fallback. Do not confirm that candidate from either the client or application.
Image hashes identify the image state in management tools. Use the hash returned by the device rather than inventing one from an unrelated file checksum.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/README.rst
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/dfu/mcuboot.h




## Slide 30


03 WIRELESS UPDATES


Perform the BLE update from a client


Example client: Nordic nRF Connect Device Manager


Before the upload


During and after the upload


Install a compatible MCUmgr client.


Connect to the development board.


Read image versions and confirmation flags.


Select zephyr.signed.bin from the v2 build.


Wait for upload and erase operations.


Choose test mode for the candidate.


Reset and reconnect to the device.


Confirm only after the selected health gate.


### Speaker notes


Notes
The official Zephyr device-management documentation lists the Nordic Device Manager applications and libraries as clients for BLE. They are not restricted to Nordic firmware when the peer implements the compatible protocol.
Client labels differ by version. Follow the application's image upload, test, reset and confirm operations. Avoid an upload option that automatically confirms when demonstrating rollback.
Keep the phone near the board and record both client status and the serial console. A client success indication alone does not prove the new firmware passed health checks.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/device_mgmt/mcumgr.rst
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/README.rst




## Slide 31


03 WIRELESS UPDATES


Confirm only after a deliberate health check


Application excerpt using Zephyr's MCUboot image-control API


#include <errno.h>
#include <zephyr/dfu/mcuboot.h>

static int confirm_after_health(bool healthy)
{
    if (!healthy) {
        return -EAGAIN; /* Remain unconfirmed. */
    }
    if (boot_is_img_confirmed()) {
        return 0;
    }
    return boot_write_img_confirmed();
}


Read the example


Pass the supervisor's real health result.


Check and log the return value.


A failed check leaves a test image temporary.


A later reset enables the revert decision.


### Speaker notes


Notes
This helper has one purpose: demonstrate the confirmation decision. The application must establish health through real checks and define a bounded observation period.
Do not call confirmation unconditionally at the first line of main. Conversely, do not make a device with valid offline behavior depend on an unreachable public cloud to stay installed.
The client may also issue confirm. During the lab choose one authority so a client action does not hide a failed application health gate.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/dfu/mcuboot.h
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/README.rst




## Slide 32


03 WIRELESS UPDATES


Define a bounded application health gate


Proposed capstone policy. Tune it to the product's required offline behavior


| Check | Pass evidence | Failure response |

| --- | --- | --- |

| Hardware startup | Required devices report ready. | Log fault and withhold confirmation. |

| Persistent settings | Schema and value ranges are valid. | Use a compatible default or fail safely. |

| Task progress | Critical workers update heartbeats. | Reset a stalled test image. |

| Connectivity | Required local stack initializes. | Use the documented offline policy. |

| Observation window | No critical fault during the window. | Confirm once and record the result. |

### Speaker notes


Notes
The window and heartbeat deadlines are design parameters, not benchmark measurements. Use a test specification to choose values.
A missing network can be normal. A corrupted NVS schema may be recoverable through default values. Define what is essential before treating every error as a reason to revert.
The supervisor needs an independent way to notice failure. A heartbeat counter written from a healthy worker is more useful than the supervisor feeding a watchdog on behalf of every worker.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/dfu/mcuboot.h
Training scope: Zephyr Training TOC_17_11_26.docx, Day 7 and Capstone Project




## Slide 33


03 WIRELESS UPDATES


Exercise update failure paths


Use a development board and a documented recovery baseline


| Injected condition | What to observe | Acceptance condition |

| --- | --- | --- |

| Incomplete upload | Client error and existing slot state. | The active release still boots. |

| Wrong signing key | Verification failure at update or boot. | The candidate never executes. |

| Valid but unhealthy v2 | Missing confirmation and reset. | The device returns to the allowed fallback. |

| Loss of power during swap | Resume or recovery behavior. | Boot state remains consistent. |

| Disallowed older release | Policy rejection. | The accepted minimum policy stays intact. |

### Speaker notes


Notes
The exact stage that rejects an image depends on image-manager validation options and boot mode. Accept rejection at either supported point only when the candidate never becomes active.
Power-loss resilience must be demonstrated for the selected flash geometry, update algorithm and storage hardware. Do not extrapolate from a different board.
Use a lab fixture or instructor-controlled reset sequence. Preserve the recovery image and probe access on development devices.


Sources
https://docs.mcuboot.com/design.html
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/README.rst
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/share/sysbuild/images/bootloader/Kconfig




## Slide 34


03 WIRELESS UPDATES


Read an update trace as a state transition


Illustrative log sequence, not captured hardware output


[app] version=1.0.0 confirmed=1
[smp] upload started for candidate
[smp] upload complete
[host] image test requested
[host] reset requested
[boot] candidate accepted for test
[app] version=2.0.0 confirmed=0
[health] required checks passed
[app] confirmation rc=0
[host] reset requested
[app] version=2.0.0 confirmed=1


Read the example


Identify who produced each message.


Upload complete is only a transfer result.


The first v2 boot remains temporary.


A second boot checks persistence of acceptance.


### Speaker notes


Notes
Real module names, text and timing depend on configuration. This teaching log explains the evidence to look for rather than prescribing exact messages.
For the failure branch, replace the passing health message with a critical fault and omit confirmation. Then reset and inspect the fallback version and image state.
Retain the client transcript, bootloader log and application health log together for the report.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/README.rst
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/dfu/mcuboot.h




## Slide 35


03 WIRELESS UPDATES


Debug the bootloader and application separately


Load symbols from the domain you are investigating


# Start a debug session for the bootloader domain.
west debug -d build/day7-v1 --domain mcuboot

# Useful GDB breakpoints when symbols are present:
break main
break boot_go
continue

# In an application-domain debug session:
break z_arm_reset
break z_prep_c
break main


Read the example


MCUboot main and application main differ.


Check the ELF loaded by the debugger.


Reset and halt early for startup inspection.


Optimization can remove or inline symbols.


### Speaker notes


Notes
The runner and board probe determine available reset-and-halt controls. Inspect west debug --help and the selected runner's capabilities.
For the application domain, use its name from domains.yaml. A breakpoint named main will bind to the ELF currently loaded, so always inspect symbols and current PC.
On RW612, use the board's configured LinkServer or J-Link runner and verify how the debugger handles XIP flash and boot configuration.


Sources
https://docs.zephyrproject.org/4.2.0/build/sysbuild/index.html
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/README.rst
https://docs.zephyrproject.org/4.2.0/boards/nxp/frdm_rw612/doc/index.html




## Slide 36


03 WIRELESS UPDATES


Check your understanding of firmware updates


Discuss the decision before reading the explanation


Questions


Answers


Does upload success prove the new image ran?


What causes a test image to remain installed?


Will an unconfirmed image recover from a hang by itself?


Does a signed image make an open update endpoint safe?


No. Boot and health evidence come later.


Successful confirmation makes acceptance persistent.


A reset source is needed before MCUboot can revert.


No. Access to management commands needs its own policy.


### Speaker notes


Notes
Ask the class to answer each question using the update trace rather than repeating a definition.
For the last answer, distinguish authorization of firmware bytes from authorization of a peer issuing reset or erase commands.
For the hang example, ask which watchdog behavior provides the next boot and what must happen if the fallback also fails.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/README.rst
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/dfu/mcuboot.h
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/overlay-bt.conf




## Slide 37


04 SMART IOT CAPSTONE


Define the monitoring-system requirements


Proposed training system using the FRDM-RW612 platform


Acquire temperature at a configurable interval.


Store the alarm threshold and interval in NVS.


Publish readings through a protected wireless link.


Accept a signed firmware update and verify recovery.


Reduce idle activity while preserving required wakeups.


### Speaker notes


Notes
This is a teaching specification. It assumes a supported temperature sensor and a BSP with the required driver and power features.
The RW612 reference board definition contains a temperature sensor node, but the class must verify the generated device instance and selected driver. A sensor emulator can support the logic exercise before physical integration.
Secure telemetry requires a configured BLE security policy or a properly provisioned TLS connection. The word protected does not imply the sample overlay already provides it.


Sources
Training scope: Zephyr Training TOC_17_11_26.docx, Day 7 and Capstone Project
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/frdm_rw612_common.dtsi




## Slide 38


04 SMART IOT CAPSTONE


Give each data path an explicit owner


Queue messages contain values. Workers own their hardware operations


Sensor thread
Acquire readings


Dispatcher
Fan out copies


Telemetry worker
Send or retry


Storage worker
Write NVS settings


An update worker separately owns image staging and coordinates its flash activity with the rest of the system.


### Speaker notes


Notes
The dispatcher has one input queue and distinct output queues. Two consumers reading the same queue would divide messages, which does not broadcast the same reading to both.
Persist configuration and selected events instead of writing every raw sample to NVS. A dedicated time-series logger would need its own retention design.
Bound each queue and define what happens on overflow. Copying a small value structure gives simpler ownership than passing stack-buffer pointers.


Sources
Training scope: Zephyr Training TOC_17_11_26.docx, Day 7 and Capstone Project
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/nvs/nvs.rst
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/kernel.h




## Slide 39


04 SMART IOT CAPSTONE


Plan worker responsibilities and priorities


Example priorities are design choices for preemptible application threads


| Worker | Priority | Responsibility |

| --- | --- | --- |

| Supervisor | 4 | Checks progress and decides update confirmation. |

| Acquisition | 6 | Samples hardware, validates and queues readings. |

| Dispatcher | 7 | Copies readings into distinct consumer queues. |

| Telemetry | 8 | Handles connection state and bounded retries. |

| NVS storage | 9 | Serializes persistent-setting changes. |

### Speaker notes


Notes
Lower nonnegative values have higher preemptible priority. These example values require suitable CONFIG_NUM_PREEMPT_PRIORITIES and are not measured performance results.
MCUmgr also has transport or system workers. Inspect their actual stack size and priority rather than assuming they run at an application priority from this table.
Every worker should block when idle. A high-priority loop that continuously polls can starve lower-priority storage or telemetry.


Sources
Training scope: Zephyr Training TOC_17_11_26.docx, Day 7 and Capstone Project
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/prj.conf
https://docs.zephyrproject.org/4.2.0/kernel/services/scheduling/index.html




## Slide 40


04 SMART IOT CAPSTONE


Make application states visible


One supervisor owns the state transition policy


| State | Entry condition | Allowed work |

| --- | --- | --- |

| SELF_TEST | A newly booted release starts. | Validate devices, storage and task progress. |

| RUNNING | Required checks pass. | Acquire data and publish telemetry. |

| UPDATING | An authorized update starts. | Stage the image and coordinate flash access. |

| DEGRADED | A recoverable fault occurs. | Use defaults, retry or report a local alarm. |

| RECOVERY | A critical test-image fault persists. | Withhold confirmation and request a controlled reset. |

### Speaker notes


Notes
Keep the state machine separate from individual driver return codes. Several transient sensor errors may justify degraded operation, whereas an invalid boot partition is a different class of problem.
A power manager and updater must observe the same system state. Otherwise one module can suspend a resource while another is using it.
Record transitions with reason codes. This makes the integrated system easier to debug than a collection of unrelated logs.


Sources
Training scope: Zephyr Training TOC_17_11_26.docx, Day 7 and Capstone Project
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/dfu/mcuboot.h
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/pm/device_runtime.h




## Slide 41


04 SMART IOT CAPSTONE


Define small messages with clear units


Shared application declarations. Queue depth is a design choice


struct reading {
    uint32_t seq;
    int32_t temp_mC; /* milli-degrees Celsius */
};

K_MSGQ_DEFINE(sensor_q, sizeof(struct reading), 8, 4);
K_MSGQ_DEFINE(telemetry_q, sizeof(struct reading), 8, 4);
K_MSGQ_DEFINE(event_q, sizeof(struct reading), 4, 4);

/* The queue copies each structure by value. */
/* event_q carries selected alarm transitions only. */


Read the example


A fixed-size value has simple ownership.


Units travel with the field name.


Separate queues serve separate consumers.


Measure backlog before choosing final depths.


### Speaker notes


Notes
Include zephyr/kernel.h and stdint.h in the shared header. K_MSGQ_DEFINE allocates queue storage statically.
A pointer inside a copied structure still refers to its original storage. This example avoids pointer payloads, so a producer can reuse its local reading after k_msgq_put returns.
Queue depths 8, 8 and 4 are proposed lab values. They must fit the expected production and service rates. Selected events prevent routine samples from becoming constant flash writes.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/kernel.h
Training scope: Zephyr Training TOC_17_11_26.docx, Day 7 and Capstone Project




## Slide 42


04 SMART IOT CAPSTONE


Block between sensor acquisitions


Thread-body excerpt. period_ms is a validated atomic setting


struct reading r = {0};
for (;;) {
    int rc = read_temp_mC(&r.temp_mC);
    if (rc == 0) {
        r.seq++;
        if (k_msgq_put(&sensor_q, &r, K_NO_WAIT)) {
            atomic_inc(&lost_samples);
        }
    }
    k_msleep((int32_t)atomic_get(&period_ms));
}


Read the example


Publish only a valid reading.


Count queue overflow explicitly.


Keep period_ms positive and bounded.


Sleeping lets other ready workers execute.


### Speaker notes


Notes
read_temp_mC is the helper shown on the sensor API slide. Initialize the sensor device before releasing this worker.
Declare period_ms and lost_samples as atomic_t and include zephyr/sys/atomic.h. Validate changes before updating the sampling period.
For phase-accurate periodic acquisition, use a timer or an absolute-time scheduling design. This simple loop's period includes acquisition time plus the requested sleep.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/kernel.h
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/sensor.h
https://docs.zephyrproject.org/4.2.0/kernel/services/scheduling/index.html




## Slide 43


04 SMART IOT CAPSTONE


Fan out readings through the dispatcher


Thread-body excerpt. alarm_transition() detects a change in alarm state


struct reading r;
for (;;) {
    k_msgq_get(&sensor_q, &r, K_FOREVER);
    if (k_msgq_put(&telemetry_q, &r, K_NO_WAIT)) {
        atomic_inc(&lost_telemetry);
    }
    if (alarm_transition(r.temp_mC)) {
        if (k_msgq_put(&event_q, &r, K_NO_WAIT)) {
            atomic_inc(&lost_events);
        }
    }
}


Read the example


Each output receives its own copy.


One shared queue would divide the work.


Persist selected changes rather than every sample.


Use a different overflow policy for critical events.


### Speaker notes


Notes
The alarm helper owns hysteresis and previous state. Define both entry and exit behavior to avoid repeated writes near a threshold.
Dropping an old telemetry reading can be acceptable for a live display. Dropping a critical alarm transition might require a sticky alarm flag or another protected mechanism. The counters make loss visible but do not by themselves make the policy safe.
Never use K_FOREVER on both output queues without analyzing whether a slow consumer could block the entire data path.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/kernel.h
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/nvs/nvs.rst




## Slide 44


04 SMART IOT CAPSTONE


Read temperature through the sensor API


temp is a ready device selected from the Devicetree alias


int read_temp_mC(int32_t *out)
{
    struct sensor_value value;
    int rc = sensor_sample_fetch(temp);
    if (rc == 0) {
        rc = sensor_channel_get(temp,
            SENSOR_CHAN_AMBIENT_TEMP, &value);
    }
    if (rc == 0) {
        *out = (int32_t)sensor_value_to_milli(&value);
    }
    return rc;
}


Read the example


Include the sensor API header.


Verify temp is ready at startup.


Fetch refreshes the cached sample.


Read the channel and check errors.


### Speaker notes


Notes
Declare temp as DEVICE_DT_GET(DT_ALIAS(temp_sensor)) after adding the alias shown next. The caller supplies a valid output pointer.
sensor_value_to_milli returns a wider integer type. Temperature values within the selected sensor's valid range fit the int32_t milli-degree field. Validate the driver-reported range and do not cast arbitrary unbounded data.
Keep one acquisition owner when a driver caches samples shared across channels or consumers.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/sensor.h
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/frdm_rw612_common.dtsi




## Slide 45


04 SMART IOT CAPSTONE


Connect the RW612 temperature-sensor node


The v4.2.0 board defines p3t1755 on its Arduino I2C controller


/* Application overlay: add a convenient alias. */
/ {
    aliases {
        temp-sensor = &p3t1755;
    };
};

/* C uses the normalized alias name: */
const struct device *temp =
    DEVICE_DT_GET(DT_ALIAS(temp_sensor));

/* prj.conf: CONFIG_SENSOR=y and CONFIG_P3T1755=y */


Read the example


The board node uses address 0x48.


A Devicetree alias is a build-time reference.


The driver depends on the enabled compatible.


Inspect the generated DTS and .config.


### Speaker notes


Notes
The board file places p3t1755@48 under arduino_i2c, an alias of flexcomm2 configured as nxp,lpc-i2c.
The driver Kconfig name is P3T1755 and it depends on DT_HAS_NXP_P3T1755_ENABLED. Merely adding an alias does not create a missing hardware device.
This slide mixes labeled overlay and C excerpts for explanation. Put them in their respective files rather than pasting the whole slide into one source file.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/frdm_rw612_common.dtsi
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/drivers/sensor/nxp/p3t1755/Kconfig




## Slide 46


04 BUS INTEGRATION


Use an I2C Devicetree specification


Raw-transfer teaching excerpt. Use the sensor driver for normal acquisition


static const struct i2c_dt_spec temp_bus =
    I2C_DT_SPEC_GET(DT_NODELABEL(p3t1755));

uint8_t reg = 0x00;
uint8_t raw[2];

if (!i2c_is_ready_dt(&temp_bus)) {
    return -ENODEV;
}
int rc = i2c_write_read_dt(&temp_bus,
    &reg, sizeof(reg), raw, sizeof(raw));
/* Decode only when rc == 0, using the datasheet. */


Read the example


Include <zephyr/drivers/i2c.h>.


The spec supplies controller and target address.


The helper combines register write and read.


An ACK failure is an error, not a temperature.


### Speaker notes


Notes
This is an excerpt inside a function returning an error code. Add errno.h for ENODEV. The static specification can live at file scope.
The target must support the selected register transaction. Temperature encoding, byte order and resolution come from the sensor datasheet or existing driver implementation.
Avoid running a raw bus experiment concurrently with the production acquisition path. Driver serialization of a transaction does not make a multi-transaction protocol sequence atomic.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/i2c.h
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/frdm_rw612_common.dtsi




## Slide 47


04 BUS INTEGRATION


Specify the SPI transaction contract


SPI peripheral extension for the capstone


| Property | What the application must know |

| --- | --- |

| Controller and CS | Choose the actual controller and chip-select wiring. |

| Clock and mode | Match maximum frequency, polarity and phase. |

| Word format | Match word length and byte order. |

| Transfer boundaries | Keep CS behavior consistent with the device protocol. |

| Buffer lifetime | Keep transfer descriptors and buffers valid until completion. |

### Speaker notes


Notes
Unlike I2C's address, SPI selection commonly depends on chip select. The Devicetree specification also includes operation and delay parameters.
The current board flash uses a specific FlexSPI driver and partition map. Do not repurpose the firmware flash peripheral as an arbitrary external SPI sensor.
Use a separate wired peripheral for this extension and a real binding or supported device node. The next slide assumes a reviewed spi_demo node already exists.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/spi.h
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/frdm_rw612_common.dtsi




## Slide 48


04 BUS INTEGRATION


Perform a synchronous SPI transfer


Excerpt assumes a wired peripheral and an enabled spi_demo node


static const struct spi_dt_spec spi = SPI_DT_SPEC_GET(
    DT_NODELABEL(spi_demo),
    SPI_OP_MODE_MASTER | SPI_WORD_SET(8), 0);

uint8_t tx[2] = {0x80, 0x00};
uint8_t rx[2] = {0};
struct spi_buf tb = {.buf = tx, .len = sizeof(tx)};
struct spi_buf rb = {.buf = rx, .len = sizeof(rx)};
struct spi_buf_set ts = {.buffers = &tb, .count = 1};
struct spi_buf_set rs = {.buffers = &rb, .count = 1};
int rc = spi_is_ready_dt(&spi) ?
    spi_transceive_dt(&spi, &ts, &rs) : -ENODEV;


Read the example


Include <zephyr/drivers/spi.h>.


The example command bytes are illustrative.


Synchronous return marks transfer completion.


Handle errors before reading received bytes.


### Speaker notes


Notes
The selected SPI device's datasheet determines command bits and required dummy clocks. 0x80 is an illustrative command, not a universal sensor register read.
The code is a function-body excerpt with a file-scope static specification. Supply a valid peripheral node, CS configuration and pinctrl in the board overlay.
Synchronous completion lets local stack buffers remain valid for the duration of the call. Asynchronous calls require a longer-lived ownership model.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/spi.h




## Slide 49


04 BUS INTEGRATION


Keep async buffers alive until completion


An accepted request and a completed transfer are different events


Before submission


After submission


Allocate persistent buffers and descriptors.


Record which request owns them.


Check callback support in the driver.


Handle immediate submission failure.


Wait for completion or track pending state.


Treat timeout as a still-pending request.


Reuse buffers only after completion or valid cancellation.


Send longer processing to a worker.


### Speaker notes


Notes
CONFIG_I2C_CALLBACK or CONFIG_SPI_ASYNC exposes an API only when the relevant driver supports it. Check the returned error and supported driver operations.
A timeout in the waiting thread does not automatically cancel hardware DMA or an asynchronous bus transaction. Reusing that memory can corrupt data or memory.
Callback context depends on the driver. Keep callbacks short and use ISR-safe synchronization when required.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/i2c.h
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/spi.h




## Slide 50


04 BUS INTEGRATION


Notify a worker when async I2C completes


Excerpt uses persistent msgs, buffers and a single in-flight request


K_SEM_DEFINE(done, 0, 1);
static atomic_t transfer_rc;
static void completed(const struct device *dev,
                      int rc, void *user)
{
    atomic_set(&transfer_rc, rc);
    k_sem_give(&done);
}

int rc = i2c_transfer_cb_dt(&temp_bus, msgs,
    ARRAY_SIZE(msgs), completed, NULL);
/* Check rc before waiting. msgs must remain valid. */


Read the example


Submission rc reports acceptance or failure.


The callback stores the final transfer result.


The worker waits on done and reads that result.


Serialize requests that share this completion state.


### Speaker notes


Notes
This example assumes the I2C callback API and sys/atomic.h are available. The earlier temp_bus specification supplies controller and address.
The message descriptors and data buffers must remain alive. A successful submit does not permit the caller to return from a function with stack-local transfer storage.
Clear or consume the completion state before submitting another request. If a wait times out, keep ownership pending until the driver completes or a documented cancellation mechanism ends the request.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/i2c.h
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/kernel.h




## Slide 51


04 STORAGE INTEGRATION


Give persistent data a schema and one owner


Firmware updates can change code while old data remains in flash


Storage rules


Version compatibility


Allocate a dedicated NVS region.


Use at least two erase-aligned sectors.


Route writes through one storage worker.


Persist settings and selected events.


Store a schema version with settings.


Validate ranges after every load.


Keep a migration or default policy.


Test older firmware reading retained data.


### Speaker notes


Notes
NVS stores records as identifier/data pairs. It provides storage behavior, but application-level schema compatibility remains your responsibility.
The metadata CRC checks completion of a record. Optional data CRC protects the record contents against corruption. Neither is a cryptographic authenticity mechanism.
A failed test update may revert the executable while preserving settings written by the new version. Data compatibility is part of rollback design.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/nvs/nvs.rst
https://docs.mcuboot.com/design.html




## Slide 52


04 STORAGE INTEGRATION


Mount NVS inside its assigned partition


Excerpt assumes a dedicated app_store_partition with enough space


const struct flash_area *fa;
int rc = flash_area_open(
    FIXED_PARTITION_ID(app_store_partition), &fa);
if (rc < 0) {
    return rc;
}
fs.flash_device = fa->fa_dev;
fs.offset = fa->fa_off;
fs.sector_size = 4096; /* Verify erase geometry. */
fs.sector_count = 3;   /* Verify partition capacity. */
rc = nvs_mount(&fs);
flash_area_close(fa);
return rc;


Read the example


fs is a persistent struct nvs_fs.


Check flash readiness and page geometry first.


The example needs at least 12 KiB.


Keep this region outside firmware slots.


### Speaker notes


Notes
Include zephyr/fs/nvs.h, zephyr/storage/flash_map.h and the flash driver API. This function-body excerpt assumes fs has static lifetime.
4096 bytes and three sectors are proposed lab settings. Before mounting, use flash_get_page_info_by_offs, verify erase alignment and ensure the dedicated partition contains all three sectors. NVS sector size must be a power of two and a multiple of erase-page size.
app_store_partition is an application overlay label, not a label already guaranteed by the RW612 board. Subdivide available storage deliberately and keep filesystem or Bluetooth settings owners separate.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/nvs/nvs.rst
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/storage/flash_map.h
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/frdm_rw612_common.dtsi




## Slide 53


04 STORAGE INTEGRATION


Persist validated settings from the worker


Excerpt assumes cfg passed validation and fs mounted successfully


struct app_cfg {
    uint32_t schema;
    int32_t threshold_mC;
    uint32_t period_ms;
};

ssize_t n = nvs_write(&fs, CFG_ID, &cfg, sizeof(cfg));
if (n < 0) {
    LOG_ERR("settings write failed: %d", (int)n);
} else if (n == 0) {
    LOG_DBG("settings unchanged");
}


Read the example


Choose a stable record identifier CFG_ID.


NVS may return zero when data is unchanged.


A negative result is an error.


Apply a deliberate flash-wear policy.


### Speaker notes


Notes
The struct and function-body fragment belong in their respective declarations and storage-worker code. CFG_ID is an application-selected 16-bit identifier. cfg is an instance of app_cfg.
For a durable protocol across compiler or architecture changes, serialize explicit field sizes and byte order rather than treating arbitrary C padding as a long-term format.
Write a validated setting change, not every repeated telemetry sample. Flash endurance and erase latency must be considered using the selected flash device's specification.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/nvs/nvs.rst




## Slide 54


04 STORAGE INTEGRATION


Validate persistent settings after reboot


Excerpt assumes defaults and config_valid() are defined by the application


ssize_t n = nvs_read(&fs, CFG_ID, &cfg, sizeof(cfg));
if (n == -ENOENT) {
    cfg = defaults; /* First boot. */
} else if (n != (ssize_t)sizeof(cfg)) {
    LOG_ERR("settings read failed or wrong size");
    cfg = defaults;
}
if (!config_valid(&cfg)) {
    LOG_WRN("settings schema or range rejected");
    cfg = defaults;
}
/* Publish an atomic setting or a locked snapshot. */


Read the example


Missing data and read errors differ.


Check exact length before using the record.


Validate schema, units and ranges.


Do not expose partially updated settings.


### Speaker notes


Notes
Include errno.h for ENOENT. A schema mismatch may require a migration rather than immediate defaults, depending on the product's policy.
A defaulting policy should record an event so a field problem remains visible. Repeated flash read failures should not silently look like a normal first boot.
The live sampling interval uses an atomic value in the earlier example. More complex configurations need a mutex or immutable snapshot to keep fields consistent.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/nvs/nvs.rst
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/kernel.h




## Slide 55


04 WIRELESS TELEMETRY


Keep telemetry separate from management


Both may share BLE, but each service has its own contract


Telemetry service


Management service


Carries sequence and temperature values.


Defines units and byte order.


Uses notifications only after subscription.


Requires the intended link-security level.


Carries SMP image-management requests.


Has separate authorization and access rules.


Limits upload buffers and concurrent requests.


Coordinates reset and image confirmation.


### Speaker notes


Notes
The telemetry service can be a custom GATT service. MCUmgr has its own service and packet format. Do not reinterpret a telemetry characteristic as an image upload channel without implementing a supported protocol.
BLE pairing capabilities determine whether the link can provide authenticated protection against an active attacker. Just Works encryption has different guarantees from an authenticated pairing method.
Use an explicit commissioning and key-storage policy before claiming secure wireless telemetry.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/overlay-bt.conf
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/bluetooth/gatt.h




## Slide 56


04 WIRELESS TELEMETRY


Encode a compact notification payload


Function-body excerpt after a secure connection and CCC subscription


uint8_t payload[8];
sys_put_le32(r.seq, &payload[0]);
sys_put_le32((uint32_t)r.temp_mC, &payload[4]);

if (!bt_gatt_is_subscribed(conn, value_attr,
                          BT_GATT_CCC_NOTIFY)) {
    return -EAGAIN;
}
int rc = bt_gatt_notify(conn, value_attr,
                       payload, sizeof(payload));
return rc;


Read the example


Include sys/byteorder.h and bluetooth/gatt.h.


Use an explicit byte order.


The receiver decodes temperature as signed int32.


Check and handle notification submission errors.


### Speaker notes


Notes
r is the current reading. value_attr points to the characteristic's value attribute in a defined GATT service. conn is a valid referenced connection for this operation.
The characteristic permissions, security-changed callback and application policy must establish the required link security before this excerpt runs. A CCC subscription alone is not authentication.
A successful notify return indicates the API accepted the operation, not that a remote application processed it. Add application acknowledgements if delivery proof is required.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/bluetooth/gatt.h
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/sys/byteorder.h




## Slide 57


04 WIRELESS TELEMETRY


Use MQTT over TLS as an alternate path


Optional Wi-Fi extension when credentials and a test broker are available


Connection setup


Application behavior


Provision the Wi-Fi network securely.


Install the required trust anchors.


Verify the server name and certificate.


Choose the client authentication method.


Publish a defined telemetry schema.


Bound reconnect attempts and queued data.


Observe MQTT keepalive requirements.


Distinguish publish acknowledgement from processing.


### Speaker notes


Notes
The RW612 has Wi-Fi hardware, but the working connection also depends on radio firmware, driver support, network configuration and credentials.
Use a controlled test broker and the correct TLS security tags. Do not solve a failed certificate check by disabling peer verification.
MQTT QoS 1 can deliver duplicates. Sequence numbers and consumer-side deduplication matter if a reading drives a consequential action.


Sources
Training scope: Zephyr Training TOC_17_11_26.docx, Day 7 and Capstone Project
https://docs.zephyrproject.org/4.2.0/connectivity/networking/api/mqtt.html
https://docs.zephyrproject.org/4.2.0/connectivity/networking/api/sockets.html




## Slide 58


04 UPDATE INTEGRATION


Coordinate updates with normal operation


The updater and supervisor share an explicit application policy


| Phase | Application policy | Evidence |

| --- | --- | --- |

| Start | Authorize the peer and enter UPDATING. | Record requester and release identity. |

| Stage | Preserve buffers and serialize flash operations. | Track progress and return codes. |

| Before reset | Finish critical writes and stop unsafe activity. | Log state and expected candidate. |

| Test boot | Run the bounded health gate. | Observe worker progress and data validity. |

| Accept or revert | Confirm only on pass, otherwise reset safely. | Read image state after the next boot. |

### Speaker notes


Notes
Flash controller locking does not replace application ownership. If a storage worker and updater operate on one controller, account for erase latency, XIP restrictions and watchdog timing.
Do not block a high-priority ISR while waiting for flash. Management handlers should pass longer application work to a suitable worker.
The product defines what acquisition and telemetry must continue during an update. The capstone documents a chosen policy and tests that policy under load.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/README.rst
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/dfu/mcuboot.h
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/nvs/nvs.rst




## Slide 59


05 POWER MANAGEMENT


Distinguish system and device power management


Blocking a thread creates idle opportunity. Hardware support determines the power state


| Mechanism | What it controls | What to check |

| --- | --- | --- |

| Thread blocking | Whether a thread is runnable. | Replace idle polling with waits or sleep. |

| System PM | CPU and SoC power states. | Wake sources, latency and supported states. |

| Device PM | A device's active or suspended state. | Driver actions and hardware dependencies. |

| Runtime device PM | Usage-based device activity. | Balanced references and driver support. |

### Speaker notes


Notes
A k_msleep call does not guarantee deep sleep. Other runnable work, device constraints, debug settings and the system policy influence the actual state.
On the RW612, consult the version-specific board documentation and SoC PM implementation. Do not reuse numeric power modes from another MCU.
Measure current with appropriate hardware. CPU idle percentage, a successful PM API return or a quiet console is not a power measurement.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/pm/device_runtime.h
https://docs.zephyrproject.org/4.2.0/boards/nxp/frdm_rw612/doc/index.html




## Slide 60


05 POWER MANAGEMENT


Balance runtime PM references in a driver


Custom-driver excerpt. Avoid adding a second owner around a driver that already handles PM


int rc = pm_device_runtime_get(bus_dev);
if (rc < 0) {
    return rc;
}

int io_rc = perform_bus_transaction(bus_dev);
int put_rc = pm_device_runtime_put(bus_dev);

if (io_rc < 0) {
    return io_rc;
}
return put_rc;


Read the example


Enable runtime PM only on supported devices.


Every successful get needs a matching put.


Release the reference on error paths too.


Keep driver dependency ownership clear.


### Speaker notes


Notes
Include zephyr/pm/device_runtime.h. bus_dev belongs to this custom driver's resource model. perform_bus_transaction represents its actual synchronous I/O operation.
When runtime PM is unavailable or disabled, get and put may return success as no-ops. Therefore the example does not prove that power was saved.
Handle dependent devices deliberately. Do not manually force a shared bus into suspend while another owner holds a valid runtime reference.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/pm/device_runtime.h
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/pm/device_runtime.rst




## Slide 61


05 POWER MANAGEMENT


Coordinate low power with the update state


A resource may sleep only when its current owner permits it


While running normally


While an update is active


Block acquisition until the next deadline.


Use bounded telemetry batches.


Release devices after completed I/O.


Keep required wake sources configured.


Keep flash operations powered.


Preserve the required radio connection.


Protect transfer and metadata buffers.


Release constraints on every exit path.


### Speaker notes


Notes
The updater should enter and leave an explicit state, including failure and cancellation paths. A leaked PM reference can keep a device active indefinitely.
System suspend, a flash erase and a watchdog timeout can interact. Review each driver's PM behavior and measure the longest blocking operation.
Keeping a radio active during an update is a policy decision. Record the temporary energy cost, then verify that idle behavior returns after the operation.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/pm/device_runtime.h
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/README.rst
Training scope: Zephyr Training TOC_17_11_26.docx, Day 7 and Capstone Project




## Slide 62


05 MEMORY PROTECTION


Use the MPU to enforce access boundaries


Protection depends on the architecture, configuration and privilege level


What the MPU can control


What the application still needs


Which memory regions a user thread can access.


Read, write and execution permissions.


Protection around supported thread stacks.


Fault reporting when access violates a rule.


Correct object permissions and system calls.


A supported memory-domain layout.


Bounds checks for data within allowed regions.


A fault-handling policy for the device.


### Speaker notes


Notes
An MPU enforces a configured set of memory regions. It does not provide the same address-space virtualization model as a full MMU.
Supervisor threads normally retain broad access. A memory domain becomes an enforced user-mode boundary only within the supported userspace and hardware configuration.
An overflow that stays inside an allowed region may still corrupt another object. Memory protection supplements correct code and validation.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/usermode/memory_domain.rst
Training scope: Zephyr Training TOC_17_11_26.docx, Day 7 and Capstone Project




## Slide 63


05 MEMORY PROTECTION


Enable userspace with its prerequisites


Validate architecture support before adding isolation to the capstone


| Item | Purpose | Integration check |

| --- | --- | --- |

| CONFIG_USERSPACE | Enable user-mode threads and system calls. | Confirm board and architecture support. |

| K_USER | Create a thread that runs unprivileged. | Assign domain and permissions before start. |

| Memory domain | Define permitted user-memory partitions. | Check MPU alignment and region capacity. |

| Kernel object permissions | Control access to objects such as queues. | Grant only the required objects. |

| Hardware stack protection | Guard supported stack boundaries. | Check the architecture's available mechanism. |

### Speaker notes


Notes
A memory domain and kernel-object permissions solve related but separate access checks. Granting a queue object does not automatically grant arbitrary application memory.
CONFIG_HW_STACK_PROTECTION depends on target support. Software stack sentinels and canaries have different behavior and detection timing.
Add userspace after the baseline monitor works. Turning it on can expose unsupported driver calls and missing syscall definitions.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/usermode/memory_domain.rst
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/kernel.h




## Slide 64


05 MEMORY PROTECTION


Assign shared memory to a user domain


Excerpt assumes a stopped user thread and valid target alignment


static uint8_t shared[64] __aligned(64);
K_MEM_PARTITION_DEFINE(shared_part, shared,
    sizeof(shared), K_MEM_PARTITION_P_RW_U_RW);
static struct k_mem_domain user_domain;
struct k_mem_partition *parts[] = {&shared_part};

int rc = k_mem_domain_init(&user_domain,
                          ARRAY_SIZE(parts), parts);
if (rc == 0) {
    k_mem_domain_add_thread(&user_domain, user_tid);
}
/* Grant required kernel objects before thread start. */


Read the example


Include <zephyr/kernel.h>.


The partition supplies access attributes.


A thread belongs to one memory domain.


Alignment and region limits remain target-specific.


### Speaker notes


Notes
Create user_tid as a stopped K_USER thread, configure the memory domain and grant required object permissions, then start the thread. This avoids a race where the user thread runs before its access policy exists.
The 64-byte buffer and alignment are illustrative values that suit some Arm MPU constraints. Check the selected architecture and effective MPU configuration before using them.
A production design usually limits shared buffers to one defined data contract. Writable shared memory permits races unless the application also provides synchronization.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/usermode/memory_domain.rst




## Slide 65


05 DRIVER MIGRATION


Map Linux driver concepts to Zephyr


Preserve the hardware protocol while adapting the software interface


| Linux concept | Zephyr direction | What changes |

| --- | --- | --- |

| module_init() | Device init or SYS_INIT(). | Initialization is linked into the firmware. |

| cdev and file_operations | A typed device API or standard driver API. | A /dev file interface is not implied. |

| read() / write() | Sensor, bus or application-specific calls. | Use a documented synchronous or async contract. |

| struct mutex | struct k_mutex. | Review context and blocking rules. |

| request_irq() | Static or supported dynamic IRQ setup. | Use the target's Zephyr interrupt API. |

### Speaker notes


Notes
IRQ_CONNECT is static interrupt configuration. irq_connect_dynamic is the dynamic API where architecture and Kconfig support it. The original TOC's wording should not be copied literally if it reverses that distinction.
A userspace-capable custom API requires proper Zephyr syscall declarations and validation. A function pointer in a struct alone does not create a security boundary.
Translate the state machine and register operations deliberately. Linux allocation, deferred-work and teardown assumptions may not fit an always-linked MCU firmware image.


Sources
Training scope: Zephyr Training TOC_17_11_26.docx, Day 7 and Capstone Project
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/device.h
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/irq.h




## Slide 66


05 DRIVER MIGRATION


Register a device instance at build time


Driver excerpt assumes a real binding, node, data, config and typed API


static int td_init(const struct device *dev)
{
    const struct td_cfg *cfg = dev->config;
    return device_is_ready(cfg->bus) ? 0 : -ENODEV;
}

DEVICE_DT_DEFINE(DT_NODELABEL(td_monitor),
    td_init, NULL, &td_data, &td_cfg,
    POST_KERNEL, 90, &td_api);

/* Choose init order after the required bus driver. */


Read the example


config describes fixed instance settings.


data holds mutable instance state.


api defines the driver's callable operations.


Init failure must remain visible to callers.


### Speaker notes


Notes
The code illustrates registration, not a complete driver. Define td_cfg, td_data, td_api and a valid td_monitor Devicetree node using a real YAML binding.
Priority 90 is a proposed example. It must follow required dependencies in the same or earlier initialization level. Check the actual bus driver's ordering.
Applications retrieve the device and use device_is_ready before invoking the supported public API. A userspace-capable API needs syscall validation in addition to registration.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/device.h
https://docs.zephyrproject.org/4.2.0/kernel/drivers/index.html




## Slide 67


05 INTEGRATION DEBUGGING


Diagnose a device that is not ready


Follow configuration, instance creation and initialization in order


| Observation | Likely area | Next check |

| --- | --- | --- |

| Node is absent | Devicetree selection. | Inspect generated zephyr.dts and overlays. |

| Driver code is absent | Kconfig or build inclusion. | Inspect .config and CMake sources. |

| Device symbol is missing | Instance generation. | Check compatible, status and driver macros. |

| Init returns an error | Bus or hardware dependency. | Read logs, pinctrl, clocks and init order. |

| Device ready, I/O fails | Protocol or electrical behavior. | Check address, CS, signal levels and timing. |

### Speaker notes


Notes
device_is_ready reports successful device initialization, not that every future operation will succeed.
Keep compilation and runtime diagnosis separate. An undefined device dependency symbol usually needs a build or instance-generation investigation before inspecting physical signals.
Use a logic analyzer only after verifying the application targets the intended controller and pins. A correct register transaction on the wrong pins is still a configuration error.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/device.h
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/i2c.h
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/spi.h




## Slide 68


05 CAPSTONE BUILD


Group application configuration by feature


Keep the initial build small. Add extensions after each subsystem works


| Feature | Typical application settings | What must exist |

| --- | --- | --- |

| Sensor | CONFIG_SENSOR, CONFIG_P3T1755 | Enabled device and bus. |

| Storage | CONFIG_FLASH, CONFIG_NVS, CONFIG_FLASH_MAP | Dedicated aligned region. |

| Telemetry | CONFIG_BT, CONFIG_BT_PERIPHERAL, CONFIG_BT_SMP | Service, permissions and peer policy. |

| Updates | CONFIG_MCUMGR, CONFIG_IMG_MANAGER | Transport and MCUboot layout. |

| Diagnostics / PM | CONFIG_LOG and supported PM options | Known stack sizes and wake behavior. |

### Speaker notes


Notes
The table names feature settings, not a complete guaranteed prj.conf. The actual dependency graph and generated .config determine what becomes enabled.
Persistent BLE bonds commonly need settings support. Give their storage a separate owner or use a consistent shared settings backend rather than overlapping NVS instances.
The sysbuild settings that select MCUboot and signing remain separate. Userspace is an optional extension after the basic application passes its integration tests.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/prj.conf
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/overlay-bt.conf
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/pm/device_runtime.h
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/drivers/sensor/nxp/p3t1755/Kconfig




## Slide 69


05 CAPSTONE BUILD


Build the RW612 capstone after port checks


Command template assumes apps/day7_capstone and its reviewed overlays exist


west boards | rg frdm_rw612

west build --sysbuild -p always \
  -d build/day7-rw612 -b frdm_rw612/rw612 \
  apps/day7_capstone -- \
  -DSB_CONFIG_BOOT_SIGNATURE_KEY_FILE="$LAB_KEY"

# Inspect both domain configs and generated DTS first.
# Then use the probe configured for this board:
west flash -d build/day7-rw612 --runner linkserver


Read the example


Reuse the reviewed signing settings.


Adapt radio and storage configuration.


Verify MCUboot size and image reservations.


The board port is a lab task, not a tested claim.


### Speaker notes


Notes
This command template is not a bundled capstone source project. The presentation supplies architecture and API excerpts for participants to integrate into apps/day7_capstone.
The application needs sysbuild.conf and a selected signature type consistent with the ECDSA lab key. Resolve the module radio firmware and board runner as required by the selected BSP.
Check that the LinkServer runner is installed and supported. Use J-Link instead if that is the probe and runner configured for the lab. Preserve original boot configuration and recovery access.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/frdm_rw612_common.dtsi
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/share/sysbuild/images/bootloader/Kconfig
https://docs.zephyrproject.org/4.2.0/build/sysbuild/index.html
https://docs.zephyrproject.org/4.2.0/boards/nxp/frdm_rw612/doc/index.html




## Slide 70


06 VALIDATION AND LABS


Test the complete system at several levels


Match each question to the least expensive useful test


| Level | Example test | Evidence |

| --- | --- | --- |

| Unit | Threshold, hysteresis and schema validation. | Automated assertions. |

| Subsystem | Queue overflow and storage return handling. | Fault-injection logs. |

| Board integration | Sensor, radio, flash and PM behavior. | Physical-board observations. |

| Update recovery | Bad signature and unconfirmed candidate. | Image state across resets. |

| Deployment | Reproduce release from pinned inputs. | Manifest, digest and test report. |

### Speaker notes


Notes
A native_sim unit test cannot prove RW612 flash power-loss resilience or a radio driver's power consumption. Keep each result tied to what actually ran.
Favor tests that exercise behavior and failure handling. Avoid assertions that merely restate a constant from the implementation.
A production acceptance report records board revision, software manifest, probe and power setup, test cases and observed outcomes.


Sources
Training scope: Zephyr Training TOC_17_11_26.docx, Day 7 and Capstone Project
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/sample.yaml
https://docs.mcuboot.com/design.html




## Slide 71


06 VALIDATION AND LABS


Test alarm boundaries with Ztest


Example contract: enter at 80 °C, clear at or below 75 °C


#include <zephyr/ztest.h>
/* alarm_next() is the application function under test. */
ZTEST(alarm, test_hysteresis_boundaries)
{
    zassert_false(alarm_next(false, 79999));
    zassert_true(alarm_next(false, 80000));
    zassert_true(alarm_next(true, 75001));
    zassert_false(alarm_next(true, 75000));
}
ZTEST_SUITE(alarm, NULL, NULL, NULL, NULL, NULL);


Read the example


Use milli-degrees consistently.


Test both entry and exit boundaries.


Keep alarm logic independent of hardware.


Link the actual application implementation.


### Speaker notes


Notes
Declare alarm_next(bool active, int32_t temp_mC) in the application header included by the test. The proposed contract keeps an active alarm above 75,000 mC and enters an inactive alarm at 80,000 mC.
The four assertions check behavior at distinct boundaries. They are more valuable than checking a copied implementation constant.
Use CONFIG_ZTEST=y and a standard Zephyr test CMakeLists.txt that links this file and the application logic. These examples have not been compiled as part of this presentation.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/ztest.rst
Training scope: Zephyr Training TOC_17_11_26.docx, Day 7 and Capstone Project




## Slide 72


06 VALIDATION AND LABS


Run host logic tests through Twister


Run native_sim on a supported Linux host or Linux VM


# tests/day7_alarm/testcase.yaml
tests:
  day7.alarm:
    platform_allow: native_sim
    tags: [day7, unit]

# Shell, from the west workspace root:
python3 zephyr/scripts/twister \
  -T tests/day7_alarm -p native_sim --inline-logs

# Inspect reports in twister-out after execution.


Read the example


Provide CMakeLists.txt, prj.conf and src/.


Set CONFIG_ZTEST=y in the test app.


Install the native target's host dependencies.


A build-only result does not prove execution.


### Speaker notes


Notes
Save testcase.yaml with tests: at the root, then the scenario and its settings at the shown indentation. The example application also needs standard Zephyr CMakeLists.txt, CONFIG_ZTEST=y and linked application logic.
If the default native_sim target needs a 32-bit host C library, install the required dependencies or consistently select a supported 64-bit native target in both metadata and command.
Inspect failures, skips and not-run instances as separate results. Native logic tests do not validate MCU flash, radio security or measured power.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/twister.rst
Training scope: Zephyr Training TOC_17_11_26.docx, Day 7 and Capstone Project




## Slide 73


06 GUIDED LAB 1


Lab 1: install a signed boot baseline


Goal: prove that the installed application matches the configured trust key


Steps


What to submit


Copy the sample and create the lab key.


Build the bootloader and application.


Inspect the generated configs and image.


Flash once, then record v1 image state.


Pinned workspace manifest and board target.


Selected algorithm and partition map.


Signed-image version and digest.


Console output and confirmed v1 state.


### Speaker notes


Notes
Suggested class allocation: 40–60 minutes after workspace setup. Time depends on host speed, probe configuration and Python requirements.
Use slides 19–25 as the command reference. Check the actual domain paths before locating the signed binary.
Do not continue to the recovery lab until the baseline version, key identity and confirmation state are recorded. An unknown baseline makes the later result ambiguous.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/README.rst
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/share/sysbuild/images/bootloader/Kconfig
https://docs.zephyrproject.org/4.2.0/build/sysbuild/index.html




## Slide 74


06 GUIDED LAB 2


Lab 2: prove confirmation and revert


Goal: distinguish a good accepted update from a temporary test boot


Successful candidate


Unhealthy candidate


Build and upload a visibly different v2.


Mark it for test and reset.


Pass the health gate, then confirm.


Reset again and verify v2 remains active.


Build a candidate that withholds confirmation.


Upload and request a test boot.


Trigger a controlled reset after failure.


Verify the allowed fallback and saved settings.


### Speaker notes


Notes
Suggested allocation: 45–60 minutes. Use a test-and-revert-capable boot mode. Overwrite-only does not meet this exercise's fallback requirement.
Disable client options that auto-confirm during the unhealthy-candidate test. Inspect the running code for accidental unconditional confirmation too.
Record versions, hashes and flags before and after each reset. Retain any storage-schema changes made by the failed candidate as part of the compatibility analysis.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/README.rst
https://docs.mcuboot.com/design.html
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/dfu/mcuboot.h




## Slide 75


06 GUIDED LAB 3


Lab 3: integrate sensing and persistence


Goal: retain a validated configuration while publishing real readings


Build the data path


Verify behavior


Verify the RW612 sensor device is ready.


Start acquisition and the dispatcher.


Publish a documented BLE payload.


Route setting changes to the NVS worker.


Change the threshold and sampling interval.


Reboot and check restored values.


Disconnect and reconnect the client.


Inspect queue loss and sensor-error counters.


### Speaker notes


Notes
Suggested allocation: 60–90 minutes. Use the sensor API before attempting raw bus extensions.
The capstone should validate values at the command boundary and again when loading persistent data. A live control change must not expose a partially updated configuration.
If hardware is unavailable, exercise the queues and storage abstraction with synthetic readings, clearly labeling those results separately from physical acquisition.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/frdm_rw612_common.dtsi
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/sensor.h
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/nvs/nvs.rst




## Slide 76


06 GUIDED LAB 4


Lab 4: inject faults under load


Goal: show bounded behavior when normal assumptions fail


Inject one fault at a time


Observe the response


Slow the telemetry consumer.


Simulate a sensor read failure.


Reject a settings record with the wrong schema.


Interrupt an update before it completes.


Queues stay bounded and losses are counted.


Invalid values never become valid readings.


Defaults or migration follow the policy.


The active image and recovery path survive.


### Speaker notes


Notes
Suggested allocation: 30–45 minutes. Inject faults through controlled application hooks on development hardware. Do not damage connections or flash state without a recovery plan.
Use one fault at a time before combining them. Multiple simultaneous failures can hide which mechanism actually restored service.
A log message saying an error occurred is not sufficient. Check queue state, image state and observable application behavior.


Sources
Training scope: Zephyr Training TOC_17_11_26.docx, Day 7 and Capstone Project
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/README.rst
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/nvs/nvs.rst




## Slide 77


06 EXTENSION LAB


Lab 5: observe an MPU access violation


Optional extension after the baseline capstone passes its tests


Setup


Experiment


Use a target with working userspace support.


Create a stopped user thread.


Assign its memory domain and object rights.


Start with access to the allowed shared region.


Confirm that the allowed access succeeds.


Attempt access to a deliberately forbidden region.


Capture the fault and relevant registers.


Explain the configured fault-handling policy.


### Speaker notes


Notes
Suggested allocation: 30–45 minutes. Use a controlled demonstration thread and the architecture's supported test mechanism.
A successful first access demonstrates the positive path. The intentional forbidden access must target a region actually excluded by the effective MPU layout, not an arbitrary address guessed from a different build.
The default fatal-error behavior may stop or reset the device. Do not describe this exercise as automatic application isolation and restart unless the design implements and tests that policy.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/usermode/memory_domain.rst
Training scope: Zephyr Training TOC_17_11_26.docx, Day 7 and Capstone Project




## Slide 78


06 ACCEPTANCE


Agree on capstone acceptance evidence


Suggested rubric for the training demo


| Requirement | Demonstration | Pass evidence |

| --- | --- | --- |

| Sensing | Acquire and validate a real or labeled synthetic sample. | Units, sequence and error handling. |

| Persistence | Change settings, reboot and reload. | Valid schema and retained values. |

| Telemetry | Connect securely and subscribe. | Decoded payload and access policy. |

| Updates | Test, confirm and exercise revert. | Image state across resets. |

| Power and faults | Show idle behavior and one injected failure. | Measured or clearly labeled observations. |

### Speaker notes


Notes
Decide what constitutes a pass before the demo. If the class lacks measurement hardware, record power-management state transitions as observations and leave current measurement pending.
Separate compile results, host execution, physical-board execution and unverified tasks in the submission.
The rubric is a training aid. It does not certify a product's security, safety or production readiness.


Sources
Training scope: Zephyr Training TOC_17_11_26.docx, Day 7 and Capstone Project
https://docs.mcuboot.com/design.html
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/pm/device_runtime.h




## Slide 79


06 ACCEPTANCE


Demonstrate the device in a fixed order


A repeatable demonstration makes a failure easier to explain


1


Show board, software version and initial image state


2


Display a reading and its decoded wireless payload


3


Change settings, then reboot and restore them


4


Upload and test the new signed release


5


Confirm a good release and reset again


6


Show one recovery case and the resulting evidence


### Speaker notes


Notes
Keep a saved terminal log and client transcript. State when an output is simulated or illustrative.
Prepare a known-good baseline and recovery procedure before presenting. Explain failures rather than switching silently to another binary.
An instructor can split the final demonstration between groups: one shows the data path, another shows update recovery and a third explains power or MPU behavior.


Sources
Training scope: Zephyr Training TOC_17_11_26.docx, Day 7 and Capstone Project
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/README.rst




## Slide 80


06 TROUBLESHOOTING


Use the symptom to choose the next check


Inspect the earliest failing layer before changing unrelated settings


| Symptom | First checks |

| --- | --- |

| Build reports undefined symbols | Inspect Kconfig dependencies, DTS status and source inclusion. |

| Candidate fails verification | Check key, algorithm, image type and signed metadata. |

| Update boots once, then disappears | Check confirmation policy and test/revert state. |

| BLE connects but upload fails | Check SMP service, access policy, MTU and worker buffers. |

| Device never reaches low power | Check runnable work, PM references and wake constraints. |

### Speaker notes


Notes
Use the error code and the subsystem log to narrow the problem. Avoid changing key files, partition geometry and buffer sizes simultaneously.
For flash failures, verify the partition relative offset, alignment and controller state. A larger timeout does not fix an invalid address.
For BLE issues, separate discovery, link security, service permissions, packet transport and image processing. Each layer can fail independently.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/README.rst
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/overlay-bt.conf
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/share/sysbuild/images/bootloader/Kconfig
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/pm/device_runtime.h
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/device.h




## Slide 81


06 REVIEW


Reason through five integration scenarios


Explain the owner, state transition and evidence in each answer


A signed candidate boots, then the sensor never becomes ready.


Two consumers wait on one queue and each misses readings.


A settings record from v2 remains after firmware reverts to v1.


An async I2C wait times out while DMA still owns the buffer.


The monitor sleeps between samples, yet current stays high.


### Speaker notes


Notes
Ask groups to draw the relevant state transition or resource owner before answering. The next slide provides the expected reasoning.
The scenarios combine earlier days with Day 7. They test whether participants can apply mechanisms to a real failure rather than recite API names.
Accept different valid policies when the group makes its assumptions explicit and supplies evidence that the policy works.


Sources
Training scope: Zephyr Training TOC_17_11_26.docx, Day 7 and Capstone Project
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/i2c.h
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/nvs/nvs.rst
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/pm/device_runtime.h
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/dfu/mcuboot.h




## Slide 82


06 REVIEW


Connect each scenario to the right mechanism


The answer should name the policy and the evidence


| Scenario | Expected reasoning |

| --- | --- |

| Sensor fails after test boot | Withhold confirmation if the sensor is essential. A reset permits revert. |

| One queue, two consumers | A queue distributes messages. Use separate queues or a broadcast design. |

| New settings survive revert | Validate schema compatibility and apply a migration or default policy. |

| Timeout during async I/O | Keep the buffer owned until completion or supported cancellation. |

| Sleep without lower current | Inspect other work, device references and actual supported PM states. |

### Speaker notes


Notes
For the first scenario, distinguish a recoverable missing optional sensor from failure of an essential function. The health gate must reflect the product's requirements.
For the final scenario, insist on a real current measurement for an energy claim. Debug probes, console activity, regulators and external peripherals can dominate the result.
Ask one learner to describe a test that would falsify each proposed explanation.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/dfu/mcuboot.h
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/kernel.h
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/nvs/nvs.rst
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/i2c.h
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/pm/device_runtime.h




## Slide 83


06 DEPLOYMENT


Add the controls required for a real release


The capstone demonstrates mechanisms. Product release requires its own verification


Security and recovery


Operational readiness


Protect the verifier and release keys.


Authorize management access.


Define downgrade and key-rotation policy.


Test recovery on the actual flash hardware.


Reproduce builds from pinned inputs.


Check memory, stacks and worst-case latency.


Record diagnostic and recovery procedures.


Validate data compatibility across releases.


### Speaker notes


Notes
A successful lab does not establish production security, safety certification or reliability. This slide identifies concrete remaining engineering work directly related to the taught mechanisms.
Protecting debug access and bootloader storage requires SoC-specific configuration and manufacturing procedures. Keep a controlled recovery route that matches the threat model.
A release owner must know which checks ran on which board and version. Link the release artifact to that evidence.


Sources
https://docs.mcuboot.com/design.html
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/share/sysbuild/images/bootloader/Kconfig
Training scope: Zephyr Training TOC_17_11_26.docx, Day 7 and Capstone Project




## Slide 84


REFERENCE MATERIAL


Boot and update references


Clickable official references. Source-code links use Zephyr v4.2.0


Sysbuild concepts and domains


Configuration scopes, artifacts and multi-domain builds.


MCUboot design


Image format, update algorithms, test boot and revert.


MCUboot image tool


Key generation, signed metadata and image inspection.


Zephyr SMP server sample


Build, upload, test, reset and confirmation workflow.


Zephyr MCUboot API


Image confirmation and application-controlled update requests.


### Speaker notes


Notes
Keep the MCUboot module revision pinned through west when reproducing the Zephyr v4.2.0 lab. Online MCUboot documentation may also describe newer features.
The sample source and sysbuild Kconfig provide the exact baseline for command and setting names used in this presentation.
Use the clickable labels in the slide or the full URLs in these notes.


Sources
https://docs.zephyrproject.org/4.2.0/build/sysbuild/index.html
https://docs.mcuboot.com/design.html
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/samples/subsys/mgmt/mcumgr/smp_svr/README.rst
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/share/sysbuild/images/bootloader/Kconfig
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/dfu/mcuboot.h




## Slide 85


REFERENCE MATERIAL


Capstone API and hardware references


Use generated board artifacts alongside the source references


FRDM-RW612 board definitions


Flash partitions, selected buses and the P3T1755 node.


I2C and SPI APIs


See also the SPI header linked in these speaker notes.


Non-Volatile Storage


Record behavior, erase geometry and storage wear.


Runtime device PM


Usage references, completion and return-value contracts.


Memory domains


Partitions, user-memory attributes and domain assignment.


### Speaker notes


Notes
For physical wiring and security provisioning, consult the board and SoC documentation in addition to Zephyr sources. This deck does not supply a full device provisioning procedure.
The sensor API and GATT API headers document the exact function contracts used in the teaching excerpts.
The Day 5 reference used for continuity is TechDhaba_Zephyr_Day5_Simple.pdf. The Day 7 scope comes from the user's 7-Day Zephyr RTOS TOC.


Sources
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/nxp/frdm_rw612/frdm_rw612_common.dtsi
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/i2c.h
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/spi.h
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/sensor.h
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/nvs/nvs.rst
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/pm/device_runtime.h
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/usermode/memory_domain.rst
https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/bluetooth/gatt.h




## Slide 86


PARTICIPANT SUBMISSION


Submit a reviewable capstone package


Make it possible for another engineer to reproduce and assess the result


| Deliverable | Required contents |

| --- | --- |

| Architecture note | State machine, worker owners, queues and flash regions. |

| Source and build inputs | Application, overlays, configs, VERSION and pinned manifest. |

| Release artifacts | Signed image, version, digest and signing-key identity. |

| Validation evidence | Host tests, board logs, update states and recovery observations. |

| Known limitations | Unrun tests, board adaptations and remaining production work. |

### Speaker notes


Notes
Private signing material must remain outside the submitted project. Identify the signer using a public-key fingerprint or equivalent release record.
A complete report distinguishes generated example code, compiled code, host-run tests and physical-board evidence. Honest boundaries make the package more useful to the next engineer.
Close by asking each team to explain one recovery decision and one shared-resource decision from its capstone. Those explanations connect the entire seven-day course.


Sources
Training scope: Zephyr Training TOC_17_11_26.docx, Day 7 and Capstone Project
https://docs.mcuboot.com/design.html
https://docs.zephyrproject.org/4.2.0/build/sysbuild/index.html

