# TechDhaba Zephyr RTOS Masterclass

Prashant Soni | Zephyr v4.2.0 | 22 November 2026

Read Topic_Inventory.md first. The topic snippets below are B/D fragments, not 235 standalone applications. Use the related complete project or upstream integration lab for headers, declarations, configuration, wiring and build steps. Configuration/shell/devicetree examples are used where C would misrepresent the topic.

# Module 1: Introduction And Architecture

Architecture separates product policy from the scheduler, hardware drivers and optional services. Start with a small build and add dependencies deliberately.

**Prerequisite:** C fundamentals and earlier modules. **Importance:** Essential

**Execution/ownership:** All main examples use thread context unless a callback is explicitly marked ISR.

**Complete implementation:** projects/01_boot/README.md. See upstream_labs/ for target-specific extensions.

**Reference:** https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/introduction/index.rst

## 01.01 What Zephyr is and where it fits.

**Implementation:** [project 01_boot](projects/01_boot/README.md).

Zephyr combines a small RTOS kernel with device drivers and optional services for resource-constrained products.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
#include <zephyr/kernel.h>
int main(void) { k_sleep(K_MSEC(10)); return 0; }
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 01.02 Bare metal versus RTOS versus embedded Linux.

**Implementation:** [project 01_boot](projects/01_boot/README.md).

Bare metal provides direct control; an RTOS adds scheduling; Linux adds a different process and virtual-memory environment.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
/* RTOS waits without burning the CPU. */
k_sleep(K_MSEC(20));
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 01.03 Zephyr architecture and major subsystems.

**Implementation:** [project 01_boot](projects/01_boot/README.md).

Applications call services and drivers; the scheduler chooses ready threads underneath those calls.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
const struct device *dev = DEVICE_DT_GET(DT_CHOSEN(zephyr_console));
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 01.04 Kernel, drivers, services, middleware, and applications.

**Implementation:** [project 01_boot](projects/01_boot/README.md).

Keep policy in application modules and electrical behavior behind drivers; middleware is optional build content.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
target_sources(app PRIVATE src/main.c src/policy.c)
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 01.05 Upstream Zephyr versus vendor SDK distributions.

**Implementation:** [project 01_boot](projects/01_boot/README.md).

A vendor SDK can pin downstream patches and modules; its version is not interchangeable with upstream Zephyr.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
west list -f '{name}: {revision}'
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 01.06 Release selection, compatibility, and long-term maintenance.

**Implementation:** [project 01_boot](projects/01_boot/README.md).

Pin the release and module revisions; check maintenance policy and security fixes rather than assuming v4.2.0 is an LTS.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
west manifest --freeze > manifest-lock.yml
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## Common mistakes and debugging

All main examples use thread context unless a callback is explicitly marked ISR. Check generated .config, devicetree, driver enablement, supported board capabilities and ownership before changing code. The related README and upstream LAB.md describe concrete failure experiments.

**Interview:** Does returning from main stop Zephyr?

**Answer:** No. Main is a thread; other active threads and interrupts can continue.

# Module 2: Development Environment

An application is built against a workspace containing Zephyr and its pinned modules. Toolchain, host tools and board runners are separate dependencies.

**Prerequisite:** C fundamentals and earlier modules. **Importance:** Essential

**Execution/ownership:** Build tools run on the host; their versions and selected target must be recorded.

**Complete implementation:** projects/01_boot/README.md. See upstream_labs/ for target-specific extensions.

**Reference:** https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/getting_started/index.rst

## 02.01 Host dependencies, Python virtual environments, and Zephyr SDK.

**Implementation:** [project 01_boot](projects/01_boot/README.md).

A virtual environment isolates Python tools; the SDK provides target toolchains and host utilities.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
python3 -m venv .venv
. .venv/bin/activate
python -m pip install west
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 02.02 west workspace, manifests, projects, and modules.

**Implementation:** [project 01_boot](projects/01_boot/README.md).

The west manifest pins repositories; modules contribute drivers, libraries and build integration.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
west topdir
west list
west manifest --freeze
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 02.03 west init, update, list, build, flash, debug, and export.

**Implementation:** [project 01_boot](projects/01_boot/README.md).

Initialize once, update declared repositories, then build and use the board-specific flash/debug runner.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
west init -m https://github.com/zephyrproject-rtos/zephyr --mr v4.2.0 zephyr-workspace
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 02.04 Out-of-tree application structure.

**Implementation:** [project 01_boot](projects/01_boot/README.md).

An out-of-tree application can live beside zephyr without modifying the upstream source tree.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(td_app)
target_sources(app PRIVATE src/main.c)
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 02.05 CMakeLists.txt, prj.conf, app.overlay, and board configuration.

**Implementation:** [project 01_boot](projects/01_boot/README.md).

CMake selects sources, prj.conf selects software, and overlays describe application hardware changes.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
# prj.conf
CONFIG_GPIO=y
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 02.06 Clean builds, build directories, and troubleshooting installation.

**Implementation:** [project 01_boot](projects/01_boot/README.md).

A pristine build discards cached board/configuration choices; use separate directories for different targets.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
west build -p always -b qemu_cortex_m3 projects/01_boot -d build/boot
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 02.07 Understanding generated build artifacts.

**Implementation:** [project 01_boot](projects/01_boot/README.md).

ELF retains symbols; the map explains placement; zephyr.dts and .config show resolved hardware and software.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
ls build/boot/zephyr/zephyr.elf build/boot/zephyr/zephyr.dts
cat build/boot/zephyr/.config
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## Common mistakes and debugging

Build tools run on the host; their versions and selected target must be recorded. Check generated .config, devicetree, driver enablement, supported board capabilities and ownership before changing code. The related README and upstream LAB.md describe concrete failure experiments.

**Interview:** Why can the same source fail after switching a board?

**Answer:** Cached board state, incompatible configuration or different devicetree hardware may be responsible; rebuild pristine and inspect the resolved configuration.

# Module 3: Build System And Configuration

Read the generated hardware and software configuration before changing source. Application Kconfig changes need a Kconfig file; build fragments do not create new symbols.

**Prerequisite:** C fundamentals and earlier modules. **Importance:** Essential

**Execution/ownership:** Configuration is resolved at build time, not by a running application.

**Complete implementation:** projects/01_boot/README.md. See upstream_labs/ for target-specific extensions.

**Reference:** https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/kconfig/index.rst

## 03.01 CMake, Ninja, Kconfig, and devicetree responsibilities.

**Implementation:** [project 01_boot](projects/01_boot/README.md).

CMake generates a build graph; Ninja executes it; Kconfig and devicetree generate different configuration artifacts.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
west build -d build/boot -t menuconfig
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 03.02 Kconfig types, dependencies, defaults, select, and imply.

**Implementation:** [project 01_boot](projects/01_boot/README.md).

Dependencies restrict visibility and valid values; select forces a symbol and can bypass its dependencies, whereas imply is weaker.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
config TD_FEATURE
    bool "Teaching feature"
    depends on GPIO
    default n
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 03.03 menuconfig and generated .config.

**Implementation:** [project 01_boot](projects/01_boot/README.md).

menuconfig explores the resolved configuration; persist intended changes in source configuration, not only generated .config.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
west build -d build/boot -t menuconfig
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 03.04 Application-specific Kconfig options.

**Implementation:** [project 01_boot](projects/01_boot/README.md).

Application Kconfig must source the Zephyr tree and declare application options before they are used.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
mainmenu "TechDhaba"
source "Kconfig.zephyr"
config TD_PERIOD_MS
    int "Period"
    default 250
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 03.05 Configuration fragments and overlays.

**Implementation:** [project 01_boot](projects/01_boot/README.md).

Extra configuration fragments add software choices; devicetree overlays are a separate input.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
west build -b qemu_cortex_m3 projects/01_boot -d build/extra -- -DEXTRA_CONF_FILE=debug.conf
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 03.06 Preprocessing, compilation, linking, and ELF generation.

**Implementation:** [project 01_boot](projects/01_boot/README.md).

Preprocessing expands macros, compilation emits objects and linking resolves symbols and places sections.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
west build -b qemu_cortex_m3 projects/01_boot -d build/boot -- -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 03.07 Generated headers, map files, disassembly, and size analysis.

**Implementation:** [project 01_boot](projects/01_boot/README.md).

Inspect generated symbols and sections using the actual cross-toolchain selected for this build.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
west build -d build/boot -t rom_report
west build -d build/boot -t ram_report
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 03.08 Inspecting preprocessed output using actual build commands.

**Implementation:** [project 01_boot](projects/01_boot/README.md).

Use the exact compiler command from compile_commands.json, replace -c with -E, and remove its object-output/dependency flags.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
python tools/preprocess.py build/boot src/main.c > main.i
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 03.09 Conditional compilation and reproducible configurations.

**Implementation:** [project 01_boot](projects/01_boot/README.md).

Conditional code follows the resolved configuration; keep configuration and the frozen manifest with test evidence.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
if (IS_ENABLED(CONFIG_GPIO)) { /* GPIO-enabled build */ }
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## Common mistakes and debugging

Configuration is resolved at build time, not by a running application. Check generated .config, devicetree, driver enablement, supported board capabilities and ownership before changing code. The related README and upstream LAB.md describe concrete failure experiments.

**Interview:** Why is select dangerous?

**Answer:** It can force a symbol without satisfying that symbol's dependencies. Prefer proper dependencies/defaults unless the selected symbol is designed for this use.

# Module 4: Devicetree

The binding interprets a node; the board defines wiring; the driver produces a software instance. These are related but distinct layers.

**Prerequisite:** C fundamentals and earlier modules. **Importance:** Essential

**Execution/ownership:** Most DT macros execute at preprocessing time; device initialization happens later.

**Complete implementation:** projects/02_gpio_dts/README.md. See upstream_labs/ for target-specific extensions.

**Reference:** https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/dts/index.rst

## 04.01 Nodes, properties, labels, aliases, chosen nodes, and phandles.

**Implementation:** [project 02_gpio_dts](projects/02_gpio_dts/README.md).

Node labels identify source nodes, aliases expose board-independent application names, and phandles reference other nodes.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
#define LED_NODE DT_ALIAS(led0)
#define CONSOLE_NODE DT_CHOSEN(zephyr_console)
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 04.02 status, compatible, reg, interrupts, and ranges.

**Implementation:** [project 02_gpio_dts](projects/02_gpio_dts/README.md).

compatible matches a binding; status enables a node; reg and interrupts are interpreted by its bus and interrupt parent.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
/ { td0: td-counter { compatible = "techdhaba,counter"; status = "okay"; }; };
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 04.03 Bindings and YAML schemas.

**Implementation:** [project 02_gpio_dts](projects/02_gpio_dts/README.md).

Bindings validate property names and types; a node alone does not create its software driver.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
description: Teaching counter
compatible: "techdhaba,counter"
include: base.yaml
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 04.04 Pinctrl and peripheral pin configuration.

**Implementation:** [project 02_gpio_dts](projects/02_gpio_dts/README.md).

Pinctrl selects the SoC pin functions; copying another board's pinctrl can disconnect or electrically conflict with hardware.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
/* Overlay fragment; labels must exist on this board. */
&uart0 { status = "okay"; };
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 04.05 Overlays and generated zephyr.dts.

**Implementation:** [project 02_gpio_dts](projects/02_gpio_dts/README.md).

Overlays modify the selected hardware tree; zephyr.dts is the final resolved view used for generated headers.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
cat build/gpio/zephyr/zephyr.dts
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 04.06 DT_NODELABEL, DT_ALIAS, DT_PATH, and DT_CHOSEN.

**Implementation:** [project 02_gpio_dts](projects/02_gpio_dts/README.md).

Choose node selection macros by the intended contract: label, alias, path or chosen role.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
#define N DT_NODELABEL(gpio0)
#define C DT_CHOSEN(zephyr_console)
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 04.07 DT_PROP, DT_REG_ADDR, and DT_FOREACH-style macros.

**Implementation:** [project 02_gpio_dts](projects/02_gpio_dts/README.md).

Property macros expand at compile time; reg addresses and foreach usage require properties supplied by the actual binding.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
#define PIN_COUNT DT_PROP(DT_NODELABEL(gpio0), ngpios)
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 04.08 GPIO_DT_SPEC_GET, I2C_DT_SPEC_GET, and SPI_DT_SPEC_GET.

**Implementation:** [project 02_gpio_dts](projects/02_gpio_dts/README.md).

Typed GPIO/I2C/SPI spec helpers bundle the controller and per-device parameters from devicetree.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 04.09 Devicetree errors and device readiness failures.

**Implementation:** [project 02_gpio_dts](projects/02_gpio_dts/README.md).

A disabled node or missing linked driver can cause device symbol errors; ready=false can mean initialization failed.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
if (!device_is_ready(dev)) { return -ENODEV; }
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 04.10 When to use devicetree versus Kconfig.

**Implementation:** [project 02_gpio_dts](projects/02_gpio_dts/README.md).

Hardware identity belongs in devicetree; software policies and enabled implementations belong in Kconfig.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
/* DTS selects the device; Kconfig enables GPIO support. */
CONFIG_GPIO=y
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## Common mistakes and debugging

Most DT macros execute at preprocessing time; device initialization happens later. Check generated .config, devicetree, driver enablement, supported board capabilities and ownership before changing code. The related README and upstream LAB.md describe concrete failure experiments.

**Interview:** Does status="okay" guarantee device_is_ready?

**Answer:** No. The driver may not be enabled or linked, or its initialization can fail.

# Module 5: Boot And Initialization

Reset startup, kernel initialization and application startup are different phases. Kernel objects and services are not equally available at every initialization level.

**Prerequisite:** C fundamentals and earlier modules. **Importance:** Essential

**Execution/ownership:** Early init must obey its level restrictions; application code normally runs as a thread.

**Complete implementation:** projects/01_boot/README.md. See upstream_labs/ for target-specific extensions.

**Reference:** https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## 05.01 Reset vector and architecture startup.

**Implementation:** [project 01_boot](projects/01_boot/README.md).

Reset startup is architecture-specific; inspect the ELF before choosing a reset breakpoint symbol.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
# GDB, after loading the exact ELF
info functions reset
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 05.02 Data initialization, BSS clearing, and stack setup.

**Implementation:** [project 01_boot](projects/01_boot/README.md).

Startup initializes writable data, zero-initialized storage and stack state before normal application code.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
static int initialized = 3;
static int zeroed; /* BSS: begins as zero. */
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 05.03 Kernel initialization and the main thread.

**Implementation:** [project 01_boot](projects/01_boot/README.md).

The main function runs in a kernel thread after initialization, and its return does not terminate other threads.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
int main(void) { printk("main thread
"); return 0; }
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 05.04 Initialization levels and priorities.

**Implementation:** [project 01_boot](projects/01_boot/README.md).

Initialization levels define what kernel services are available; a smaller priority runs earlier within a level.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
SYS_INIT(td_init, APPLICATION, 90);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 05.05 SYS_INIT and device initialization.

**Implementation:** [project 01_boot](projects/01_boot/README.md).

SYS_INIT registers a function; device macros register device instances with their own initialization metadata.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
static int td_init(void) { return 0; }
SYS_INIT(td_init, APPLICATION, 90);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 05.06 Code that executes without being called from main.

**Implementation:** [project 01_boot](projects/01_boot/README.md).

Static thread and initialization declarations execute through generated kernel tables rather than calls written in main.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
K_THREAD_DEFINE(tid, 1024, worker, NULL, NULL, NULL, 5, 0, 0);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 05.07 Boot ROM, vendor bootloader, MCUboot, and application boundaries.

**Implementation:** [project 01_boot](projects/01_boot/README.md).

Boot ROM is vendor hardware/platform behavior; MCUboot is optional firmware that verifies and chooses application images.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
SB_CONFIG_BOOTLOADER_MCUBOOT=y
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 05.08 Breakpoints from reset to main.

**Implementation:** [project 01_boot](projects/01_boot/README.md).

Halt-on-reset requires probe/runner support; break main first, then move backward using mapped startup symbols.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
west debug -d build/boot
# In GDB: break main
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## Common mistakes and debugging

Early init must obey its level restrictions; application code normally runs as a thread. Check generated .config, devicetree, driver enablement, supported board capabilities and ownership before changing code. The related README and upstream LAB.md describe concrete failure experiments.

**Interview:** Can an early init routine sleep?

**Answer:** Do not assume scheduling/blocking services are available there. Choose the documented initialization level and keep early setup bounded.

# Module 6: Threads And Scheduling

Scheduling follows readiness and priority, not the order of calls written in main. Start with explicit stack sizes and bounded work.

**Prerequisite:** C fundamentals and earlier modules. **Importance:** Essential

**Execution/ownership:** A stack must outlive its thread; argument pointers must stay valid until consumed.

**Complete implementation:** projects/21_dynamic_threads/README.md. See upstream_labs/ for target-specific extensions.

**Reference:** https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/index.rst

## 06.01 Thread states and lifecycle.

**Implementation:** [project 03_threads](projects/03_threads/README.md).

Ready means eligible to execute; blocked means waiting on a timeout or object; running means selected on a CPU.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
k_sleep(K_MSEC(10)); /* Running -> sleeping -> ready. */
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 06.02 K_THREAD_DEFINE and k_thread_create.

**Implementation:** [project 21_dynamic_threads](projects/21_dynamic_threads/README.md).

Static and dynamic thread creation both require an entry, stack and scheduling policy.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
k_thread_create(&thread, stack, K_THREAD_STACK_SIZEOF(stack), worker, NULL, NULL, NULL, 5, 0, K_NO_WAIT);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 06.03 Thread stacks and stack sizing.

**Implementation:** [project 21_dynamic_threads](projects/21_dynamic_threads/README.md).

Use the kernel stack macros so architecture-specific alignment and guard requirements are honored.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
K_THREAD_STACK_DEFINE(stack, 1536);
static struct k_thread thread;
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 06.04 Cooperative versus preemptive priorities.

**Implementation:** [project 03_threads](projects/03_threads/README.md).

Cooperative threads run until they block/yield or an applicable higher execution context takes over; preemptive threads can be preempted.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
/* Typical preemptive priority, subject to configured ranges. */
k_thread_priority_set(k_current_get(), 5);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 06.05 Priority numbering and scheduling rules.

**Implementation:** [project 03_threads](projects/03_threads/README.md).

In Zephyr a numerically smaller scheduling priority is higher; valid cooperative and preemptive ranges are configured.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
/* Priority 3 is higher than priority 5. */
k_thread_priority_set(tid, 3);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 06.06 Time slicing, sleeping, yielding, suspension, and termination.

**Implementation:** [project 03_threads](projects/03_threads/README.md).

Yield offers execution to eligible peers; sleep blocks for time; abort terminates a thread and requires resource cleanup planning.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
k_yield();
k_sleep(K_MSEC(20));
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 06.07 Delayed start and thread parameters.

**Implementation:** [project 21_dynamic_threads](projects/21_dynamic_threads/README.md).

A delayed start can be cancelled or explicitly started; thread parameters are three pointer-sized arguments.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
k_thread_create(&thread, stack, sizeof(stack), worker, ctx, NULL, NULL, 5, 0, K_MSEC(100));
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 06.08 Starvation and bounded execution.

**Implementation:** [project 03_threads](projects/03_threads/README.md).

High-priority CPU-bound code can starve lower priorities; bound work and block on events instead of spinning.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
if (k_sem_take(&ready, K_MSEC(100)) == 0) { process(); }
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 06.09 Thread-local state and thread naming.

**Implementation:** [project 03_threads](projects/03_threads/README.md).

Name threads for diagnostics; thread-local storage support and cost depend on configuration/toolchain.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
k_thread_name_set(tid, "sensor");
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 06.10 CPU affinity and SMP concepts where supported.

**Implementation:** [project 32_spinlock](projects/32_spinlock/README.md).

Affinity matters only on an SMP-capable configuration and requires the relevant scheduler support.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
/* Configuration-dependent extension; check return code. */
int rc = k_thread_cpu_pin(tid, 0);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## Common mistakes and debugging

A stack must outlive its thread; argument pointers must stay valid until consumed. Check generated .config, devicetree, driver enablement, supported board capabilities and ownership before changing code. The related README and upstream LAB.md describe concrete failure experiments.

**Interview:** Does time slicing solve starvation?

**Answer:** Not generally. It applies to eligible peers and does not make a low-priority thread run while a higher-priority thread remains ready.

# Module 7: Synchronization

Synchronization choices express different ownership contracts. Exclusion, notification, state flags and payload delivery should not be treated as interchangeable.

**Prerequisite:** C fundamentals and earlier modules. **Importance:** Essential

**Execution/ownership:** Mutex/condition waits require thread context; ISR operations must be explicitly supported and nonblocking.

**Complete implementation:** projects/17_events/README.md. See upstream_labs/ for target-specific extensions.

**Reference:** https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## 07.01 Mutexes and ownership.

**Implementation:** [project 04_mutex](projects/04_mutex/README.md).

A mutex has an owner and is intended for thread context; unlock from the owning thread.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
k_mutex_lock(&lock, K_FOREVER);
shared_count++;
k_mutex_unlock(&lock);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 07.02 Priority inversion and priority inheritance.

**Implementation:** [project 04_mutex](projects/04_mutex/README.md).

Priority inheritance can boost a mutex owner blocked by a higher-priority waiter; it does not remove all blocking hazards.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
/* Low owns lock; High's lock request triggers inheritance. */
k_mutex_lock(&lock, K_FOREVER);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 07.03 Semaphores: binary and counting.

**Implementation:** [project 04_mutex](projects/04_mutex/README.md).

A semaphore carries a bounded count and has no mutex-style owner; it can signal an event from an ISR.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
K_SEM_DEFINE(ready, 0, 1);
k_sem_give(&ready);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 07.04 Events and polling.

**Implementation:** [project 17_events](projects/17_events/README.md).

Events represent flags; polling waits for supported object readiness without consuming the underlying data.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
K_EVENT_DEFINE(events);
k_event_post(&events, BIT(0));
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 07.05 Condition variables.

**Implementation:** [project 23_condvar](projects/23_condvar/README.md).

A condition variable must be paired with a predicate under a mutex; waiting releases and later reacquires that mutex.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
while (!available) { k_condvar_wait(&changed, &lock, K_FOREVER); }
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 07.06 Atomic operations.

**Implementation:** [project 17_events](projects/17_events/README.md).

Atomic operations protect individual supported atomic accesses; multi-step object invariants still need a protocol.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
atomic_inc(&counter);
atomic_val_t n = atomic_get(&counter);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 07.07 Spinlocks and interrupt locking.

**Implementation:** [project 32_spinlock](projects/32_spinlock/README.md).

Spinlocks protect short nonblocking sections across CPUs; local interrupt locking alone does not serialize another CPU.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
k_spinlock_key_t key = k_spin_lock(&spin);
shared_count++;
k_spin_unlock(&spin, key);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 07.08 Deadlocks, lock ordering, and timeout design.

**Implementation:** [project 04_mutex](projects/04_mutex/README.md).

Choose one global lock order and handle timeout failures; bounded waits are not automatically deadlock-free.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
if (k_mutex_lock(&lock, K_MSEC(20)) != 0) { return -EBUSY; }
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 07.09 Selecting the correct synchronization primitive.

**Implementation:** [project 31_poll](projects/31_poll/README.md).

Use a mutex for ownership, a semaphore for count/notification and a queue for payload transfer.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
/* Queue transfers both availability and a copied payload. */
k_msgq_put(&queue, &record, K_NO_WAIT);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 07.10 Why volatile is not a synchronization mechanism.

**Implementation:** [project 17_events](projects/17_events/README.md).

volatile forces relevant observable accesses but does not make increments atomic or establish a full synchronization protocol.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
/* Correct atomic shared increment. */
atomic_inc(&counter);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## Common mistakes and debugging

Mutex/condition waits require thread context; ISR operations must be explicitly supported and nonblocking. Check generated .config, devicetree, driver enablement, supported board capabilities and ownership before changing code. The related README and upstream LAB.md describe concrete failure experiments.

**Interview:** Why must a condition wait use a predicate loop?

**Answer:** The predicate can change before the waiter reacquires the mutex. Recheck state under the mutex rather than assuming notification guarantees it.

# Module 8: Data Exchange And Shared Memory

Transfer semantics decide whether data is copied or a pointer remains live. Capacity, loss policy and the release owner are part of the interface.

**Prerequisite:** C fundamentals and earlier modules. **Importance:** Essential

**Execution/ownership:** Never return stack-backed or freed objects while a consumer/DMA still owns them.

**Complete implementation:** projects/18_fifo/README.md. See upstream_labs/ for target-specific extensions.

**Reference:** https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## 08.01 Message queues.

**Implementation:** [project 05_msgq](projects/05_msgq/README.md).

Message queues copy fixed-size records, so the sender's stack record can be reused after a successful put.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
K_MSGQ_DEFINE(queue, sizeof(struct sample), 4, 4);
int rc = k_msgq_put(&queue, &record, K_MSEC(10));
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 08.02 FIFOs and LIFOs.

**Implementation:** [project 18_fifo](projects/18_fifo/README.md).

FIFO/LIFO APIs transfer pointers; a queued item's first word is reserved for the kernel link and its lifetime must outlast queuing.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
struct item { void *reserved; int value; };
k_fifo_put(&fifo, &persistent_item);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 08.03 Pipes.

**Implementation:** [project 29_pipe](projects/29_pipe/README.md).

Pipes transfer byte streams; reads may return fewer bytes than requested, so preserve framing explicitly.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
int n = k_pipe_write(&pipe, bytes, length, K_MSEC(10));
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 08.04 Ring buffers.

**Implementation:** [project 19_ringbuf](projects/19_ringbuf/README.md).

A ring buffer stores bytes with separate producer/consumer positions; multi-producer access requires external serialization.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
uint32_t n = ring_buf_put(&ring, bytes, length);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 08.05 Shared buffers and ownership.

**Implementation:** [project 18_fifo](projects/18_fifo/README.md).

Pointer transfer needs a clear allocation, consumption and release owner; copying and lifetime are separate concerns.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
k_fifo_put(&fifo, block); /* Receiver returns block to its slab. */
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 08.06 Copy-based versus pointer-based communication.

**Implementation:** [project 05_msgq](projects/05_msgq/README.md).

Copy queues isolate small values; pointer queues avoid large copies but transfer lifetime responsibility.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
struct sample copy;
k_msgq_get(&queue, &copy, K_FOREVER);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 08.07 Backpressure, overflow, and dropped-event accounting.

**Implementation:** [project 05_msgq](projects/05_msgq/README.md).

A full queue is a design event; count dropped records or apply bounded blocking instead of silently losing state.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
if (k_msgq_put(&queue, &record, K_NO_WAIT)) { atomic_inc(&drops); }
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 08.08 Producer-consumer design.

**Implementation:** [project 05_msgq](projects/05_msgq/README.md).

Separate acquisition from processing so slow consumers do not run in the acquisition context.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
k_msgq_get(&queue, &record, K_FOREVER);
process_record(&record);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 08.09 Memory ordering, barriers, and cache coherency.

**Implementation:** [project 32_spinlock](projects/32_spinlock/README.md).

CPU ordering and DMA cache visibility are different problems; a barrier alone does not clean dirty cache lines.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
/* Cache-capable target only; align/size according to its rules. */
int rc = sys_cache_data_flush_range(buf, len);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 08.10 ISR-to-thread and thread-to-thread communication.

**Implementation:** [project 07_workqueue](projects/07_workqueue/README.md).

ISR producers must use only ISR-safe operations and nonblocking timeouts; defer expensive processing to a thread.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
int rc = k_msgq_put(&queue, &record, K_NO_WAIT);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## Common mistakes and debugging

Never return stack-backed or freed objects while a consumer/DMA still owns them. Check generated .config, devicetree, driver enablement, supported board capabilities and ownership before changing code. The related README and upstream LAB.md describe concrete failure experiments.

**Interview:** What does a FIFO put copy?

**Answer:** It queues an item pointer using its reserved linkage word. It does not copy the application payload like a message queue.

# Module 9: Timing And Deferred Execution

Timeouts define when work becomes eligible, not a guaranteed execution deadline. Account for tick rounding, scheduling, handler duration and overload.

**Prerequisite:** C fundamentals and earlier modules. **Importance:** Intermediate

**Execution/ownership:** Timer expiry is ISR context; work handlers run in a workqueue thread.

**Complete implementation:** projects/22_periodic/README.md. See upstream_labs/ for target-specific extensions.

**Reference:** https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/index.rst

## 09.01 System ticks, uptime, cycles, and timeout APIs.

**Implementation:** [project 22_periodic](projects/22_periodic/README.md).

Uptime is monotonic since boot; cycles provide finer counters whose conversion depends on the configured frequency.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
int64_t ms = k_uptime_get();
uint32_t cycles = k_cycle_get_32();
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 09.02 Relative and absolute timing.

**Implementation:** [project 22_periodic](projects/22_periodic/README.md).

Relative waits measure from the call; an absolute schedule targets a fixed time base.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
int64_t next = k_uptime_get() + 100;
k_sleep(K_TIMEOUT_ABS_MS(next));
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 09.03 Kernel timers and callback context.

**Implementation:** [project 07_workqueue](projects/07_workqueue/README.md).

A timer expiry handler runs in clock interrupt context; it may signal work but must not sleep.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
static void expiry(struct k_timer *t) { k_sem_give(&ready); }
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 09.04 Workqueues and the system workqueue.

**Implementation:** [project 07_workqueue](projects/07_workqueue/README.md).

The system workqueue is a shared thread; slow handlers delay unrelated work using the same queue.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
K_WORK_DEFINE(work, handle);
k_work_submit(&work);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 09.05 Delayable work.

**Implementation:** [project 25_button](projects/25_button/README.md).

Delayable work combines a timeout with queued execution; reschedule changes its deadline according to API semantics.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
k_work_reschedule(&debounce, K_MSEC(20));
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 09.06 Dedicated workqueues.

**Implementation:** [project 07_workqueue](projects/07_workqueue/README.md).

A dedicated workqueue isolates slow operations at the cost of another stack and scheduler object.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
k_work_queue_start(&queue, stack, K_THREAD_STACK_SIZEOF(stack), 6, NULL);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 09.07 Work cancellation, synchronization, and coalescing.

**Implementation:** [project 25_button](projects/25_button/README.md).

Repeated submits can coalesce; cancellation needs synchronization before freeing handler-owned context.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
struct k_work_sync sync;
k_work_cancel_delayable_sync(&debounce, &sync);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 09.08 Measuring latency and jitter.

**Implementation:** [project 22_periodic](projects/22_periodic/README.md).

Measure before/after with a hardware-appropriate counter and account for logging overhead and counter wrap.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
uint32_t elapsed = k_cycle_get_32() - start;
uint64_t ns = k_cyc_to_ns_floor64(elapsed);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 09.09 Avoiding drift in periodic applications.

**Implementation:** [project 22_periodic](projects/22_periodic/README.md).

A fixed next-release deadline avoids accumulating processing time into every period; define an overrun policy.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
next += 100;
k_sleep(K_TIMEOUT_ABS_MS(next));
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## Common mistakes and debugging

Timer expiry is ISR context; work handlers run in a workqueue thread. Check generated .config, devicetree, driver enablement, supported board capabilities and ownership before changing code. The related README and upstream LAB.md describe concrete failure experiments.

**Interview:** Does one k_work submit guarantee one future callback?

**Answer:** No. Submissions can coalesce while an item is already queued; use a queue/counter for multiplicity.

# Module 10: Interrupts And Dma

Interrupt work and DMA ownership cross execution contexts. A real DMA setup must match its controller, request routing, channel and memory constraints.

**Prerequisite:** C fundamentals and earlier modules. **Importance:** Advanced

**Execution/ownership:** ISR callbacks may only signal/defer through safe APIs; buffers remain owned until completion/cancellation is confirmed.

**Complete implementation:** projects/07_workqueue/README.md. See upstream_labs/ for target-specific extensions.

**Reference:** https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/dma.rst

## 10.01 Interrupt registration and priorities.

**Implementation:** [project 07_workqueue](projects/07_workqueue/README.md).

Interrupt routing uses architecture/SoC metadata and a supported controller; do not invent vector numbers.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
/* Template: replace real IRQ and priority from the target. */
IRQ_CONNECT(MY_IRQ, MY_PRIO, isr, NULL, 0);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 10.02 ISR execution constraints.

**Implementation:** [project 07_workqueue](projects/07_workqueue/README.md).

An ISR must finish quickly, cannot sleep and may call only APIs explicitly permitted in interrupt context.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
k_sem_give(&ready); /* Process in a waiting thread. */
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 10.03 Normal and zero-latency interrupts.

**Implementation:** [project 07_workqueue](projects/07_workqueue/README.md).

Zero-latency IRQs are architecture/configuration-specific and bypass normal kernel masking; treat them as outside normal kernel interaction.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
/* Conceptual IRQ flag; only on supporting targets. */
IRQ_ZERO_LATENCY
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 10.04 Interrupt nesting and latency.

**Implementation:** [project 07_workqueue](projects/07_workqueue/README.md).

Higher interrupt urgency and nesting are architecture-dependent; measure worst-case masking and nested execution.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
uint32_t entered = k_cycle_get_32(); /* Instrument, do not print in ISR. */
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 10.05 Deferred processing.

**Implementation:** [project 07_workqueue](projects/07_workqueue/README.md).

Deferred work moves nonurgent processing into a schedulable thread.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
k_work_submit(&deferred);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 10.06 DMA concepts and Zephyr DMA API.

**Implementation:** [project 07_workqueue](projects/07_workqueue/README.md). **Target-specific extension:** [upstream dma](upstream_labs/dma/LAB.md).

A DMA transfer has device/channel setup, source/destination blocks, request routing and completion handling.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
struct dma_config cfg = { .channel_direction = MEMORY_TO_MEMORY, .block_count = 1 };
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 10.07 Buffer lifetime, alignment, and cache maintenance.

**Implementation:** [project 07_workqueue](projects/07_workqueue/README.md). **Target-specific extension:** [upstream dma](upstream_labs/dma/LAB.md).

DMA buffers must remain alive and satisfy alignment/cache requirements until completion or confirmed cancellation.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
static uint8_t rx_buf[256] __aligned(32); /* Verify actual target requirement. */
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 10.08 Completion callbacks and error handling.

**Implementation:** [project 07_workqueue](projects/07_workqueue/README.md). **Target-specific extension:** [upstream dma](upstream_labs/dma/LAB.md).

A completion callback records status and signals a thread; error codes and callback context follow the driver contract.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
static void done(const struct device *d, void *u, uint32_t ch, int status)
{ /* Record status; signal a thread using ISR-safe operations. */ }
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 10.09 DMA-driven peripheral pipelines.

**Implementation:** [project 07_workqueue](projects/07_workqueue/README.md). **Target-specific extension:** [upstream dma](upstream_labs/dma/LAB.md).

A ping-pong pipeline processes one buffer while DMA fills another, with explicit ownership at each completion.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
enum owner { FREE, DMA_OWNED, CPU_OWNED };
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 10.10 Architecture- and board-specific limitations.

**Implementation:** [project 07_workqueue](projects/07_workqueue/README.md). **Target-specific extension:** [upstream dma](upstream_labs/dma/LAB.md).

DMA request IDs, channels and cache policy vary by SoC; start from a matching board sample.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
west build -b YOUR_DMA_BOARD "$ZEPHYR_BASE/tests/drivers/dma/loop_transfer"
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## Common mistakes and debugging

ISR callbacks may only signal/defer through safe APIs; buffers remain owned until completion/cancellation is confirmed. Check generated .config, devicetree, driver enablement, supported board capabilities and ownership before changing code. The related README and upstream LAB.md describe concrete failure experiments.

**Interview:** Does a memory barrier fix DMA cache coherency?

**Answer:** No. Ordering is different from moving dirty or stale cache lines; perform the target's required cache maintenance and ownership transitions.

# Module 11: Memory Management And Protection

Memory strategy includes capacity, lifetime, alignment, access rights and failure recovery. Fixed pools make exhaustion explicit; protection catches some invalid access.

**Prerequisite:** C fundamentals and earlier modules. **Importance:** Advanced

**Execution/ownership:** Never allocate without checking capacity or release resources still owned by another context.

**Complete implementation:** projects/20_memory/README.md. See upstream_labs/ for target-specific extensions.

**Reference:** https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/memory_management/index.rst

## 11.01 Static, stack, and heap allocation.

**Implementation:** [project 20_memory](projects/20_memory/README.md).

Static storage persists for the program; stack storage belongs to a call/thread; heap storage requires explicit release.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
static uint8_t persistent[32];
uint8_t temporary[16];
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 11.02 k_malloc/k_free and kernel heaps.

**Implementation:** [project 20_memory](projects/20_memory/README.md).

Check allocations, bound sizes and free exactly once; avoid unpredictable heap use in critical paths.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
void *p = k_malloc(64);
if (p != NULL) { k_free(p); }
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 11.03 Memory slabs and fixed-size object allocation.

**Implementation:** [project 20_memory](projects/20_memory/README.md).

Memory slabs allocate equal-size blocks and bound allocation behavior and memory use.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
K_MEM_SLAB_DEFINE(pool, 32, 4, 4);
void *block;
int rc = k_mem_slab_alloc(&pool, &block, K_NO_WAIT);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 11.04 Buffer pools and fragmentation.

**Implementation:** [project 20_memory](projects/20_memory/README.md).

Pools make capacity explicit; general heap fragmentation can make a large allocation fail despite free bytes.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
/* Four fixed blocks cannot promise a fifth allocation. */
k_mem_slab_free(&pool, block);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 11.05 Stack overflow detection and stack usage.

**Implementation:** [project 21_dynamic_threads](projects/21_dynamic_threads/README.md).

Measure unused stack and exercise worst-case paths; guards detect some overruns but do not replace sizing.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
size_t unused;
int rc = k_thread_stack_space_get(tid, &unused);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 11.06 Alignment, structure padding, and packed access risks.

**Implementation:** [project 15_ai_review](projects/15_ai_review/README.md).

Packed layouts may produce unaligned fields; parse external bytes explicitly instead of dereferencing a packed register struct.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
uint16_t v = sys_get_le16(&packet[1]);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 11.07 MPU, userspace, memory domains, and permissions.

**Implementation:** [project 20_memory](projects/20_memory/README.md). **Target-specific extension:** [upstream userspace](upstream_labs/userspace/LAB.md).

Userspace uses permissions and memory domains to limit access, subject to MPU/MMU and architecture support.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
CONFIG_USERSPACE=y
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 11.08 User versus supervisor execution.

**Implementation:** [project 20_memory](projects/20_memory/README.md). **Target-specific extension:** [upstream userspace](upstream_labs/userspace/LAB.md).

A user thread can only access granted kernel objects and allowed memory through supported interfaces.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
k_object_access_grant(&ready, user_tid);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 11.09 Memory protection faults and debugging.

**Implementation:** [project 13_debug](projects/13_debug/README.md).

A protection fault is evidence of access violation; capture fault status and the instruction/address before guessing.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
/* GDB: inspect the actual exception frame and fault registers. */
info registers
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 11.10 Shared memory on single-core versus multicore systems.

**Implementation:** [project 32_spinlock](projects/32_spinlock/README.md). **Target-specific extension:** [upstream shared_memory](upstream_labs/shared_memory/LAB.md).

Shared memory on another core requires an ownership and coherency protocol plus signaling; a C pointer alone is insufficient.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
struct shared_desc { uint32_t sequence; uint32_t length; };
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## Common mistakes and debugging

Never allocate without checking capacity or release resources still owned by another context. Check generated .config, devicetree, driver enablement, supported board capabilities and ownership before changing code. The related README and upstream LAB.md describe concrete failure experiments.

**Interview:** Why is packed not a general MMIO solution?

**Answer:** Packed fields may be unaligned and access width/semantics may violate the hardware specification. Use correctly sized register accesses and defined layouts.

# Module 12: Device Model And Driver Development

The virtual driver lab provides a binding, per-instance config/data, registration and a narrow API. It teaches the structure without inventing physical registers.

**Prerequisite:** C fundamentals and earlier modules. **Importance:** Advanced

**Execution/ownership:** Driver state shared across callback/thread contexts requires synchronization suited to both.

**Complete implementation:** projects/24_virtual_driver/README.md. See upstream_labs/ for target-specific extensions.

**Reference:** https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/drivers/index.rst

## 12.01 struct device, device readiness, and initialization.

**Implementation:** [project 24_virtual_driver](projects/24_virtual_driver/README.md).

A device object links a configured hardware instance to driver state and API; readiness reflects initialization success.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
const struct device *dev = DEVICE_DT_GET(DT_NODELABEL(td0));
if (!device_is_ready(dev)) { return -ENODEV; }
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 12.02 Driver API tables, immutable configuration, and runtime data.

**Implementation:** [project 24_virtual_driver](projects/24_virtual_driver/README.md).

Immutable configuration holds instance parameters; mutable data holds state; an API table exposes operations.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
struct td_cfg { int initial; };
struct td_data { atomic_t value; };
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 12.03 DEVICE_DT_DEFINE and DEVICE_DT_INST_DEFINE.

**Implementation:** [project 24_virtual_driver](projects/24_virtual_driver/README.md).

Device definition macros generate instance objects and initialization metadata for enabled nodes.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
DEVICE_DT_INST_DEFINE(0, td_init, NULL, &data, &cfg, POST_KERNEL, 90, NULL);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 12.04 Devicetree instance macros and bindings.

**Implementation:** [project 24_virtual_driver](projects/24_virtual_driver/README.md).

DT_DRV_COMPAT selects matching instances and foreach macros generate one object per enabled instance.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
#define DT_DRV_COMPAT techdhaba_counter
DT_INST_FOREACH_STATUS_OKAY(TD_DEFINE)
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 12.05 Kconfig and CMake integration.

**Implementation:** [project 24_virtual_driver](projects/24_virtual_driver/README.md).

A driver source must actually be compiled and its Kconfig enabled; a devicetree binding alone does not link code.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
zephyr_library_sources_ifdef(CONFIG_TD_COUNTER td_counter.c)
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 12.06 Implementing a small custom driver.

**Implementation:** [project 24_virtual_driver](projects/24_virtual_driver/README.md).

A small virtual counter driver is enough to demonstrate binding, instance data, initialization and an application-facing API.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
int td_counter_get(const struct device *dev, int *out);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 12.07 Interrupt-driven and asynchronous driver behavior.

**Implementation:** [project 24_virtual_driver](projects/24_virtual_driver/README.md).

Callbacks and async operations need documented execution context, buffer ownership and cancellation semantics.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
typedef void (*td_done_t)(int status, void *user);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 12.08 Driver concurrency and error propagation.

**Implementation:** [project 24_virtual_driver](projects/24_virtual_driver/README.md).

Serialize state shared by application threads and callback/ISR contexts using a compatible mechanism.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
atomic_set(&data->value, new_value);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 12.09 Device power management integration.

**Implementation:** [project 24_virtual_driver](projects/24_virtual_driver/README.md).

Power callbacks must preserve correct device state across suspend and resume; use PM only when the driver supports it.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
PM_DEVICE_DT_INST_DEFINE(0, td_pm_action);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 12.10 Debugging undefined device symbols.

**Implementation:** [project 24_virtual_driver](projects/24_virtual_driver/README.md).

An undefined __device_dts_ord symbol often means a referenced device instance was not produced by its driver.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
rg '__device_dts_ord' build/driver/zephyr/zephyr.map
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 12.11 Clear separation between application code and a reusable driver.

**Implementation:** [project 24_virtual_driver](projects/24_virtual_driver/README.md).

Applications request behavior through the API; the driver owns hardware details and initialization.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
int rc = td_counter_get(dev, &count);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## Common mistakes and debugging

Driver state shared across callback/thread contexts requires synchronization suited to both. Check generated .config, devicetree, driver enablement, supported board capabilities and ownership before changing code. The related README and upstream LAB.md describe concrete failure experiments.

**Interview:** Why is a node present but its device symbol missing?

**Answer:** The node may be disabled, lack an enabled driver implementation, or the driver source may not be included in the build.

# Module 13: Peripherals

Each peripheral has a distinct electrical and buffer contract. Use the verified upstream sample for the chosen board before integrating an external device.

**Prerequisite:** C fundamentals and earlier modules. **Importance:** Intermediate

**Execution/ownership:** GPIO callbacks are ISR-like; asynchronous peripheral callbacks follow their documented driver context.

**Complete implementation:** projects/25_button/README.md. See upstream_labs/ for target-specific extensions.

**Reference:** https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/peripherals/index.rst

## 13.01 GPIO output and input.

**Implementation:** [project 02_gpio_dts](projects/02_gpio_dts/README.md).

GPIO configuration includes logical polarity; input reads and output writes must match the selected pin flags.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
int rc = gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 13.02 Interrupt-driven buttons and debounce.

**Implementation:** [project 25_button](projects/25_button/README.md).

An edge ISR only schedules delayed work; the worker samples the stable level after a debounce interval.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
k_work_reschedule(&button_work, K_MSEC(25));
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 13.03 UART polling, interrupt-driven, and asynchronous APIs.

**Implementation:** [project 26_uart_poll](projects/26_uart_poll/README.md). **Target-specific extension:** [upstream uart_async](upstream_labs/uart_async/LAB.md).

UART polling is simple but blocking; IRQ and async modes require their distinct buffer/callback contracts.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
uart_poll_out(console, 'T');
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 13.04 I2C sensor access and bus errors.

**Implementation:** [project 08_i2c](projects/08_i2c/README.md).

I2C transfers can fail due to wiring, address, power or bus state; preserve and report the actual error.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
int rc = i2c_write_read_dt(&sensor, &reg, 1, buf, sizeof(buf));
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 13.05 SPI transactions and chip-select behavior.

**Implementation:** [project 25_button](projects/25_button/README.md). **Target-specific extension:** [upstream spi](upstream_labs/spi/LAB.md).

SPI transactions need mode, frequency, word size and CS behavior; keep TX/RX buffers valid through completion.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
int rc = spi_transceive_dt(&spi, &tx_set, &rx_set);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 13.06 ADC sampling.

**Implementation:** [project 25_button](projects/25_button/README.md). **Target-specific extension:** [upstream adc](upstream_labs/adc/LAB.md).

ADC channels need gain, reference, acquisition time and input selection appropriate to the analog source.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
int rc = adc_channel_setup_dt(&adc);
int rc2 = adc_read_dt(&adc, &sequence);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 13.07 PWM generation.

**Implementation:** [project 25_button](projects/25_button/README.md). **Target-specific extension:** [upstream pwm](upstream_labs/pwm/LAB.md).

PWM APIs use a channel period and pulse width; physical behavior depends on polarity and controller resolution.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
int rc = pwm_set_dt(&pwm, PWM_MSEC(20), PWM_MSEC(1));
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 13.08 Counter and hardware timer APIs.

**Implementation:** [project 25_button](projects/25_button/README.md). **Target-specific extension:** [upstream counter](upstream_labs/counter/LAB.md).

The counter subsystem exposes hardware counting and alarms independently of kernel software timers.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
uint32_t ticks;
int rc = counter_get_value(counter_dev, &ticks);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 13.09 Watchdog.

**Implementation:** [project 25_button](projects/25_button/README.md). **Target-specific extension:** [upstream watchdog](upstream_labs/watchdog/LAB.md).

A watchdog must be fed only after meaningful health checks; supported timeouts and reset behavior are hardware-specific.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
int rc = wdt_feed(wdt_dev, channel_id);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 13.10 RTC where supported.

**Implementation:** [project 25_button](projects/25_button/README.md). **Target-specific extension:** [upstream rtc](upstream_labs/rtc/LAB.md).

RTC maintains calendar-style time only with suitable hardware/clock/power configuration; uptime is different.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
struct rtc_time now;
int rc = rtc_get_time(rtc_dev, &now);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 13.11 Sensor subsystem and triggers.

**Implementation:** [project 25_button](projects/25_button/README.md). **Target-specific extension:** [upstream sensor](upstream_labs/sensor/LAB.md).

Sensor APIs expose standard channels; trigger callbacks can have driver-specific context and should defer slow work.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
sensor_sample_fetch(sensor);
sensor_channel_get(sensor, SENSOR_CHAN_AMBIENT_TEMP, &value);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 13.12 I2S/audio concepts and board-dependent examples.

**Implementation:** [project 25_button](projects/25_button/README.md). **Target-specific extension:** [upstream i2s](upstream_labs/i2s/LAB.md).

I2S uses clock, format and memory-block ownership contracts; configure against a real codec and board wiring.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
int rc = i2s_configure(i2s_dev, I2S_DIR_TX, &cfg);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 13.13 CAN/CAN FD where hardware supports them.

**Implementation:** [project 25_button](projects/25_button/README.md). **Target-specific extension:** [upstream can](upstream_labs/can/LAB.md).

CAN needs transceiver, bitrate and bus termination; CAN FD requires controller and transceiver support.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
int rc = can_start(can_dev);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 13.14 USB device concepts and a supported sample.

**Implementation:** [project 25_button](projects/25_button/README.md). **Target-specific extension:** [upstream usb](upstream_labs/usb/LAB.md).

USB needs a board with a supported USB device controller and correct stack/sample configuration.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
west build -b YOUR_USB_BOARD "$ZEPHYR_BASE/samples/subsys/usb/console"
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## Common mistakes and debugging

GPIO callbacks are ISR-like; asynchronous peripheral callbacks follow their documented driver context. Check generated .config, devicetree, driver enablement, supported board capabilities and ownership before changing code. The related README and upstream LAB.md describe concrete failure experiments.

**Interview:** Can a console UART also be used freely by an async application?

**Answer:** Not safely without an ownership plan. Competing console/shell/application callbacks and buffers can conflict; use a separate UART.

# Module 14: Zbus And Application Architecture

zbus decouples producers from observers but does not remove execution-context, locking or capacity concerns. State publication differs from preserving every sample.

**Prerequisite:** C fundamentals and earlier modules. **Importance:** Intermediate

**Execution/ownership:** Listeners run in publisher context; subscribers process later and need a clear state/event contract.

**Complete implementation:** projects/06_zbus/README.md. See upstream_labs/ for target-specific extensions.

**Reference:** https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/zbus/index.rst

## 14.01 Channels, publishers, listeners, and subscribers.

**Implementation:** [project 06_zbus](projects/06_zbus/README.md).

zbus gives publishers a stable channel contract and observers a way to react without direct module references.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
int rc = zbus_chan_pub(&channel, &reading, K_MSEC(20));
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 14.02 Message subscribers versus channel notifications.

**Implementation:** [project 06_zbus](projects/06_zbus/README.md). **Target-specific extension:** [upstream zbus_message](upstream_labs/zbus_message/LAB.md).

Normal subscribers queue channel references; message subscribers preserve per-publication message copies with capacity limits.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
const struct zbus_channel *changed;
zbus_sub_wait(&subscriber, &changed, K_FOREVER);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 14.03 Callback execution context and channel locking.

**Implementation:** [project 06_zbus](projects/06_zbus/README.md).

Listeners run in publisher context while the channel is locked; do not block or recursively acquire it.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
const struct reading *r = zbus_chan_const_msg(chan);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 14.04 Validation, timeouts, and observer behavior.

**Implementation:** [project 06_zbus](projects/06_zbus/README.md).

Validate a message before distributing it; handle failed publication and observer resource exhaustion.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
if (zbus_chan_pub(&channel, &reading, K_NO_WAIT) != 0) { dropped++; }
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 14.05 Slow consumers and delivery semantics.

**Implementation:** [project 06_zbus](projects/06_zbus/README.md). **Target-specific extension:** [upstream zbus_message](upstream_labs/zbus_message/LAB.md).

A later channel read sees current state, not necessarily each historical event; select the observer type accordingly.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
zbus_chan_read(changed, &latest, K_MSEC(20));
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 14.06 zbus versus message queues.

**Implementation:** [project 06_zbus](projects/06_zbus/README.md).

Queues deliver records to consumers; zbus distributes channel state/events to multiple observers according to their type.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
/* Single consumer stream: k_msgq; multi-observer state: zbus. */
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 14.07 zbus versus Linux D-Bus at a conceptual level.

**Implementation:** [project 06_zbus](projects/06_zbus/README.md).

D-Bus is generally a process IPC service with a different runtime and transport model; zbus is in-process embedded communication.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
/* zbus runs inside the Zephyr application address space. */
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 14.08 Decoupled sensor-processing-communication design.

**Implementation:** [project 30_sensor_capstone](projects/30_sensor_capstone/README.md).

Keep sensor acquisition, decision and transport modules behind typed contracts so transport can change independently.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
struct reading { int32_t milli_c; uint32_t sequence; };
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 14.09 State machines, error states, and component interfaces.

**Implementation:** [project 30_sensor_capstone](projects/30_sensor_capstone/README.md).

A state machine makes startup, healthy, degraded and recovery transitions explicit and testable.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
enum state { STARTING, HEALTHY, DEGRADED, RECOVERING };
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## Common mistakes and debugging

Listeners run in publisher context; subscribers process later and need a clear state/event contract. Check generated .config, devicetree, driver enablement, supported board capabilities and ownership before changing code. The related README and upstream LAB.md describe concrete failure experiments.

**Interview:** Does a normal subscriber receive a copy of every message?

**Answer:** No. It receives channel notifications; later reads may see newer state. Message subscribers provide copies subject to resource limits.

# Module 15: Bluetooth Low Energy

Define a GATT schema, security policy and connection lifecycle before adding commands. Discovery, connection, subscription and application acknowledgment are separate steps.

**Prerequisite:** C fundamentals and earlier modules. **Importance:** Intermediate

**Execution/ownership:** Callbacks must respect Bluetooth stack rules; retain connections explicitly when storing references.

**Complete implementation:** projects/09_ble/README.md. See upstream_labs/ for target-specific extensions.

**Reference:** https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/bluetooth/api/index.rst

## 15.01 GAP and GATT responsibilities.

**Implementation:** [project 09_ble](projects/09_ble/README.md).

GAP controls discovery and connections; GATT organizes application attributes and access operations.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
int rc = bt_enable(NULL);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 15.02 Advertising, scanning, and connections.

**Implementation:** [project 09_ble](projects/09_ble/README.md). **Target-specific extension:** [upstream bluetooth_central](upstream_labs/bluetooth_central/LAB.md).

Advertisements expose limited discovery data; scanning and connection creation are distinct procedures.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
int rc = bt_le_scan_start(BT_LE_SCAN_ACTIVE, device_found);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 15.03 Central and peripheral roles.

**Implementation:** [project 09_ble](projects/09_ble/README.md).

Central initiates a connection; peripheral advertises connectably; roles do not decide every GATT client/server behavior.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
/* Peripheral teaching baseline. */
CONFIG_BT_PERIPHERAL=y
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 15.04 Services, characteristics, and descriptors.

**Implementation:** [project 09_ble](projects/09_ble/README.md).

Services group characteristics; descriptors such as CCC configure client behavior.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
BT_GATT_PRIMARY_SERVICE(&service_uuid)
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 15.05 Custom UUIDs.

**Implementation:** [project 09_ble](projects/09_ble/README.md).

Use a consistent 128-bit UUID contract and document byte encoding through Zephyr helpers.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
BT_UUID_128_ENCODE(0x12345678,0x1234,0x5678,0x1234,0x56789abcdef0)
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 15.06 Read, write, notify, and indicate.

**Implementation:** [project 09_ble](projects/09_ble/README.md).

Read/write are client operations; notify is unacknowledged at ATT level and indicate includes confirmation.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
int rc = bt_gatt_notify(conn, attr, payload, len);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 15.07 CCC configuration.

**Implementation:** [project 09_ble](projects/09_ble/README.md).

Notifications require a client subscription represented by the CCC descriptor; connection alone is insufficient.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
BT_GATT_CCC(ccc_changed, BT_GATT_PERM_READ | BT_GATT_PERM_WRITE)
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 15.08 MTU and payload considerations.

**Implementation:** [project 09_ble](projects/09_ble/README.md).

ATT notification payload is constrained by negotiated MTU; application fragmentation is needed for larger messages.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
uint16_t mtu = bt_gatt_get_mtu(conn); /* Account for ATT overhead. */
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 15.09 Pairing, bonding, authentication, and encryption.

**Implementation:** [project 09_ble](projects/09_ble/README.md). **Target-specific extension:** [upstream bluetooth_security](upstream_labs/bluetooth_security/LAB.md).

Pairing establishes security; bonding stores keys; authentication strength depends on the pairing method and policy.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
int rc = bt_conn_set_security(conn, BT_SECURITY_L2);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 15.10 Persistent Bluetooth settings.

**Implementation:** [project 09_ble](projects/09_ble/README.md).

Persistent Bluetooth state needs settings initialization/loading with a valid backend before normal use.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
int rc = settings_load();
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 15.11 Disconnect handling and reconnection.

**Implementation:** [project 09_ble](projects/09_ble/README.md).

Handle disconnection explicitly, release owned connection references and schedule advertising/reconnect from an appropriate context.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
bt_conn_unref(owned_conn);
owned_conn = NULL;
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 15.12 Two-board command/acknowledgment project.

**Implementation:** [project 09_ble](projects/09_ble/README.md). **Target-specific extension:** [upstream bluetooth_central](upstream_labs/bluetooth_central/LAB.md).

Use sequence IDs, bounded command lengths and explicit acknowledgments; reconnect must not repeat a non-idempotent action blindly.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
struct command { uint32_t seq; uint8_t opcode; };
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 15.13 Buffer lifetime, connection references, and callback constraints.

**Implementation:** [project 09_ble](projects/09_ble/README.md).

Keep referenced connections alive with bt_conn_ref and follow API-specific buffer-copy or lifetime rules.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
owned_conn = bt_conn_ref(conn);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## Common mistakes and debugging

Callbacks must respect Bluetooth stack rules; retain connections explicitly when storing references. Check generated .config, devicetree, driver enablement, supported board capabilities and ownership before changing code. The related README and upstream LAB.md describe concrete failure experiments.

**Interview:** Does pairing mean application commands cannot be replayed?

**Answer:** No. Link security is not an application command deduplication protocol. Use sequence/transaction IDs where needed.

# Module 16: Networking And Connectivity

Bring up link and IP readiness before sockets, then add application protocol and TLS with explicit recovery. The same socket API does not make boards interchangeable.

**Prerequisite:** C fundamentals and earlier modules. **Importance:** Intermediate

**Execution/ownership:** Networking callbacks should signal state; long retries belong in a controlled worker/state machine.

**Complete implementation:** projects/30_sensor_capstone/README.md. See upstream_labs/ for target-specific extensions.

**Reference:** https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/connectivity/networking/index.rst

## 16.01 Network interfaces and addressing.

**Implementation:** [project 30_sensor_capstone](projects/30_sensor_capstone/README.md). **Target-specific extension:** [upstream wifi](upstream_labs/wifi/LAB.md).

An interface being administratively up does not prove link or IP readiness; wait for relevant network events.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
struct net_if *iface = net_if_get_default();
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 16.02 Sockets and TCP/UDP.

**Implementation:** [project 30_sensor_capstone](projects/30_sensor_capstone/README.md). **Target-specific extension:** [upstream http_tls](upstream_labs/http_tls/LAB.md).

Sockets expose streams or datagrams; handle short sends/receives and all error paths.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
int fd = zsock_socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 16.03 DNS and DHCP concepts.

**Implementation:** [project 30_sensor_capstone](projects/30_sensor_capstone/README.md). **Target-specific extension:** [upstream http_tls](upstream_labs/http_tls/LAB.md).

DNS resolves names; DHCP configures addresses; both can fail or take time independently.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
int rc = zsock_getaddrinfo("example.com", "443", &hints, &result);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 16.04 Wi-Fi and Ethernet using supported hardware.

**Implementation:** [project 30_sensor_capstone](projects/30_sensor_capstone/README.md). **Target-specific extension:** [upstream wifi](upstream_labs/wifi/LAB.md).

Wi-Fi/Ethernet link setup is board/driver-specific; use the target sample before layering application protocols.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
west build -b frdm_rw612 "$ZEPHYR_BASE/samples/net/wifi/shell"
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 16.05 MQTT publishing/subscribing.

**Implementation:** [project 30_sensor_capstone](projects/30_sensor_capstone/README.md). **Target-specific extension:** [upstream mqtt](upstream_labs/mqtt/LAB.md).

MQTT requires a live network, broker configuration, event processing and keepalive maintenance.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
int rc = mqtt_connect(&client);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 16.06 HTTP client and TLS.

**Implementation:** [project 30_sensor_capstone](projects/30_sensor_capstone/README.md). **Target-specific extension:** [upstream http_tls](upstream_labs/http_tls/LAB.md).

HTTP handles request/response framing; TLS adds certificate validation and secure transport rather than fixing application trust decisions.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
int rc = http_client_req(fd, &request, 5000, user_data);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 16.07 Network timeouts, retries, and reconnection.

**Implementation:** [project 30_sensor_capstone](projects/30_sensor_capstone/README.md). **Target-specific extension:** [upstream mqtt](upstream_labs/mqtt/LAB.md).

Use bounded retries with backoff and explicit state; a failed connection is not repaired by a tight infinite retry loop.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
k_sleep(K_MSEC(backoff_ms));
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 16.08 Credential storage.

**Implementation:** [project 30_sensor_capstone](projects/30_sensor_capstone/README.md). **Target-specific extension:** [upstream http_tls](upstream_labs/http_tls/LAB.md).

Do not hardcode secrets in shared examples; use supported credentials and protected storage appropriate to the target threat model.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
int rc = tls_credential_add(tag, TLS_CREDENTIAL_CA_CERTIFICATE, ca, ca_len);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 16.09 Network debugging and packet captures.

**Implementation:** [project 30_sensor_capstone](projects/30_sensor_capstone/README.md). **Target-specific extension:** [upstream wifi](upstream_labs/wifi/LAB.md).

Capture packets with timestamps and correlate them with actual device events; protect credentials in captures.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
west build -d build/net -t menuconfig
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 16.10 Clearly separate generic APIs from vendor-specific setup.

**Implementation:** [project 30_sensor_capstone](projects/30_sensor_capstone/README.md). **Target-specific extension:** [upstream wifi](upstream_labs/wifi/LAB.md).

Socket portability does not make radio initialization, blobs, pinctrl or TLS backend identical across boards.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
/* Keep board link setup separate from publish_sample(). */
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## Common mistakes and debugging

Networking callbacks should signal state; long retries belong in a controlled worker/state machine. Check generated .config, devicetree, driver enablement, supported board capabilities and ownership before changing code. The related README and upstream LAB.md describe concrete failure experiments.

**Interview:** Why does a successful socket creation not prove network connectivity?

**Answer:** It only creates a local socket object. Link, address, routing, DNS and remote service availability are separate conditions.

# Module 17: Storage And Persistence

Partition ownership, erase geometry and recovery behavior must be established before persistence code. Save validated configuration and minimize unnecessary writes.

**Prerequisite:** C fundamentals and earlier modules. **Importance:** Intermediate

**Execution/ownership:** Do slow flash operations in allowed thread contexts and keep shared configuration consistent.

**Complete implementation:** projects/27_settings/README.md. See upstream_labs/ for target-specific extensions.

**Reference:** https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/storage/index.rst

## 17.01 Flash erase/write constraints.

**Implementation:** [project 10_nvs](projects/10_nvs/README.md).

Flash programming and erasing have granularity and alignment rules; erased value and write blocks are device properties.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
size_t block = flash_get_write_block_size(flash_dev);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 17.02 Fixed partitions and flash map.

**Implementation:** [project 10_nvs](projects/10_nvs/README.md).

Fixed partitions reserve address ranges; compare offsets/sizes before combining storage and firmware slots.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
#define STORAGE FIXED_PARTITION_ID(storage_partition)
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 17.03 Flash area APIs.

**Implementation:** [project 10_nvs](projects/10_nvs/README.md).

Flash areas restrict operations to a selected partition; offsets inside the area are relative.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
const struct flash_area *area;
int rc = flash_area_open(STORAGE, &area);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 17.04 NVS.

**Implementation:** [project 10_nvs](projects/10_nvs/README.md).

NVS maps IDs to records on erase sectors, using metadata to recover from interrupted writes.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
ssize_t n = nvs_write(&fs, 1, &counter, sizeof(counter));
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 17.05 Settings subsystem and storage backends.

**Implementation:** [project 27_settings](projects/27_settings/README.md).

Settings gives named key/value handlers; persistence depends on an enabled backend such as NVS.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
int rc = settings_save_one("td/period", &period, sizeof(period));
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 17.06 LittleFS and FAT filesystem concepts.

**Implementation:** [project 27_settings](projects/27_settings/README.md). **Target-specific extension:** [upstream littlefs](upstream_labs/littlefs/LAB.md).

LittleFS targets embedded flash needs; FAT is useful for block media/interoperability; neither removes backend requirements.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
struct fs_file_t file;
fs_file_t_init(&file);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 17.07 Mounting, reading, writing, and recovery.

**Implementation:** [project 27_settings](projects/27_settings/README.md). **Target-specific extension:** [upstream littlefs](upstream_labs/littlefs/LAB.md).

Mount first, initialize file objects, check return values and close objects on every path.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
int rc = fs_open(&file, "/lfs/config", FS_O_CREATE | FS_O_WRITE);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 17.08 Flash endurance and write throttling.

**Implementation:** [project 27_settings](projects/27_settings/README.md).

Throttle writes and persist meaningful changes; frequent repeated writes waste flash endurance.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
if (new_period != saved_period) { persist_pending = true; }
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 17.09 Power-loss behavior and data integrity.

**Implementation:** [project 27_settings](projects/27_settings/README.md).

Power-loss testing should cut power at controlled points and verify recoverability, not just a normal software reset.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
/* Commit a versioned record; check validity after reboot. */
struct config_record { uint32_t version; uint32_t crc; };
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 17.10 Persistent application and Bluetooth configuration.

**Implementation:** [project 27_settings](projects/27_settings/README.md).

Keep application configuration and Bluetooth keys in a coherent settings setup; validate missing/invalid records.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
settings_subsys_init();
settings_load();
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## Common mistakes and debugging

Do slow flash operations in allowed thread contexts and keep shared configuration consistent. Check generated .config, devicetree, driver enablement, supported board capabilities and ownership before changing code. The related README and upstream LAB.md describe concrete failure experiments.

**Interview:** Does a successful normal reset test prove power-loss safety?

**Answer:** No. Power must be interrupted during relevant write/erase/metadata stages and records validated after restart.

# Module 18: Mcuboot, Sysbuild, And Firmware Updates

A secure update combines transport, staging, image verification, boot selection and health acceptance. MCUboot alone does not implement an end-to-end delivery service.

**Prerequisite:** C fundamentals and earlier modules. **Importance:** Advanced

**Execution/ownership:** Confirm from application thread context only after checking required health criteria.

**Complete implementation:** projects/11_mcuboot/README.md. See upstream_labs/ for target-specific extensions.

**Reference:** https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/build/sysbuild/index.rst

## 18.01 Bootloader/application separation.

**Implementation:** [project 11_mcuboot](projects/11_mcuboot/README.md).

MCUboot chooses and verifies an application; it is a separate firmware image, not a library replacing main.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
SB_CONFIG_BOOTLOADER_MCUBOOT=y
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 18.02 Sysbuild and multiple images.

**Implementation:** [project 11_mcuboot](projects/11_mcuboot/README.md).

Sysbuild orchestrates image dependencies and per-image configuration with distinct output directories.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
west build --sysbuild -b nrf52840dk/nrf52840 projects/11_mcuboot -d build/booted
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 18.03 Image headers, slots, trailers, and partition requirements.

**Implementation:** [project 11_mcuboot](projects/11_mcuboot/README.md).

Headers/trailers and slot alignment depend on the chosen boot strategy; do not invent slot sizes.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
cat build/booted/domains.yaml
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 18.04 Signing versus encryption.

**Implementation:** [project 11_mcuboot](projects/11_mcuboot/README.md).

Signing authenticates an image; encryption hides contents; the mechanisms solve different requirements.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
# Inspect the generated signed image; keep private keys out of the archive.
ls build/booted/*/zephyr/zephyr.signed.bin
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 18.05 Development and production key handling.

**Implementation:** [project 11_mcuboot](projects/11_mcuboot/README.md).

Development keys are reproducible test assets; production private keys need controlled access and lifecycle management.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
/* Never embed a production signing private key in application source. */
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 18.06 Supported upgrade strategies and their tradeoffs.

**Implementation:** [project 11_mcuboot](projects/11_mcuboot/README.md).

Swap, overwrite and direct-XIP strategies have different slot/trailer/rollback requirements; select one supported layout.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
west build -d build/booted -t menuconfig
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 18.07 Test, confirm, permanent upgrade, and rollback.

**Implementation:** [project 11_mcuboot](projects/11_mcuboot/README.md).

Test boots can roll back unless confirmed; permanent requests and confirmation have different timing and purpose.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
int rc = boot_write_img_confirmed();
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 18.08 Application health checks.

**Implementation:** [project 11_mcuboot](projects/11_mcuboot/README.md).

Confirm only after meaningful self-tests; sleeping for three seconds is not a health check.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
if (sensor_ok && storage_ok) { boot_write_img_confirmed(); }
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 18.09 mcumgr and SMP transport.

**Implementation:** [project 11_mcuboot](projects/11_mcuboot/README.md). **Target-specific extension:** [upstream smp_update](upstream_labs/smp_update/LAB.md).

mcumgr is a management protocol layer; SMP transport and image management must be built and reachable.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
west build --sysbuild -b nrf52840dk/nrf52840 "$ZEPHYR_BASE/samples/subsys/mgmt/mcumgr/smp_svr"
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 18.10 Serial/BLE update paths using supported configurations.

**Implementation:** [project 11_mcuboot](projects/11_mcuboot/README.md). **Target-specific extension:** [upstream smp_update](upstream_labs/smp_update/LAB.md).

Select UART or BLE transport in the pinned SMP sample and preserve its required configuration fragments.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
# Inspect the sample's sample.yaml and README.rst before selecting CONF_FILE.
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 18.11 Version handling and anti-rollback distinctions.

**Implementation:** [project 11_mcuboot](projects/11_mcuboot/README.md).

An application version label is not anti-rollback; anti-rollback needs a trusted policy and protected monotonic state when required.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
/* Record image version and trusted security-counter policy separately. */
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 18.12 Interrupted-update experiments.

**Implementation:** [project 11_mcuboot](projects/11_mcuboot/README.md). **Target-specific extension:** [upstream smp_update](upstream_labs/smp_update/LAB.md).

Interrupt an actual update and inspect bootloader recovery evidence; use controlled lab hardware and recoverable flashing access.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
/* Test points: upload, trailer update, first boot, pre-confirmation. */
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 18.13 Distinguish application update, bootloader update, factory flashing, and OTA transport.

**Implementation:** [project 11_mcuboot](projects/11_mcuboot/README.md).

Factory flash bypasses normal delivery; application update, bootloader update and OTA must have separate procedures.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
/* Transport -> staging -> verification -> boot -> health -> confirmation. */
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## Common mistakes and debugging

Confirm from application thread context only after checking required health criteria. Check generated .config, devicetree, driver enablement, supported board capabilities and ownership before changing code. The related README and upstream LAB.md describe concrete failure experiments.

**Interview:** Why did a test image disappear after the second reset?

**Answer:** If it was not confirmed, the selected boot strategy may roll it back. Inspect the image state and actual MCUboot logs.

# Module 19: Power Management

Power is a measured system property. Idle policy, peripherals, wake sources, debug interfaces and board circuitry all affect the result.

**Prerequisite:** C fundamentals and earlier modules. **Importance:** Advanced

**Execution/ownership:** Runtime PM reference counts must be balanced; suspend/resume must obey driver support.

**Complete implementation:** projects/28_power_baseline/README.md. See upstream_labs/ for target-specific extensions.

**Reference:** https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/pm/index.rst

## 19.01 CPU idle and system power states.

**Implementation:** [project 28_power_baseline](projects/28_power_baseline/README.md). **Target-specific extension:** [upstream device_pm](upstream_labs/device_pm/LAB.md).

Idle can select supported power states; entering them depends on policy, enabled devices and wake constraints.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
k_sleep(K_SECONDS(1)); /* Lets the idle thread run. */
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 19.02 Device power management.

**Implementation:** [project 28_power_baseline](projects/28_power_baseline/README.md). **Target-specific extension:** [upstream device_pm](upstream_labs/device_pm/LAB.md).

System PM concerns the CPU/system state; device PM suspends/resumes specific peripherals.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
CONFIG_PM=y
CONFIG_PM_DEVICE=y
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 19.03 Runtime device power management.

**Implementation:** [project 28_power_baseline](projects/28_power_baseline/README.md). **Target-specific extension:** [upstream device_pm](upstream_labs/device_pm/LAB.md).

Runtime PM balances usage references; every successful get needs a matching put.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
int rc = pm_device_runtime_get(dev);
/* Use dev only on success; then pm_device_runtime_put(dev). */
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 19.04 Wake sources and constraints.

**Implementation:** [project 28_power_baseline](projects/28_power_baseline/README.md). **Target-specific extension:** [upstream device_pm](upstream_labs/device_pm/LAB.md).

A wake source must remain powered/routed through the selected sleep state; a configured GPIO IRQ may be insufficient.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
/* Board-specific: verify wake-capable pin and power-state table. */
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 19.05 Tickless operation.

**Implementation:** [project 28_power_baseline](projects/28_power_baseline/README.md). **Target-specific extension:** [upstream device_pm](upstream_labs/device_pm/LAB.md).

Tickless operation reduces periodic tick wakeups but does not guarantee low current if peripherals remain active.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
CONFIG_TICKLESS_KERNEL=y
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 19.06 Peripheral shutdown and resume.

**Implementation:** [project 28_power_baseline](projects/28_power_baseline/README.md). **Target-specific extension:** [upstream device_pm](upstream_labs/device_pm/LAB.md).

Suspend/resume must preserve or restore state and reject unsupported actions safely.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
int rc = pm_device_action_run(dev, PM_DEVICE_ACTION_SUSPEND);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 19.07 Measuring current on hardware.

**Implementation:** [project 28_power_baseline](projects/28_power_baseline/README.md).

Measure the actual board supply current over active/sleep duty cycles using suitable equipment.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
/* Log timestamps separately; collect current waveform with the instrument. */
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 19.08 Debugger impact on power measurements.

**Implementation:** [project 28_power_baseline](projects/28_power_baseline/README.md).

Debug probes, USB bridges and logging can prevent sleep or dominate board current; isolate these effects experimentally.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
CONFIG_LOG=n
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 19.09 Low-power sensor node design.

**Implementation:** [project 28_power_baseline](projects/28_power_baseline/README.md).

A low-power node samples briefly, batches processing/transmission and sleeps with a documented wake strategy.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
sample_once();
k_sleep(K_SECONDS(10));
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## Common mistakes and debugging

Runtime PM reference counts must be balanced; suspend/resume must obey driver support. Check generated .config, devicetree, driver enablement, supported board capabilities and ownership before changing code. The related README and upstream LAB.md describe concrete failure experiments.

**Interview:** Does CONFIG_PM=y guarantee low current?

**Answer:** No. It enables a framework; actual state selection, active devices, wake constraints and board current paths still matter.

# Module 20: Debugging And Observability

Collect the first failure with matching ELF, configuration and stimulus. Logging, assertions, tracing and debugger attachment all influence timing.

**Prerequisite:** C fundamentals and earlier modules. **Importance:** Intermediate

**Execution/ownership:** Do not add blocking output in ISR/spinlocked sections; preserve fatal evidence before recovery.

**Complete implementation:** projects/13_debug/README.md. See upstream_labs/ for target-specific extensions.

**Reference:** https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/debug/index.rst

## 20.01 printk versus logging.

**Implementation:** [project 13_debug](projects/13_debug/README.md).

printk is a simple output facility; logging adds module levels, backends and buffering choices.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
LOG_MODULE_REGISTER(td, LOG_LEVEL_INF);
LOG_INF("sample=%d", value);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 20.02 Log levels, modules, backends, and deferred logging.

**Implementation:** [project 13_debug](projects/13_debug/README.md).

Deferred logging moves formatting/transport work, but buffers can fill and timing behavior changes.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
CONFIG_LOG=y
CONFIG_LOG_MODE_DEFERRED=y
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 20.03 Assertions and fatal errors.

**Implementation:** [project 13_debug](projects/13_debug/README.md).

Assertions catch violated assumptions and enter fatal handling; production failure policy must be defined.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
__ASSERT(value >= 0, "invalid value");
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 20.04 GDB, debug runners, and hardware probes.

**Implementation:** [project 13_debug](projects/13_debug/README.md).

Use the board runner and exact ELF; a probe connection alone does not prove the flashed image matches the source.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
west debug -d build/app
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 20.05 Breakpoints, watchpoints, and stepping.

**Implementation:** [project 13_debug](projects/13_debug/README.md).

Watchpoints catch accesses with limited hardware resources; optimization can remove source-level variables.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
# GDB
break main
watch shared_count
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 20.06 Thread-aware debugging.

**Implementation:** [project 13_debug](projects/13_debug/README.md).

Thread-aware views depend on debugger/RTOS integration; inspect stacks and blocked objects to explain scheduling.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
# GDB with supported Zephyr awareness
info threads
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 20.07 Stack analysis and thread analyzer.

**Implementation:** [project 13_debug](projects/13_debug/README.md).

Stack diagnostics measure configured/observed usage, not every future path; include worst-case interrupts and logging.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
int rc = k_thread_stack_space_get(tid, &unused);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 20.08 Cortex-M fault registers and exception frames.

**Implementation:** [project 13_debug](projects/13_debug/README.md).

Cortex-M CFSR/HFSR and the stacked PC help distinguish fault classes; unavailable or invalid addresses must be interpreted carefully.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
# GDB, Cortex-M only
x/wx 0xE000ED28
x/wx 0xE000ED2C
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 20.09 Core dumps where supported.

**Implementation:** [project 13_debug](projects/13_debug/README.md).

Core dumps require a supported backend and enough storage/transport; collect matching ELF and configuration.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
CONFIG_DEBUG_COREDUMP=y
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 20.10 Tracing and timing instrumentation.

**Implementation:** [project 13_debug](projects/13_debug/README.md).

Tracing captures event order/latency with overhead; timestamp sources and buffer loss must be documented.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
uint32_t stamp = k_cycle_get_32();
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 20.11 Debug configuration versus release configuration.

**Implementation:** [project 13_debug](projects/13_debug/README.md).

Debug optimization preserves inspectability better than an aggressive release build but can alter timing and size.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
CONFIG_DEBUG=y
CONFIG_DEBUG_OPTIMIZATIONS=y
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 20.12 Reproducing intermittent failures.

**Implementation:** [project 13_debug](projects/13_debug/README.md).

Reproduction needs seed, configuration, load and actual logs; preserve the first failure rather than repeatedly rerunning silently.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
LOG_ERR("seq=%u state=%d rc=%d", seq, state, rc);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## Common mistakes and debugging

Do not add blocking output in ISR/spinlocked sections; preserve fatal evidence before recovery. Check generated .config, devicetree, driver enablement, supported board capabilities and ownership before changing code. The related README and upstream LAB.md describe concrete failure experiments.

**Interview:** Why can the bug vanish in a debug build?

**Answer:** Optimization, memory layout, instrumentation and timing differ. Use controlled comparisons and lightweight evidence.

# Module 21: Testing And Quality

Tests should check requirements at boundaries and under failure. Host/emulator tests and hardware tests answer different questions and should preserve separate results.

**Prerequisite:** C fundamentals and earlier modules. **Importance:** Essential

**Execution/ownership:** Fakes execute in their test context; target timing and concurrency need additional validation.

**Complete implementation:** projects/12_ztest/README.md. See upstream_labs/ for target-specific extensions.

**Reference:** https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## 21.01 Pure logic separated from hardware dependencies.

**Implementation:** [project 12_ztest](projects/12_ztest/README.md).

Pure functions can be tested without peripherals; adapters isolate hardware-dependent I/O.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
bool alarm_high(int milli_c) { return milli_c >= 30000; }
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 21.02 ztest suites and fixtures.

**Implementation:** [project 12_ztest](projects/12_ztest/README.md).

ztest suites organize cases and setup/teardown fixtures; choose isolation per test or per suite deliberately.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
ZTEST(alarm, threshold) { zassert_true(alarm_high(30000)); }
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 21.03 Assertions, mocks, fakes, and dependency injection.

**Implementation:** [project 12_ztest](projects/12_ztest/README.md).

Fakes provide controlled dependencies and error injection; assert behavior instead of implementation details.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
/* Inject -EIO and verify policy enters DEGRADED. */
int fake_read(void) { return -EIO; }
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 21.04 Twister discovery, testcase.yaml, and platform selection.

**Implementation:** [project 12_ztest](projects/12_ztest/README.md).

Twister reads testcase.yaml/sample.yaml metadata and selects supported platforms and harnesses.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
west twister -T projects/12_ztest -p qemu_cortex_m3 --inline-logs
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 21.05 Emulator tests versus hardware tests.

**Implementation:** [project 12_ztest](projects/12_ztest/README.md).

Emulation tests algorithms and kernel behavior; real hardware is needed for analog, radio, timing and power claims.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
/* A passing emulator test does not validate a physical I2C bus. */
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 21.06 Coverage and its limitations.

**Implementation:** [project 12_ztest](projects/12_ztest/README.md).

Coverage shows exercised code/conditions; it does not prove requirements completeness or absence of races.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
west twister -T projects/12_ztest -p qemu_cortex_m3 --coverage
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 21.07 Static analysis and compiler warnings.

**Implementation:** [project 12_ztest](projects/12_ztest/README.md).

Warnings and static analysis catch classes of defects but need triage and target-aware configuration.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
target_compile_options(app PRIVATE -Wall -Wextra)
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 21.08 Sanitizers where supported.

**Implementation:** [project 12_ztest](projects/12_ztest/README.md).

Sanitizers are target/toolchain-dependent; do not enable host-only instrumentation blindly on an MCU.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
/* Select a supported native test platform for sanitizer experiments. */
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 21.09 CI build matrices.

**Implementation:** [project 12_ztest](projects/12_ztest/README.md).

A CI matrix compiles supported board/configuration combinations and saves logs/artifacts for failures.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
# Matrix example: qemu_cortex_m3 and native_sim/native/64.
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 21.10 Hardware-in-the-loop testing.

**Implementation:** [project 12_ztest](projects/12_ztest/README.md).

HIL controls real stimuli, power and observations; account for fixture errors separately from DUT failures.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
/* Fixture action: disconnect sensor; DUT must report invalid sample. */
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 21.11 Failure injection and regression tests.

**Implementation:** [project 12_ztest](projects/12_ztest/README.md).

Regression tests reproduce a known defect and fail before its fix; test timeouts and resource exhaustion too.

**Example class B:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
zassert_false(alarm_high(29999));
zassert_true(alarm_high(30000));
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## Common mistakes and debugging

Fakes execute in their test context; target timing and concurrency need additional validation. Check generated .config, devicetree, driver enablement, supported board capabilities and ownership before changing code. The related README and upstream LAB.md describe concrete failure experiments.

**Interview:** Does 100% code coverage prove correctness?

**Answer:** No. It does not prove all requirements, interleavings, invalid inputs or hardware behaviors were exercised.

# Module 22: Board Porting And Modules

Board ports expose real hardware; modules package reusable code. Pin both and bring up one layer at a time before submitting focused changes upstream.

**Prerequisite:** C fundamentals and earlier modules. **Importance:** Advanced

**Execution/ownership:** Keep board wiring out of generic modules and avoid application global state inside reusable APIs.

**Complete implementation:** projects/24_virtual_driver/README.md. See upstream_labs/ for target-specific extensions.

**Reference:** https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/hardware/porting/board_porting.rst

## 22.01 Board, SoC, and architecture responsibilities.

**Implementation:** [project 24_virtual_driver](projects/24_virtual_driver/README.md).

Architecture implements CPU conventions; SoC describes silicon integration; board supplies actual wiring and external components.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
west boards | rg 'stm32f4_disco|frdm_rw612'
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 22.02 Board directory structure for the selected release.

**Implementation:** [project 24_virtual_driver](projects/24_virtual_driver/README.md).

Board layout follows the selected Zephyr release; use a neighboring board with the same SoC as a reference.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
ls "$ZEPHYR_BASE/boards/nxp/frdm_rw612"
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 22.03 Board metadata, DTS, defconfig, and runners.

**Implementation:** [project 24_virtual_driver](projects/24_virtual_driver/README.md).

Board metadata identifies targets; DTS describes hardware; defconfig enables board defaults; runners flash/debug.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
cat "$ZEPHYR_BASE/boards/nxp/frdm_rw612/board.yml"
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 22.04 Clock, pinctrl, console, and memory configuration.

**Implementation:** [project 24_virtual_driver](projects/24_virtual_driver/README.md).

Validate clocks and memory before peripherals; a wrong console pin can hide an otherwise running system.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
# Inspect chosen console and pinctrl in the final zephyr.dts.
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 22.05 Bringing up a new board incrementally.

**Implementation:** [project 24_virtual_driver](projects/24_virtual_driver/README.md).

Bring up reset, clock, console and LED before complex storage/radio features; add one verified step at a time.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
west build -b NEW_BOARD "$ZEPHYR_BASE/samples/hello_world"
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 22.06 Out-of-tree modules and module.yml.

**Implementation:** [project 24_virtual_driver](projects/24_virtual_driver/README.md).

A module descriptor connects external code to CMake/Kconfig and can provide DTS/board roots.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
build:
  cmake: .
  kconfig: Kconfig
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 22.07 west manifest integration.

**Implementation:** [project 24_virtual_driver](projects/24_virtual_driver/README.md).

The manifest pins a module revision; local overrides should be explicit and reproducible.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
west manifest --freeze > manifest-lock.yml
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 22.08 Reusable libraries and subsystem integration.

**Implementation:** [project 24_virtual_driver](projects/24_virtual_driver/README.md).

Use stable internal interfaces and tests so shared modules do not depend on one application's globals.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
target_sources(app PRIVATE src/policy.c)
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 22.09 Upstream contribution workflow and review expectations.

**Implementation:** [project 24_virtual_driver](projects/24_virtual_driver/README.md).

Upstream contributions need issue context, focused patches, tests and compliance checks according to current project guidance.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
git diff --check
git format-patch -1
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## Common mistakes and debugging

Keep board wiring out of generic modules and avoid application global state inside reusable APIs. Check generated .config, devicetree, driver enablement, supported board capabilities and ownership before changing code. The related README and upstream LAB.md describe concrete failure experiments.

**Interview:** Should a new board duplicate an existing SoC implementation?

**Answer:** Usually reuse the SoC support and describe board wiring/defaults. Add SoC work only for missing silicon support.

# Module 23: Advanced And Optional Integrations

Advanced features have strict target/module assumptions. Document exact supported hardware and separate an experiment from a completed product integration.

**Prerequisite:** C fundamentals and earlier modules. **Importance:** Optional

**Execution/ownership:** FFI/shared memory/security boundaries require explicit ownership, coherency and access contracts.

**Complete implementation:** projects/16_rust/README.md. See upstream_labs/ for target-specific extensions.

**Reference:** https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/languages/rust/index.rst

## 23.01 SMP and multicore execution where supported.

**Implementation:** [project 32_spinlock](projects/32_spinlock/README.md).

SMP allows simultaneous execution, so local interrupt masking cannot protect shared state from another CPU.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
k_spinlock_key_t key = k_spin_lock(&lock);
/* Short shared-state update. */
k_spin_unlock(&lock, key);
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 23.02 IPC, shared-memory transport, and OpenAMP concepts.

**Implementation:** [project 16_rust](projects/16_rust/README.md). **Target-specific extension:** [upstream ipc](upstream_labs/ipc/LAB.md).

IPC/OpenAMP add cross-core transport and lifecycle requirements; memory cache ownership and signaling must be specified.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
struct ipc_service_cb callbacks = { .bound = endpoint_bound, .received = received };
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 23.03 TrustZone/TF-M boundaries on supported targets.

**Implementation:** [project 16_rust](projects/16_rust/README.md). **Target-specific extension:** [upstream tfm](upstream_labs/tfm/LAB.md).

TrustZone isolates secure/nonsecure worlds; TF-M provides secure services on supported layouts and targets.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
/* Build a supported TF-M PSA sample before custom secure partition work. */
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 23.04 Rust integration and C FFI contracts.

**Implementation:** [project 16_rust](projects/16_rust/README.md).

Enable the pinned optional Rust module and follow its supported platforms; safe wrappers must uphold all C FFI contracts.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
west config manifest.project-filter +zephyr-lang-rust
west update zephyr-lang-rust
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 23.05 Edge AI acquisition, windowing, features, inference, and evaluation.

**Implementation:** [project 14_edge_pipeline](projects/14_edge_pipeline/README.md).

A real inference pipeline needs a trained model, preprocessing agreement and held-out evaluation; rule-based demos are not trained AI.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
struct features { int32_t mean_square; };
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 23.06 AI-assisted coding, review, and test generation with actual evidence.

**Implementation:** [project 15_ai_review](projects/15_ai_review/README.md).

AI can propose code and tests; engineers must review requirements and run actual checks before accepting results.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
/* Prompt: report actual build/test commands and failures; do not infer success. */
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 23.07 Clearly identify external modules, experimental APIs, unsupported hardware, and version-dependent features.

**Implementation:** [project 16_rust](projects/16_rust/README.md).

Record external module revisions, unsupported APIs and integration status so an example is not mistaken for a validated product.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
west list -f '{name} {revision}' > revisions.txt
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## Common mistakes and debugging

FFI/shared memory/security boundaries require explicit ownership, coherency and access contracts. Check generated .config, devicetree, driver enablement, supported board capabilities and ownership before changing code. The related README and upstream LAB.md describe concrete failure experiments.

**Interview:** Does a safe language automatically make C FFI safe?

**Answer:** No. Unsafe boundaries must uphold pointer validity, lifetimes, alignment, aliasing and concurrency invariants.

# Module 24: Capstone Projects

Capstones combine previously validated components through explicit state and ownership contracts. Add features incrementally and retain failure-injection evidence.

**Prerequisite:** C fundamentals and earlier modules. **Importance:** Advanced

**Execution/ownership:** Health and recovery decisions belong to defined owners; callbacks do bounded work.

**Complete implementation:** projects/30_sensor_capstone/README.md. See upstream_labs/ for target-specific extensions.

**Reference:** https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/index.rst

## 24.01 Multi-threaded sensor node with queues and zbus.

**Implementation:** [project 30_sensor_capstone](projects/30_sensor_capstone/README.md).

Separate acquisition, policy and transport; queues preserve records while zbus publishes shared state to multiple consumers.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
struct sample { uint32_t seq; int32_t milli_c; bool valid; };
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 24.02 BLE sensor device with persistent configuration.

**Implementation:** [project 09_ble](projects/09_ble/README.md).

Expose selected sensor values over GATT and persist configuration through a tested settings backend.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
settings_save_one("td/threshold", &threshold, sizeof(threshold));
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 24.03 Two-board BLE command/response system.

**Implementation:** [project 30_sensor_capstone](projects/30_sensor_capstone/README.md). **Target-specific extension:** [upstream bluetooth_central](upstream_labs/bluetooth_central/LAB.md).

A two-board protocol needs command IDs, completion ACKs, retries and duplicate suppression across reconnection.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
struct ack { uint32_t seq; int32_t result; };
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 24.04 MCUboot update with test, confirmation, and rollback.

**Implementation:** [project 11_mcuboot](projects/11_mcuboot/README.md).

Stage a signed update through a real transport, test boot, confirm after health checks and prove rollback separately.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
if (self_test_passed) { boot_write_img_confirmed(); }
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 24.05 Low-power sensor node with measured current.

**Implementation:** [project 28_power_baseline](projects/28_power_baseline/README.md).

Choose a wake schedule, measure current and compute average consumption from the captured duty cycle.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
/* Iavg = sum(current_i * duration_i) / total_duration. */
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 24.06 Custom driver with devicetree binding and ztest coverage.

**Implementation:** [project 24_virtual_driver](projects/24_virtual_driver/README.md).

A custom driver should have binding/schema, instance generation and behavioral tests with at least two configurations.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
DT_INST_FOREACH_STATUS_OKAY(TD_DEFINE)
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 24.07 Connected sensor with MQTT and recovery behavior.

**Implementation:** [project 30_sensor_capstone](projects/30_sensor_capstone/README.md). **Target-specific extension:** [upstream mqtt](upstream_labs/mqtt/LAB.md).

MQTT reconnect is a state machine; define queue/drop policy while offline and validate broker recovery.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
enum link_state { OFFLINE, CONNECTING, ONLINE, BACKOFF };
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## 24.08 Integrated project combining sensor, button, BLE, persistence, watchdog, diagnostics, and secure update.

**Implementation:** [project 30_sensor_capstone](projects/30_sensor_capstone/README.md).

Integrate features incrementally and define health ownership; watchdog feeding must depend on progress of critical components.

**Example class D:** fragment or concept. Supply surrounding declarations from the related project; not independently compiled.

```
if (sensor_progress && transport_progress) { wdt_feed(wdt_dev, channel); }
```

**Observe:** trace the stated API/configuration effect in the related project. Compare actual output and return values with its README; never treat this snippet as an executed result.

**Exercise:** change one relevant input, timeout, configuration or failure condition; explain the resulting behavior using the contract above. Save source/configuration diff and actual evidence.

## Common mistakes and debugging

Health and recovery decisions belong to defined owners; callbacks do bounded work. Check generated .config, devicetree, driver enablement, supported board capabilities and ownership before changing code. The related README and upstream LAB.md describe concrete failure experiments.

**Interview:** When should the watchdog be fed?

**Answer:** After observing progress of critical components, not merely because a high-priority timer callback is still firing.
