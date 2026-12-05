# Setup, wiring and commands

## Board and baseline

Target: **ST STM32F4 Discovery with STM32F407VG**, Zephyr board
`stm32f4_disco`. The driver also permits the F407XE SoC at Kconfig level, but
the supplied overlay/build validation is specifically for this board.

Use **Zephyr v4.2.0** and the modules pinned by its manifest. Its `SDK_VERSION`
file requests Zephyr SDK **0.17.2**. Follow the official setup instructions:
https://docs.zephyrproject.org/4.2.0/develop/getting_started/index.html

An existing Zephyr 4.2 workspace can be reused. On a new Linux workspace, install
the prerequisites listed in that guide, then:

```sh
python3 -m venv .venv
. .venv/bin/activate
pip install west
west init -m https://github.com/zephyrproject-rtos/zephyr --mr v4.2.0 td-zephyr
cd td-zephyr
west update
west zephyr-export
pip install -r zephyr/scripts/requirements.txt
west sdk install
git clone https://github.com/shweatank/mirafra_zephyr.git
export TD_UART="$PWD/mirafra_zephyr/examples/custom-drivers/stm32f407_uart"
```

On an existing workspace, set `TD_UART` to the absolute module path. If you
previously set `ZEPHYR_TOOLCHAIN_VARIANT=host` for native simulator work, unset
that before an Arm SDK build. Do not replace a project's manifest casually.

## Interactive UART wiring

The example uses USART2, alternate function AF7, **115200 8N1**.

| STM32F407 signal | Connect to USB-TTL adapter |
| --- | --- |
| PA2 / USART2_TX | Adapter RX |
| PA3 / USART2_RX | Adapter TX |
| GND | Adapter GND |

Use **3.3 V logic**, not RS-232 voltage levels. Power the Discovery board using
its normal USB supply. Do not connect an adapter power output when the board
already has a supply. Check the board's silkscreen/schematic for the PA2/PA3
header positions; a port name is not a universal header number.

The stock board uses USART2 for its console, and its documented ST-Link VCP is
not internally wired to PA2/PA3. This project disables the standard serial
subsystem/console and gives the custom device sole control of USART2. The
external adapter carries both the demo commands and demo responses.

## Build and flash the interactive example

Run from the west workspace root:

```sh
unset ZEPHYR_TOOLCHAIN_VARIANT
unset CROSS_COMPILE
west build -p always -b stm32f4_disco "$TD_UART/samples/echo" -d build/td-uart
west flash -d build/td-uart
```

The default runner needs the matching host tools and a working ST-Link probe.
Use `west flash -d build/td-uart -H` to inspect supported runner options for the
build. OpenOCD is the stock board's flash/debug route; install it and configure
USB access according to the official board/host guide.

Select the actual adapter port, for example:

```sh
pip install -r "$TD_UART/tools/requirements.txt"
python -m serial.tools.list_ports
python -m serial.tools.miniterm /dev/ttyUSB0 115200 --eol LF
```

macOS commonly uses `/dev/cu.usbserial-...`; Windows uses `COMn`. Turn off
RTS/CTS and XON/XOFF flow control. The code accepts CR, LF or CRLF line endings.

Commands and expected responses (illustrative board output, not a recorded run):

| Send | Expected response |
| --- | --- |
| `HELP` | `HELP PING INFO STATS ECHO <text>` |
| `PING` | `PONG` |
| `ECHO hello` | `ECHO hello` |
| `INFO` | Metadata including PCLK, requested/actual baud, BRR and RX capacity. |
| `STATS` | RX, software drops, hardware errors and TX counters. |

With this board's default 168 MHz system clock and APB1 divider 4, the expected
USART2 clock is 42 MHz, and the calculated BRR is `0x016d`. The driver queries
the clock controller rather than hardcoding 42 MHz.

Optional host-to-board smoke check after flashing:

```sh
python "$TD_UART/tools/serial_smoke.py" --port /dev/ttyUSB0
```

The script checks command responses, oversized-line recovery and a final PING.
It requires a real board and adapter and was not run in the build environment.

## Binary loopback lab

Use the **separate** loopback application. Connect PA2 directly to PA3; remove
the adapter TX connection to PA3 so there is only one transmitter on that net.

```sh
west build -p always -b stm32f4_disco "$TD_UART/samples/loopback" -d build/td-uart-loop
west flash -d build/td-uart-loop
west debug -d build/td-uart-loop
```

The application sends eight 64-byte patterns and compares all received bytes.
It intentionally emits no banner. Inspect these globals in GDB after it runs:

```gdb
print td_loopback_result
print td_loopback_rounds
print td_loopback_index
```

Expected success is result `0` and rounds `8`. These are acceptance criteria,
not a claim of a completed physical loopback test. Error codes and a byte index
remain available if the test fails. Use `continue` if GDB initially stopped at
`main` before checking completion.

## Native register-core tests

On Linux with native build prerequisites, from the west workspace root:

```sh
ZEPHYR_TOOLCHAIN_VARIANT=host west build -p always -b native_sim/native/64 \
  "$TD_UART/tests/core" -d build/td-uart-core
build/td-uart-core/zephyr/zephyr.exe
```

The supplied `testcase.yaml` also supports Twister on a normal host:

```sh
ZEPHYR_TOOLCHAIN_VARIANT=host python zephyr/scripts/twister \
  -T "$TD_UART/tests/core" -p native_sim/native/64 --inline-logs
```

Recorded validation used the direct native Ztest binary, not Twister. The
native core tests model registers; they do not access STM32 hardware.

## Reuse the driver in another application

Before `find_package(Zephyr ...)`, add the module's absolute path to your own
application CMake file:

```cmake
list(APPEND ZEPHYR_EXTRA_MODULES /absolute/path/to/stm32f407_uart)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
```

Enable `CONFIG_TD_UART_STM32F407=y`, disable PM and the existing USART2 console,
and adapt the overlay. The module's `module.yml` registers its binding root,
Kconfig and sources. There is no dependency on a file under the Zephyr source
tree being edited. An application with an existing UART on another peripheral
may retain that standard UART driver if ownership remains distinct.
