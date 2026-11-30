# TechDhaba Zephyr RTOS — Day 2 Masterclass

## Kconfig, Devicetree, Bindings, and a Complete LED Lab

**Presenter:** Prashant Soni  
**Audience:** Embedded C developers and engineers moving from Linux or bare-metal development to Zephyr  
**Duration:** Six hours of teaching and exercises, excluding breaks  
**Source:** Day 2 of the supplied `Zephyr Training TOC_17_11_26.docx`, expanded from our discussion. Earlier MPU and CMake questions appear in appendices.  
**Version scope:** Modern Zephyr 4.x concepts. Board targets, paths, and available symbols can differ between releases. Use the documentation shipped with your checkout when a detail differs.  
**Lab status:** Teaching examples prepared for use in an existing Zephyr workspace. They have not been compiled or flashed on hardware in this session.

---

## Contents

1. Outcomes and teaching schedule
2. CMake, Kconfig, and Devicetree responsibilities
3. Kconfig definitions and configuration values
4. Defaults, dependencies, select, and imply
5. Configuration fragments and precedence
6. Interactive configuration and generated files
7. Devicetree nodes, properties, and references
8. Includes, overlays, aliases, and chosen nodes
9. Devicetree processing and C macros
10. Complete configurable LED project
11. Overlay exercise: choose another LED
12. Custom YAML binding exercise
13. Compatible strings, bindings, and drivers
14. Debugging by build layer
15. Exercises, expected results, and assessment
16. Appendix A: MPU and memory protection
17. Appendix B: CMake PRIVATE, PUBLIC, and INTERFACE
18. Official references

---

## 1. Outcomes and teaching schedule

By the end of Day 2, a learner should be able to:

- Explain which settings belong in CMake, Kconfig, or Devicetree.
- Define an application Kconfig symbol with a type, prompt, default, dependency, and help text.
- Select configuration fragments and inspect the final resolved configuration.
- Interpret Devicetree node syntax and modify a board description using an overlay.
- Use aliases, node labels, chosen nodes, and property-access macros in C.
- Explain the difference between a node identifier and a device pointer.
- Write a custom YAML binding and trigger useful validation failures.
- Build a configurable GPIO LED application and identify the layer responsible for a failure.

| Session | Content | Minutes |
|---|---|---:|
| 1 | Configuration architecture | 30 |
| 2 | Kconfig symbols and fragments | 75 |
| 3 | Devicetree syntax and overlays | 75 |
| 4 | Generated macros and C access | 45 |
| 5 | Complete LED lab | 75 |
| 6 | Bindings, debugging, and assessment | 60 |
| **Total** | **Teaching and exercises** | **360** |

**Prerequisites:** An installed Zephyr workspace, a working toolchain, basic C knowledge, and a board that builds a standard sample. The LED lab requires an enabled `led0` alias connected to a GPIO LED.

## 2. CMake, Kconfig, and Devicetree responsibilities

| System | Main responsibility | LED example |
|---|---|---|
| CMake | Build targets, source files, and build rules | Compile `src/main.c` |
| Kconfig | Software features and configuration values | `CONFIG_GPIO=y` |
| Devicetree | Hardware instances, connections, and hardware configuration | GPIO controller, pin, polarity |
| YAML binding | Define and validate a node's properties | Require a valid `gpios` property |

```cmake
# Compile this source into the app target.
target_sources(app PRIVATE src/main.c)
```

```ini
# Request GPIO software support.
CONFIG_GPIO=y
```

```dts
/* Illustrative hardware connection, not a universal board pin. */
gpios = <&gpiod 12 GPIO_ACTIVE_HIGH>;
```

These inputs cooperate. Devicetree can influence driver configuration availability, and Kconfig can determine which sources CMake includes. Do not assume the systems are independent processing islands.

```mermaid
flowchart TD
    K["Kconfig definitions and configuration fragments"] --> S["Resolved software configuration"]
    D["Board description and overlays"] --> H["Resolved hardware description"]
    Y["YAML bindings"] --> H
    S --> C["CMake source selection and compilation"]
    H --> C
    C --> F["Firmware image"]
```

**Example decision:** To blink faster, change an application configuration value. To use another physical LED, change its Devicetree selection. To compile a new source file, change CMake.

## 3. Kconfig definitions and configuration values

Kconfig is a language for defining configuration symbols. A `Kconfig` file defines the available choices. A `.conf` file requests values for those choices.

| File | Meaning |
|---|---|
| `Kconfig` | Option definitions and relationships |
| `prj.conf` | Normal application configuration requests |
| `debug.conf` | Optional extra application fragment |
| `build/zephyr/.config` | Final resolved configuration |
| `build/zephyr/include/generated/zephyr/autoconf.h` | Generated definitions used by compilation |

### 3.1 Symbol types

```kconfig
config TD_ENABLE_LED
    bool "Enable the training LED"
    default y

config TD_BLINK_PERIOD_MS
    int "LED toggle interval in milliseconds"
    range 100 5000
    default 500

config TD_DEVICE_NAME
    string "Training device name"
    default "TechDhaba"

config TD_REGISTER_MASK
    hex "Example register mask"
    default 0xFF
```

Corresponding assignments:

```ini
CONFIG_TD_ENABLE_LED=y
CONFIG_TD_BLINK_PERIOD_MS=1000
CONFIG_TD_DEVICE_NAME="TechDhaba-Lab"
CONFIG_TD_REGISTER_MASK=0x0F
```

Use `TD_ENABLE_LED` in the definition. Use `CONFIG_TD_ENABLE_LED` in configuration assignments and C code. Avoid spaces around `=` in `.conf` assignments.

### 3.2 Boolean handling in C

```c
#if defined(CONFIG_TD_ENABLE_LED)
/* Compile this section when the feature is enabled. */
#endif
```

For an ordinary boolean value in C, Zephyr also provides:

```c
#include <zephyr/sys/util.h>

if (IS_ENABLED(CONFIG_TD_ENABLE_LED)) {
    /* A constant condition derived from the configuration. */
}
```

Preprocessor exclusion is appropriate when the enclosed declarations would otherwise reference unavailable hardware or undefined configuration macros. An ordinary `if` does not remove the need for its C syntax and identifiers to be valid during compilation.

### 3.3 Visible and hidden symbols

```kconfig
config TD_ENABLE_LED
    bool "Enable LED"
```

A prompt makes this symbol visible in configuration interfaces, subject to dependencies.

```kconfig
config TD_INTERNAL_HELPER
    bool
    default y
```

This symbol has no prompt. Its value comes from Kconfig relationships and defaults rather than normal direct user selection.

## 4. Defaults, dependencies, select, and imply

### 4.1 Defaults

```kconfig
config TD_BLINK_PERIOD_MS
    int "Toggle interval"
    default 500
```

A default supplies a fallback. A valid explicit application assignment can request another value:

```ini
CONFIG_TD_BLINK_PERIOD_MS=1000
```

When multiple default statements apply, the first applicable default wins. Do not confuse default selection with repeated explicit assignments in configuration fragments.

### 4.2 Dependencies

```kconfig
config TD_ENABLE_LED
    bool "Enable LED"
    depends on GPIO
    default y
```

The LED feature requires GPIO support. This request is inconsistent:

```ini
CONFIG_GPIO=n
CONFIG_TD_ENABLE_LED=y
```

The assignment cannot bypass the dependency. Expect a warning and possibly a stopped build. Inspect the warning and the final `.config`; do not repeatedly force the same assignment.

### 4.3 Dependency operators

```kconfig
config TD_SENSOR_APP
    bool "Sensor application"
    depends on I2C && SENSOR
```

Common operators are `&&` for AND, `||` for OR, and `!` for NOT. A dependency names the prerequisite but does not automatically enable it.

### 4.4 Relationship keywords

| Keyword | Behavior | Guidance |
|---|---|---|
| `depends on B` | Restricts whether A can be enabled | Use for prerequisites |
| `select B` | Forces B when A is enabled, potentially bypassing B's dependencies | Reserve for carefully controlled internal symbols |
| `imply B` | Suggests B more weakly than select | Allows the implied feature to remain disabled when appropriate |

Using `select` to hide a dependency problem can create an inconsistent configuration. First understand the dependency graph.

## 5. Configuration fragments and precedence

For a normal application, Zephyr combines board configuration and application configuration. `prj.conf` is the normal application fragment.

| Build variable | Purpose |
|---|---|
| `CONF_FILE` | Choose the main application configuration file or files |
| `EXTRA_CONF_FILE` | Add extra configuration fragments |

Run these examples from the application directory. Replace `YOUR_BOARD` with the board target used by your checkout.

```bash
# Use normal application configuration.
west build -p always -b YOUR_BOARD .
```

```bash
# Choose a different main application configuration.
west build -p always -b YOUR_BOARD . -- -DCONF_FILE=release.conf
```

```bash
# Add a debug fragment to the normal configuration.
west build -p always -b YOUR_BOARD . -- -DEXTRA_CONF_FILE=debug.conf
```

```bash
# Explicitly select several main fragments in order.
west build -p always -b YOUR_BOARD . -- -DCONF_FILE="prj.conf;debug.conf"
```

A later explicit assignment normally supplies the requested value when fragments repeat an assignment. Dependencies, symbol visibility, defaults, and other Kconfig rules still determine the final result. Board/SoC fragments and cached build configuration can also affect what gets loaded.

**The final `.config` is authoritative for the build.** A universal rule such as "the last text file always wins" is incomplete.

```bash
rg 'CONFIG_GPIO|CONFIG_TD_' build/zephyr/.config
```

When changing board targets or investigating configuration selection, use a pristine build. `-p always` removes stale build state and reconfigures the application.

## 6. Interactive configuration and generated files

After configuring an application:

```bash
west build -t menuconfig
```

Search with `/` and inspect a symbol's current value, dependencies, definition location, and reverse dependencies.

Save durable application choices in source-controlled `.conf` files. Changes retained only in the build directory can disappear after a pristine build.

Do not edit `.config`, `autoconf.h`, or generated Devicetree headers as the permanent fix. Find the source input responsible for the result.

**Exercise:** Set the interval to 1000 in `prj.conf` and 200 in `debug.conf`. Build with `EXTRA_CONF_FILE=debug.conf`. Verify 200 in `.config`.

## 7. Devicetree nodes, properties, and references

Devicetree represents hardware as nodes in a hierarchy. Properties describe addresses, interrupts, connections, configuration values, and status.

The following UART node illustrates syntax only. It is not a complete real-board UART definition:

```dts
uart0: serial@40000000 {
    compatible = "example,uart";
    reg = <0x40000000 0x1000>;
    current-speed = <115200>;
    status = "okay";
};
```

| Element | Meaning |
|---|---|
| `uart0:` | Node label |
| `serial` | Node name |
| `@40000000` | Unit address |
| `compatible` | Hardware programming model and binding matching information |
| `reg` | Address and size values interpreted through the parent cell format |
| `current-speed` | Configured UART speed |
| `status` | Availability of the hardware node |

A node label is distinct from a property named `label`.

### 7.1 Property syntax

```dts
training-node {
    description = "Training example"; /* String */
    interval-ms = <500>;              /* Integer cell */
    example-values = <10 20 30>;      /* Cell array */
    feature-present;                 /* Boolean presence */
};
```

### 7.2 References and GPIO specifiers

```dts
controller = <&gpioa>;
gpios = <&gpioa 5 GPIO_ACTIVE_HIGH>;
```

`&gpioa` references a labelled node. In the GPIO example, the controller's binding defines the remaining cells, commonly a pin number and flags. The GPIO flags come from a Devicetree header:

```dts
#include <zephyr/dt-bindings/gpio/gpio.h>
```

Use the real board schematic and pin definitions. A valid Devicetree description can still name the wrong physical connection.

## 8. Includes, overlays, aliases, and chosen nodes

| Input | Role |
|---|---|
| SoC `.dtsi` | Reusable controller and SoC definitions |
| Board `.dts` | Board hardware description |
| Application `.overlay` | Additions and overrides for this application |
| YAML binding | Property definitions and validation |

An overlay modifies an existing labelled controller:

```dts
/* Requires this controller label to exist in the selected board. */
&i2c1 {
    status = "okay";
    clock-frequency = <100000>;
};
```

Real boards may also need pin control, clocks, connected devices, and driver configuration. `status = "okay"` alone does not guarantee a ready device.

### 8.1 Aliases

```dts
/ {
    aliases {
        training-led = &board_led;
    };
};
```

The referenced label must exist. C uses the normalized alias token:

```c
#define LED_NODE DT_ALIAS(training_led)
```

Aliases give applications a role name that can stay consistent across boards.

### 8.2 Chosen nodes

```dts
/ {
    chosen {
        zephyr,console = &uart0;
    };
};
```

```c
#define CONSOLE_NODE DT_CHOSEN(zephyr_console)
```

Chosen entries assign system roles. The spelling normalizes punctuation for C macro tokens.

### 8.3 Explicit overlay selection

```bash
west build -p always -b YOUR_BOARD . -- \
  -DDTC_OVERLAY_FILE=second_led.overlay
```

`DTC_OVERLAY_FILE` selects the overlay file list. `EXTRA_DTC_OVERLAY_FILE` can append additional overlays. Check the configure output to see the actual files loaded, then inspect the final `zephyr.dts`.

## 9. Devicetree processing and C macros

The build processes board sources, includes, overlays, and bindings. It produces:

```text
build/zephyr/zephyr.dts
build/zephyr/include/generated/zephyr/devicetree_generated.h
```

The resolved DTS shows the merged description. The generated header supplies information used by Zephyr's public macros.

```c
#include <zephyr/devicetree.h>

#define UART_NODE DT_NODELABEL(uart0)
#define UART_SPEED DT_PROP(UART_NODE, current_speed)
```

Use the public header. Do not directly include or edit `devicetree_generated.h`.

| Lookup | Example |
|---|---|
| Node label | `DT_NODELABEL(uart0)` |
| Alias | `DT_ALIAS(training_led)` |
| Chosen role | `DT_CHOSEN(zephyr_console)` |
| Node path | `DT_PATH(soc, serial_40000000)` |
| Property | `DT_PROP(UART_NODE, current_speed)` |

### 9.1 Node identifier versus device pointer

```c
#include <zephyr/device.h>
#include <zephyr/devicetree.h>

#define UART_NODE DT_NODELABEL(uart0)

const struct device *uart = DEVICE_DT_GET(UART_NODE);

/* Perform this check inside executable code before using the device. */
if (!device_is_ready(uart)) {
    /* Do not call the UART API with an unready device. */
}
```

The snippet combines a declaration and an illustrative runtime check; place the `if` inside a function.

`DT_NODELABEL()` supplies a compile-time node identifier. `DEVICE_DT_GET()` references a corresponding device object instantiated by compiled driver code. It does not create the object, initialize hardware, or test readiness.

Some nodes only hold application metadata and have no `struct device`. Read their properties directly instead of assuming that every node supports `DEVICE_DT_GET()`.

## 10. Complete configurable LED project

**Hardware prerequisite:** An enabled board `led0` alias pointing to a GPIO LED.

```text
day2_led/
├── CMakeLists.txt
├── Kconfig
├── prj.conf
├── debug.conf
└── src/
    └── main.c
```

### 10.1 CMakeLists.txt

```cmake
cmake_minimum_required(VERSION 3.20.0)

# Load the Zephyr build system from the installed workspace.
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

# Name this application.
project(techdhaba_day2)

# Compile this application's source into the app target.
target_sources(app PRIVATE src/main.c)
```

### 10.2 Kconfig

```kconfig
mainmenu "TechDhaba Day 2"

# Make standard Zephyr configuration options available.
source "Kconfig.zephyr"

menu "TechDhaba Training Options"

config TD_ENABLE_LED
    bool "Enable LED blinking"
    depends on GPIO
    default y
    help
      Enable the LED demonstration.
      The board must provide an led0 alias for a GPIO LED.

config TD_BLINK_PERIOD_MS
    int "Time between LED toggles in milliseconds"
    depends on TD_ENABLE_LED
    range 100 5000
    default 500
    help
      Delay between successive LED toggles.
      A full on/off cycle takes approximately twice this duration.

endmenu
```

### 10.3 prj.conf

```ini
CONFIG_GPIO=y
CONFIG_PRINTK=y
CONFIG_TD_ENABLE_LED=y
CONFIG_TD_BLINK_PERIOD_MS=1000
```

### 10.4 debug.conf

```ini
CONFIG_TD_BLINK_PERIOD_MS=200
```

### 10.5 src/main.c

```c
#include <zephyr/kernel.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/sys/printk.h>

/* Exclude hardware declarations when the LED feature is disabled. */
#if defined(CONFIG_TD_ENABLE_LED)

/* Identify the node selected by the board's led0 alias. */
#define LED_NODE DT_ALIAS(led0)

/* Fail early with a readable message for an unsupported board setup. */
#if !DT_NODE_HAS_STATUS(LED_NODE, okay)
#error "This application requires an enabled led0 Devicetree alias"
#endif

/* Extract the controller, pin, and polarity flags at compile time. */
static const struct gpio_dt_spec led =
    GPIO_DT_SPEC_GET(LED_NODE, gpios);

#endif

int main(void)
{
    printk("TechDhaba Day 2: configuration lab\n");

#if defined(CONFIG_TD_ENABLE_LED)

    /* Verify initialization of the underlying GPIO controller. */
    if (!gpio_is_ready_dt(&led)) {
        printk("GPIO controller is not ready\n");
        return 0;
    }

    /* Configure a logical inactive output, respecting active-low flags. */
    int ret = gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);

    if (ret < 0) {
        printk("GPIO configuration failed: %d\n", ret);
        return 0;
    }

    printk("Toggle interval: %d ms\n", CONFIG_TD_BLINK_PERIOD_MS);

    while (1) {
        /* Toggle the physical GPIO output. */
        ret = gpio_pin_toggle_dt(&led);

        if (ret < 0) {
            printk("GPIO toggle failed: %d\n", ret);
            return 0;
        }

        /* Suspend this thread between output transitions. */
        k_msleep(CONFIG_TD_BLINK_PERIOD_MS);
    }

#else

    printk("LED feature disabled through Kconfig\n");
    return 0;

#endif
}
```

### 10.6 Build, inspect, flash

```bash
# Run from day2_led. Use your installed board target.
west build -p always -b YOUR_BOARD .
```

```bash
# Check resolved software settings.
rg 'CONFIG_GPIO|CONFIG_TD_' build/zephyr/.config
```

```bash
# Check the resolved LED alias and hardware description.
rg -n -A 12 'aliases|gpio-leds' build/zephyr/zephyr.dts
```

```bash
# Flash through your board's configured runner.
west flash
```

The LED should toggle approximately every 1000 ms. A complete on/off cycle takes approximately 2000 ms, plus small execution/scheduling overhead.

```bash
# Rebuild using the faster interval.
west build -p always -b YOUR_BOARD . -- -DEXTRA_CONF_FILE=debug.conf
west flash
```

Expected configured interval: 200 ms. Console output depends on the selected board's console setup and serial connection.

### 10.7 Disable the feature

Set `CONFIG_TD_ENABLE_LED=n` in `prj.conf` and remove the explicit `CONFIG_TD_BLINK_PERIOD_MS` assignment from that file while its dependency is disabled. Rebuild without `debug.conf`.

Expected result: the application prints that the LED feature is disabled. LED-specific declarations do not compile. Removing the dependent interval assignment avoids an unnecessary Kconfig warning about an inactive option.

## 11. Overlay exercise: choose another LED

Use a board with two GPIO LEDs. Inspect the board source and resolved DTS to find the second LED's actual node label.

Create `second_led.overlay`:

```dts
/ {
    aliases {
        led0 = &actual_second_led_label;
    };
};
```

The placeholder must be replaced with a real node label. The alias `led1` is not automatically the node label.

```bash
west build -p always -b YOUR_BOARD . -- \
  -DDTC_OVERLAY_FILE=second_led.overlay
```

Verify the final `led0` mapping in `zephyr.dts`, flash, and observe the second LED. Application C code still uses `DT_ALIAS(led0)`.

| Desired change | Input to edit |
|---|---|
| Different toggle delay | Kconfig value |
| LED feature off | Kconfig value |
| Another hardware LED | Devicetree overlay |
| Another C implementation file | CMake source list |

## 12. Custom YAML binding exercise

A YAML binding defines the properties of matching Devicetree nodes. It supports validation and generated property metadata. It does not implement hardware operations.

This exercise describes a synthetic training LED assembly. The example prefix `vnd` is for teaching; production hardware should use an appropriate registered vendor prefix.

Add:

```text
day2_led/
├── app.overlay
└── dts/
    └── bindings/
        └── misc/
            └── vnd,training-led.yaml
```

### 12.1 dts/bindings/misc/vnd,training-led.yaml

```yaml
description: Synthetic LED assembly for a Devicetree training exercise

compatible: "vnd,training-led"

include: base.yaml

properties:
  gpios:
    type: phandle-array
    required: true
    description: GPIO connection used to drive the LED

  assembly-name:
    type: string
    required: true
    description: Identifier printed on the training assembly

  led-count:
    type: int
    required: true
    enum:
      - 1
      - 2
    description: Number of LEDs fitted to the assembly
```

The application controls the single connection named by `gpios`; `led-count` demonstrates metadata validation and does not add multi-LED control logic.

### 12.2 app.overlay

**Board-specific:** Replace `gpioa`, pin 5, and polarity with a verified safe LED connection. This fragment is illustrative until adapted to your hardware. Avoid driving pins already used by incompatible peripherals.

```dts
#include <zephyr/dt-bindings/gpio/gpio.h>

/ {
    training_led: training-led {
        compatible = "vnd,training-led";
        status = "okay";
        gpios = <&gpioa 5 GPIO_ACTIVE_HIGH>;
        assembly-name = "TechDhaba-Lab-01";
        led-count = <1>;
    };
};
```

### 12.3 Modify main.c

Replace:

```c
#define LED_NODE DT_ALIAS(led0)
```

with:

```c
#define LED_NODE DT_NODELABEL(training_led)
```

Update the earlier `#error` message to refer to the custom `training_led` node. Inside the enabled LED branch of `main()`, add:

```c
printk("Assembly: %s\n", DT_PROP(LED_NODE, assembly_name));
printk("LED count: %d\n", DT_PROP(LED_NODE, led_count));
```

The existing `GPIO_DT_SPEC_GET()` reads the custom node's GPIO connection. The GPIO controller already has a driver. The custom metadata node does not need its own device object or driver.

Build with explicit overlay selection to avoid cached selection from the previous exercise:

```bash
west build -p always -b YOUR_BOARD . -- -DDTC_OVERLAY_FILE=app.overlay
```

### 12.4 Deliberate validation failures

Change one item at a time, rebuild, read the diagnostic, and restore the valid version.

| Modification | Expected lesson |
|---|---|
| Remove `assembly-name` | Required property missing |
| Set `led-count = "one";` | Type mismatch |
| Set `led-count = <3>;` | Enumeration violation |
| Misspell the compatible value | Intended binding does not match; inspect binding discovery and generated properties |

A mismatched binding can produce a different error later in processing or C compilation. Do not assume every typo produces the same validation-stage diagnostic.

## 13. Compatible strings, bindings, and drivers

| Location | Example | Responsibility |
|---|---|---|
| Devicetree node | `compatible = "vnd,training-led";` | Identify the hardware model |
| YAML binding | `compatible: "vnd,training-led"` | Define properties and validation |
| Driver C | `#define DT_DRV_COMPAT vnd_training_led` | Select instances for driver macros |

A driver typically combines compatible-based instance selection with device-definition macros. CMake/Kconfig must include its implementation in the build.

Matching compatible strings does not automatically compile a driver, create a device object, or guarantee successful initialization. Unlike common Linux workflows, Zephyr commonly resolves these descriptions into compile-time structures rather than discovering and probing a runtime DTB in the same way.

For today's custom LED lab, application code consumes node properties and calls the GPIO API. There is no custom LED driver.

## 14. Debugging by build layer

| Symptom | First checks |
|---|---|
| Symbol stays disabled | Dependency, visibility, definition, final `.config` |
| Undefined Kconfig symbol | Spelling and whether the defining Kconfig file is sourced |
| Overlay has no effect | Configure output, overlay selection, final `zephyr.dts` |
| Devicetree parse failure | Missing semicolon, braces, property syntax, references |
| Binding validation failure | Property type, required fields, compatible match |
| `DT_PROP` expansion failure | Node token, normalized property name, binding |
| Undefined reference to `__device_dts_ord_...` | Compiled driver instantiation for that node |
| Device readiness false | Driver initialization and dependencies |
| GPIO success but no visible blink | Wiring, physical pin, polarity, pin conflicts |

### 14.1 Inspection commands

```bash
rg 'CONFIG_TD_|CONFIG_GPIO' build/zephyr/.config
```

```bash
rg -n -A 15 'training-led' build/zephyr/zephyr.dts
```

```bash
rg 'assembly_name|led_count' \
  build/zephyr/include/generated/zephyr/devicetree_generated.h
```

Read diagnostics in order. Fix the earliest relevant error before interpreting the later cascade.

## 15. Exercises, expected results, and assessment

### 15.1 Practical exercises

| Exercise | Task | Evidence |
|---|---|---|
| A | Change the default toggle delay to 750 ms | Final `.config` and observed timing |
| B | Override the interval with `debug.conf` | Final value becomes 200 |
| C | Disable the LED and remove dependent interval assignments | Application builds and prints disabled message |
| D | Select another real LED through an overlay | Changed `led0` mapping and physical LED |
| E | Add the custom binding | Metadata prints correctly |
| F | Trigger and repair required/type/enum failures | Explain each diagnostic |
| G | Explain node identifier versus device pointer | Correct macro-to-object explanation |

### 15.2 Knowledge check with answers

| Question | Answer |
|---|---|
| Does `CONFIG_GPIO=y` select a pin? | No. Devicetree describes the connection. |
| Does `status = "okay"` guarantee readiness? | No. Driver inclusion and initialization must also succeed. |
| Where is final software configuration? | `build/zephyr/.config` |
| Where is final hardware description? | `build/zephyr/zephyr.dts` |
| Is `DT_ALIAS(led0)` a runtime pointer? | No. It is a compile-time node identifier. |
| Does a YAML binding implement a driver? | No. It defines and validates properties. |
| Does `DEVICE_DT_GET()` check readiness? | No. Use `device_is_ready()`. |
| Can every node produce a device pointer? | No. Some nodes hold metadata without a device instance. |
| Where should permanent settings live? | Source-controlled input files. |
| Why might setting a symbol to y fail? | Its dependencies or visibility may prevent it. |
| Is 500 ms between toggles a 500 ms full blink cycle? | No. A full on/off cycle is approximately 1000 ms. |

### 15.3 Instructor discussion prompts

1. A learner enabled I2C in Kconfig, but a device does not respond. Which hardware description and physical checks come next?
2. A property appears in `zephyr.dts`, but a generated property macro is missing. How would you investigate binding matching?
3. The board changes and the application still builds with the same C source. Which role did an alias play?
4. A linker error names a device ordinal. Why should you inspect driver inclusion rather than inventing the symbol in C?

**Completion standard:** The learner can show the relevant source input, identify the generated result, and explain the observed behavior for each major exercise.

## 16. Appendix A: MPU and memory protection

The acronym MPU has two meanings in the supplied outline:

| Context | Meaning |
|---|---|
| MCU versus MPU | Microcontroller versus microprocessor |
| Memory protection | Memory Protection Unit |

A microcontroller contains a processor core. That core may include a Memory Protection Unit. Application processors often use an MMU for memory protection and address translation.

### 16.1 Why protection is useful

Without suitable hardware enforcement, a bad pointer in a communication thread can overwrite motor-control state or kernel data. C visibility rules do not establish a hardware boundary.

An MPU checks configured memory regions and access attributes for CPU accesses. Privileged software configures the policy. Hardware checks whether a read, write, or instruction fetch is permitted for the current privilege context. A forbidden access raises a fault.

| Illustrative region | Unprivileged thread access |
|---|---|
| Application code | Read and execute |
| Own stack | Read/write, non-executable |
| Assigned shared buffer | Read/write |
| Protected kernel data | No access |
| Restricted peripheral registers | No direct access |

### 16.2 MPU versus MMU

| Feature | MPU | MMU |
|---|---|---|
| Primary mechanism | Region-based permissions | Address translation and permissions, usually through pages |
| Virtual-to-physical translation | Typically absent | Supported |
| Separate virtual address spaces | Typically absent | Supported |
| Common setting | MCU and real-time systems | Application processors and Linux |

Zephyr can use hardware protection for user threads, memory domains, and stack guards on supported architectures. Simply creating several threads does not automatically isolate them.

Limitations: an MPU protects regions rather than C objects, so an overflow inside an allowed region may escape detection. A stack guard catches accesses into the protected boundary rather than proving that every stack error is impossible. Ordinary CPU MPUs generally do not police independent DMA bus accesses.

**The scheduler decides which thread runs. Memory protection decides which memory that thread may access.**

## 17. Appendix B: CMake PRIVATE, PUBLIC, and INTERFACE

These keywords describe build requirement propagation. They do not implement memory protection or C++ access control.

| Keyword | Used by the target itself? | Passed to consuming targets? |
|---|---|---|
| `PRIVATE` | Yes | No |
| `PUBLIC` | Yes | Yes |
| `INTERFACE` | No | Yes |

```cmake
add_library(sensor sensor.c)
add_executable(app main.c)

target_include_directories(sensor
    PUBLIC include
    PRIVATE internal
)

target_compile_definitions(sensor
    PRIVATE SENSOR_DEBUG=1
    PUBLIC SENSOR_CHANNEL_COUNT=4
)

target_link_libraries(app PRIVATE sensor)
```

The sensor library and app receive the public include path and public definition. Only the sensor compilation receives the private include path and private definition. The app receives sensor's usage requirements because it links to sensor; PRIVATE controls onward propagation of app's own requirement.

A private include directory is not a security restriction. Another target can explicitly configure the same path.

For Zephyr:

```cmake
target_sources(app PRIVATE src/main.c)
target_include_directories(app PRIVATE include)
```

These attach implementation sources and include paths to the app target. `target_sources(... PUBLIC ...)` also propagates source requirements, which is usually unnecessary for an application's implementation file.

A nuance for later study: static-library link dependencies may still appear on a final link line even when declared PRIVATE, so "private" should not be interpreted as a promise that the dependency never appears in a consumer's final link operation.

## 18. Official references

Use the documentation version corresponding to your Zephyr checkout. The latest pages below can evolve.

- [Kconfig setting and configuration fragments](https://docs.zephyrproject.org/latest/build/kconfig/setting.html)
- [Kconfig tips and best practices](https://docs.zephyrproject.org/latest/build/kconfig/tips.html)
- [Devicetree input and output files](https://docs.zephyrproject.org/latest/build/dts/intro-input-output.html)
- [Devicetree HOWTOs](https://docs.zephyrproject.org/latest/build/dts/howtos.html)
- [Devicetree C API usage](https://docs.zephyrproject.org/latest/build/dts/api-usage.html)
- [Introduction to bindings](https://docs.zephyrproject.org/latest/build/dts/bindings-intro.html)
- [Binding syntax](https://docs.zephyrproject.org/latest/build/dts/bindings-syntax.html)
- [Devicetree troubleshooting](https://docs.zephyrproject.org/latest/build/dts/troubleshooting.html)
- [GPIO API](https://docs.zephyrproject.org/latest/hardware/peripherals/gpio.html)
- [Zephyr memory protection design](https://docs.zephyrproject.org/latest/kernel/usermode/memory_domain.html)
- [MPU stack objects and guards](https://docs.zephyrproject.org/latest/kernel/usermode/mpu_stack_objects.html)
- [CMake target include directories](https://cmake.org/cmake/help/latest/command/target_include_directories.html)
- [CMake target compile definitions](https://cmake.org/cmake/help/latest/command/target_compile_definitions.html)
- [CMake target sources](https://cmake.org/cmake/help/latest/command/target_sources.html)

---

**TechDhaba — Prashant Soni**  
Learning sequence: configuration input, generated evidence, compiled behavior, and deliberate debugging.
