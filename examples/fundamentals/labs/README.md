# TechDhaba Zephyr RTOS Fundamentals Labs

Presenter: Prashant Soni, Senior Consultant, TechDhaba
Baseline reviewed: 1 November 2026

## Environment

| Component | Baseline |
| --- | --- |
| Zephyr | v4.5.0 source tag |
| Zephyr SDK | 1.0.1 with arm-zephyr-eabi and host tools |
| Host | Ubuntu 24.04 LTS x86-64 |
| Python | 3.12 |
| CMake | 3.28.0 or newer |
| Devicetree compiler | 1.4.6 or newer |
| Emulator target | qemu_cortex_m3 |
| Hardware target | stm32f4_disco/stm32f407xx |

Commands and APIs were reviewed against official Zephyr documentation.
No SDK, cross compiler or connected STM32 board was available in this session.
The applications were not cross-compiled or executed. Expected output is
illustrative. The build and run commands below are the acceptance procedure.
The latest documentation can advance beyond this pinned tag. Use the 4.5.0
documentation selector and the checked-out source when resolving differences.

## Host setup

These commands change the learner's own Ubuntu host. Read them before running.
Run host package installation from any directory:

```sh
sudo apt update
sudo apt install --no-install-recommends git cmake ninja-build gperf \
  ccache dfu-util device-tree-compiler wget python3-dev python3-venv \
  python3-tk xz-utils file make gcc gcc-multilib g++-multilib \
  libsdl2-dev libmagic1
cmake --version
python3 --version
dtc --version
```

On an ARM64 host omit gcc-multilib and g++-multilib and use the SDK for that
host architecture. The examples above and below assume x86-64.

Create a virtual environment and workspace:

```sh
python3.12 -m venv ~/zephyrproject/.venv
source ~/zephyrproject/.venv/bin/activate
python -m pip install --upgrade pip west
west init -m https://github.com/zephyrproject-rtos/zephyr \
  --mr v4.5.0 ~/zephyrproject
cd ~/zephyrproject
west update
west packages pip --install
west zephyr-export
git -C zephyr describe --tags --exact-match
```

Expected evidence: the last command identifies v4.5.0. Re-activate .venv in
each terminal. A workspace is the directory containing .west, zephyr and
modules. Install Python dependencies from that workspace, not another checkout.

## SDK 1.0.1

From the Zephyr checkout, `west sdk list` and `west sdk install --help` show
available SDKs and the options accepted by this pinned version. Select 1.0.1
and the ARM toolchain when using the interactive installer. A manual, explicit
version path is also available:

```sh
cd ~
SDK_VER=1.0.1
SDK_ARCHIVE="zephyr-sdk-${SDK_VER}_linux-x86_64_gnu.tar.xz"
SDK_RELEASE="https://github.com/zephyrproject-rtos/sdk-ng/releases/download/v${SDK_VER}"
wget "$SDK_RELEASE/$SDK_ARCHIVE"
wget -O sdk-sha256.sum "$SDK_RELEASE/sha256.sum"
sha256sum --check --ignore-missing sdk-sha256.sum
tar xf "$SDK_ARCHIVE"
cd zephyr-sdk-1.0.1
./setup.sh
```

Continue only after the selected archive's checksum passes. The GNU bundle
can be large. Select/register the ARM toolchain and host tools during setup.
If automatic discovery fails, point `ZEPHYR_SDK_INSTALL_DIR` at this SDK.

Linux probe permissions and serial access:

```sh
RULES=$(find ~/zephyr-sdk-1.0.1 -name 60-openocd.rules -print -quit)
test -n "$RULES" && sudo cp "$RULES" /etc/udev/rules.d/
sudo udevadm control --reload-rules
sudo udevadm trigger
sudo usermod -aG dialout "$USER"
```

Reconnect the probe. Log out and back in for group membership changes.
If no rules file is found, obtain the runner's rules from its official package.
Do not make device nodes globally writable or run the entire build as root.

## QEMU acceptance check

```sh
source ~/zephyrproject/.venv/bin/activate
cd ~/zephyrproject/zephyr
west build -p always -d build/qemu-hello -b qemu_cortex_m3 samples/hello_world
west build -d build/qemu-hello -t run
```

Expect the official sample's Hello World line. Exit QEMU with Ctrl-a, then x.
QEMU checks software behavior, not STM32 pin routing or physical bus timing.

## Hardware and console

Connect the board's ST-LINK USB connector and use the on-board SWD connection.
Inspect the board revision and jumpers. Select a supported runner explicitly:

```sh
cd ~/zephyrproject/zephyr
west boards | grep stm32f4_disco
west build -p always -d build/stm32-blinky \
  -b stm32f4_disco/stm32f407xx samples/basic/blinky
west flash -d build/stm32-blinky -r openocd
```

The board's default flash runner may be STM32CubeProgrammer. This course
explicitly chooses OpenOCD. Inspect `west flash -d build/stm32-blinky --context`
for runners and configured tools. OpenOCD can come from the SDK host tools.

USART2 console is PA2 TX and PA3 RX at 115200 baud, 8 data bits, no parity,
one stop bit. Use a 3.3 V USB-to-UART adapter with board TX to adapter RX,
board RX to adapter TX, and common ground. The stock ST-LINK UART connection
is not wired through automatically. Avoid connecting a second supply when
the board is already powered. Do not use RS-232 voltage levels.

```sh
python -m serial.tools.list_ports
python -m serial.tools.miniterm /dev/ttyUSB0 115200
```

Replace the port with the detected adapter. Exit miniterm with Ctrl-].

## Lab order

1. lab01_hello: QEMU console and basic application structure.
2. lab02_blinky: board GPIO, aliases and checked return values.
3. lab03_threads: two priorities and blocking.
4. lab04_button: GPIO callback, atomic count and semaphore notification.
5. lab05_msgq: copied messages, bounded queue and overload.
6. lab06_i2c: external TMP117 register read and failures.
7. lab07_race: deterministic read/reset bug and atomic fix.
8. mini_project: periodic simulated acquisition, queue and heartbeat.

Each folder includes CMakeLists.txt, prj.conf, src/main.c and instructions.
Extract the bundle beneath ~/zephyrproject so West can discover the workspace.
For an application outside the workspace, export ZEPHYR_BASE in each terminal:

```sh
source ~/zephyrproject/.venv/bin/activate
export ZEPHYR_BASE="$HOME/zephyrproject/zephyr"
```

The I2C lab also includes its board overlay. GPIO labs require the STM32
target. Most other labs run on QEMU. The mini-project chooses the LED only
when its Devicetree alias exists, so its default simulation also works without
a board LED. See mini_project/I2C_ADAPTATION.md for physical acquisition.

## Unit tests

From this bundle's root after environment activation:

```sh
python ~/zephyrproject/zephyr/scripts/twister \
  -T tests/temp_math -p qemu_cortex_m3 --inline-logs
```

These test signed temperature conversion. They do not test wiring or the
I2C controller. A local Twister run is required to establish pass/fail.

## Debugging

Build an app with debug-friendly configuration, then from its folder:

```sh
west build -p always -d build/debug -b stm32f4_disco/stm32f407xx . -- \
  -DCONFIG_DEBUG_OPTIMIZATIONS=y
west debug -d build/debug -r openocd
```

Useful GDB commands: `break main`, `continue`, `next`, `step`, `bt`,
`info registers`, `print variable`, and `x/8wx address`.
Keep the exact matching zephyr.elf. Debugging and logging change timing.

## Reproducibility and evidence

In the workspace, archive `west manifest --freeze`, `python -m pip freeze`,
tool versions, .config, zephyr.dts, source commit, build command, build log,
the ELF and observed serial output. A fresh build folder removes stale
configuration but does not lock tool versions by itself.

## Ubuntu 22.04, WSL2 and macOS

Ubuntu 22.04's default Python/CMake may be older than this baseline. Use an
Ubuntu 24.04 environment or install supported newer tools deliberately.
Check versions before workspace setup. Do not silently reuse an older SDK.
WSL2 requires making the USB probe visible to Linux, commonly with usbipd-win.
Native Windows runners are an alternative. macOS learners should select the
supported host architecture and SDK archive and use the official macOS guide.
Current documentation does not support Intel x86-64 macOS for this baseline.

## Official references

https://docs.zephyrproject.org/4.5.0/
https://docs.zephyrproject.org/latest/releases/index.html
https://docs.zephyrproject.org/latest/develop/getting_started/index.html
https://docs.zephyrproject.org/latest/develop/toolchains/zephyr_sdk.html
https://docs.zephyrproject.org/latest/boards/st/stm32f4_disco/doc/index.html
https://docs.zephyrproject.org/latest/build/dts/howtos.html
https://docs.zephyrproject.org/latest/kernel/services/threads/index.html
https://docs.zephyrproject.org/latest/kernel/services/scheduling/index.html
https://docs.zephyrproject.org/latest/kernel/services/other/atomic.html
https://docs.zephyrproject.org/latest/develop/twister/index.html
https://www.st.com/resource/en/user_manual/um1472-stm32f4-discovery-stmicroelectronics.pdf
https://www.ti.com/lit/ds/symlink/tmp117.pdf
