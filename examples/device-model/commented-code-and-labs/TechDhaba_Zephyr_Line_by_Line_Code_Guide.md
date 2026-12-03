# TechDhaba Zephyr device model and drivers: commented examples

Prepared for Prashant Soni. Based on the attached 76-page manual.

Examples target modern Zephyr 4.x. No Zephyr SDK build or FRDM-RW612 execution was possible here. Pin/controller labels containing verified or bus_label are adaptation placeholders.

Each numbered snippet is independent. Fragments are not complete applications. Complete project folders are included in the ZIP. The private TMP102 driver intentionally rejects shutdown and extended modes.

## Contents

1. How to use this manual

2. Contents and learning outcomes

3. Establish a reproducible workspace

4. What the Zephyr device model solves

5. Anatomy of a device instance

6. Static construction and runtime behavior

7. Initialization levels and priorities

8. Readiness and device lookup

9. How a subsystem API reaches a driver

10. Separate configuration from mutable state

11. Device definition macros and instances

12. Dependencies and hardware resources

13. Devicetree Kconfig and CMake cooperate

14. Thread context interrupt context and locking

15. Power management and device lifecycle

16. What Devicetree describes

17. Read DTS syntax confidently

18. Node labels aliases paths and chosen roles

19. Properties and their types

20. Addresses sizes and the reg property

21. Interrupts clocks and resource references

22. Phandles and specifier arrays

23. Bindings connect hardware description to meaning

24. Why ambient temp becomes ambient_temp in C

25. Select the right Devicetree macro

26. Overlays modify the application hardware view

27. Overlay selection and build reproducibility

28. Pin control is different from GPIO

29. Apply the model to FRDM RW612

30. Overlay laboratory with aliases

31. Inspect the generated build artifacts

32. Diagnose Devicetree failures by stage

33. GPIO logical values and electrical levels

34. Build a GPIO specification

35. Configure GPIO direction and initial state

36. Complete polling button application

37. Debounce by accepting a stable state

38. GPIO interrupts and callback lifetime

39. Register and enable a GPIO interrupt

40. Defer button processing with delayed work

41. Port operations and GPIO driver internals

42. GPIO laboratory and acceptance criteria

43. Choose a UART API deliberately

44. Complete UART polling echo

45. UART configuration and line format

46. Interrupt driven UART receive flow

47. UART receive callback with a bounded queue

48. Interrupt driven UART transmit flow

49. Asynchronous UART events and buffers

50. A safe asynchronous transmit fragment

51. UART laboratory on FRDM RW612

52. I2C controller target and electrical behavior

53. Represent an I2C target with i2c_dt_spec

54. Choose an I2C helper for the transaction

55. Build an explicit repeated start transfer

56. Decode register data without hidden assumptions

57. I2C concurrency and transaction ownership

58. I2C errors recovery and useful measurements

59. Sensor API versus raw I2C access

60. I2C laboratory before writing a driver

61. The full application to hardware flow

62. Trace initialization and one read in a debugger

63. Define the educational driver contract

64. Create the driver project files

65. Configure the binding and external sensor

66. Driver source part one and private state

67. Driver source part two and sample fetch

68. Driver source part three and initialization

69. Register the sensor API and device instances

70. Complete sensor application

71. Build flash and verify the driver project

72. Test the driver beyond room temperature

73. Combine GPIO UART and the sensor coherently

74. A practical debugging and review checklist

75. Official references and continued study



## 1. How to use this manual

Use the chapter sequence to connect the hardware description to observable behavior.

### Explanation

Read pages 5–16 first if the device model is unfamiliar. Then study pages 17–33 before changing overlays. GPIO is the best first hardware exercise; UART introduces buffering and callback ownership; I2C introduces bus transactions and a second driver layer.

The code has three explicit forms. A “complete file” can be copied as the named file with the accompanying project configuration. A “fragment” illustrates one operation and requires the surrounding declarations or initialization. An “adaptation template” contains board-specific names that you must resolve before building. Never paste all fragments into one source file without reconciling duplicate names and entry points.

The full driver project is assembled from pages 65–72. Concatenate its three driver-source parts in the stated order. Its application uses the sensor API; it does not access the TMP102 registers directly. This makes the application-to-driver relationship observable rather than merely theoretical.

Version discipline

The official /latest documentation is a moving target. Keep a local record of your Zephyr commit, SDK version, board target and final configuration. A driver supporting polling UART does not automatically support interrupt-driven or asynchronous UART. An enabled controller does not prove that its signals reach a usable connector.

Work through each experiment by predicting the result, inspecting build artifacts and then measuring hardware. Record the exact return code before adding retries. A failure at link time cannot be repaired by checking wires; a successful link cannot prove that a sensor is powered.

Suggested study order

• Foundations and build evidence: pages 4–33.

• Peripheral API practice: pages 34–61.

• Driver construction and end-to-end debugging: pages 62–75.

• Official references: page 76.

Use a separate build directory per application and board. Keep working examples outside the Zephyr source tree so that source updates do not overwrite your training work.



## 2. Contents and learning outcomes

Use the chapter sequence to connect the hardware description to observable behavior.

### Explanation

Expected background

You should know C pointers, structures, function pointers, bit operations and basic interrupt behavior. You do not need Linux driver experience. Linux knowledge helps with the distinction between a hardware description and a driver, but Zephyr normally resolves its device topology at build time rather than walking a Linux-style runtime device tree.

Learning checks are embedded throughout the text. They are deliberately practical: locate an alias, explain a return value, predict an active-low output, identify a missing driver object or calculate a signed temperature. Correct explanations should name the responsible layer and the evidence that proves the conclusion.

Source notation

References such as [R1] point to the source directory on page 76. Explanations, worked calculations, project organization and exercises are original instructional material. Use the linked API headers and your local source for exact signatures and implementation details.



## 3. Establish a reproducible workspace

A known-good Hello World build isolates toolchain and flashing problems before peripherals enter the experiment.

### Source listing 1 (sh)

```sh

# Line 1: Print the root of the active Zephyr workspace.
# Line 2: Find the board targets provided by this checkout.
# Line 3: Build in an isolated directory using the selected board.
# Line 4: Continue the command with its board, path or search arguments.
# Line 5: Flash the image from this build directory.
west topdir
west boards | rg frdm_rw612
west build -p always -d build/hello \
  -b frdm_rw612/rw612 samples/hello_world
west flash -d build/hello

```

Shell note: the table below explains each physical line. Copy the original command without inserting comments between backslash continuations.

```sh

west topdir
west boards | rg frdm_rw612
west build -p always -d build/hello \
  -b frdm_rw612/rw612 samples/hello_world
west flash -d build/hello

```

| Line | Meaning |

| --- | --- |

| 1 | Print the root of the active Zephyr workspace. |

| 2 | Find the board targets provided by this checkout. |

| 3 | Build in an isolated directory using the selected board. |

| 4 | Continue the command with its board, path or search arguments. |

| 5 | Flash the image from this build directory. |

### Explanation

Start with an installed Zephyr workspace and SDK following the official getting-started guide [R16]. This manual assumes west is available and the relevant Python environment is active. Keep applications in a sibling directory such as ~/zephyr-apps rather than modifying samples in the Zephyr repository.

For a baseline build, first inspect supported board targets. Recent documentation shows frdm_rw612/rw612; some existing checkouts also accept the shorter frdm_rw612 name. Use the target supported by your local revision, not an arbitrary spelling copied from a different release.

Run the sample command from the Zephyr repository. Later project commands use an explicit application path. The -d argument keeps build directories distinct; -p always asks for a pristine configuration. A source-directory mismatch usually means that an existing build directory belongs to another application.

Save these files for every experiment: build/zephyr/zephyr.dts, build/zephyr/.config, the build log and your application overlay. The generated C header is typically build/zephyr/include/generated/zephyr/devicetree_generated.h. Prefix these paths with your actual -d build directory.

An ordinary application has CMakeLists.txt, prj.conf and src/main.c. Add app.overlay only when the hardware description needs modification. Add Kconfig when the application introduces its own configuration symbols. A driver binding belongs under dts/bindings in a discovered DTS root.

Checkpoint

Build and run Hello World before adding external hardware. Record the terminal device, baud rate, debugger runner and Zephyr commit. If this baseline fails, solve it before introducing GPIO or I2C code; otherwise several unrelated failures become difficult to separate.



## 4. What the Zephyr device model solves

A driver is reusable code. A device object is one configured hardware instance.

### Additional teaching fragment (c)

```c

const struct device *sensor = DEVICE_DT_GET(DT_ALIAS(ambient_temp)); /* Obtain the linked device object selected by this node. */
if (!device_is_ready(sensor)) { /* Check that device initialization succeeded. */
    return -ENODEV; /* Report that a required device is unavailable. */
} /* Close the current scope or structure definition. */
int ret = sensor_sample_fetch(sensor); /* Fetch a fresh sample into the driver’s private cache. */

```

| Line | Meaning |

| --- | --- |

| 1 | Obtain the linked device object selected by this node. |

| 2 | Check that device initialization succeeded. |

| 3 | Report that a required device is unavailable. |

| 4 | Close the current scope or structure definition. |

| 5 | Fetch a fresh sample into the driver’s private cache. |

### Explanation

A driver is reusable code for a type of hardware. A device is one configured instance of that code. If an SoC contains two compatible UART blocks, they may share one driver implementation while having separate device objects, base addresses, interrupts and runtime state.

The device model provides the common structure that allows an application to hold a const struct device pointer and pass it to a subsystem API. The application selects an instance; the subsystem defines the operation; the driver implements the operation for that hardware. This is the central separation to preserve when designing an application [R1].

Consider a temperature sensor attached to I2C. There are normally two device objects: the sensor and the I2C controller. The sensor driver knows the register protocol and conversion formula. The controller driver knows how to generate I2C bus transactions using the SoC peripheral. The sensor application should usually call sensor_sample_fetch(), not manipulate the I2C controller’s registers.

A Devicetree node alone is not a device object. Some nodes describe grouping, memory, fixed properties or consumer pins. A driver must actually instantiate an object before DEVICE_DT_GET(node) can refer to it. This distinction explains why an LED child node can provide a gpios property without being the GPIO controller device.

Worked reasoning

For an LED alias, GPIO_DT_SPEC_GET() extracts the controller pointer, pin and flags. The application then uses the controller through gpio_pin_set_dt(). The LED node supplies configuration; the GPIO port supplies the driver implementation. Asking DEVICE_DT_GET() for the LED child is often the wrong abstraction.

Exercise

Identify three different things in your own application: the human-readable hardware name, the Devicetree node identifier and the runtime device pointer. Explain which one exists only during preprocessing and which is passed to C functions.

A device connects a public operation to instance configuration and state.



## 5. Anatomy of a device instance

config describes fixed wiring. data holds mutable state. api selects the implementation.

### Source listing 1 (c)

```c

/* Conceptual sketch only: not a replacement for device.h. */
struct conceptual_device { /* Define the fields used by this structure or instance. */
    const char *name; /* Declare the local value, buffer or state used below. */
    const void *config; /* Complete the current declaration or update the shown state. */
    const void *api; /* Complete the current declaration or update the shown state. */
    void *data; /* Complete the current declaration or update the shown state. */
}; /* Close the current scope or structure definition. */

```

| Line | Meaning |

| --- | --- |

| 1 | Conceptual sketch only: not a replacement for device.h. |

| 2 | Define the fields used by this structure or instance. |

| 3 | Declare the local value, buffer or state used below. |

| 4 | Complete the current declaration or update the shown state. |

| 5 | Complete the current declaration or update the shown state. |

| 6 | Complete the current declaration or update the shown state. |

| 7 | Close the current scope or structure definition. |

### Explanation

Treat struct device as a framework-owned object. Its exact fields vary with Zephyr configuration and version, so application code should not allocate or populate it manually. The following sketch shows the conceptual split rather than the full header declaration.

config points to immutable per-instance information: bus address, register base, GPIO specification or clock reference. data points to mutable state: locks, cached samples, transfer progress and callback context. api points to an operation table. The name is useful for diagnostics, but it is not a substitute for a typed subsystem contract.

For a temperature driver, the configuration might contain an i2c_dt_spec. The runtime structure might contain a mutex, a signed temperature in microdegrees and a valid-sample flag. Two physical sensors therefore share the same C functions and API table while using different configuration and data objects.

Why const matters

A const struct device pointer prevents ordinary application code from modifying the device object through that pointer. It does not mean the hardware is immutable. Driver functions can still update the mutable data referenced by the object, perform bus transfers and change registers. The const qualifier describes the object interface, not the entire transitive hardware state.

Ownership rule

Keep private structures inside the driver source unless a public contract requires otherwise. Application code that casts dev->data to a private type becomes coupled to implementation details and can break locking or cache invariants.

Review question

If two UART instances unexpectedly share the same receive counter, where would you look first? Inspect whether the mutable data object was created per instance or accidentally declared once for the whole driver.



## 6. Static construction and runtime behavior

DEVICE_DT_GET creates a link reference. It does not initialize or probe hardware.

### Source listing 1 (c)

```c

#include <zephyr/device.h> /* Import zephyr/device.h declarations. */
#include <zephyr/devicetree.h> /* Import zephyr/devicetree.h declarations. */

#define CONSOLE_NODE DT_CHOSEN(zephyr_console) /* Select the node assigned to this system role. */
static const struct device *const console = /* Keep fixed configuration in persistent, read-only storage. */
    DEVICE_DT_GET(CONSOLE_NODE); /* Obtain the linked device object selected by this node. */

```

| Line | Meaning |

| --- | --- |

| 1 | Import zephyr/device.h declarations. |

| 2 | Import zephyr/devicetree.h declarations. |

| 3 | Select the node assigned to this system role. |

| 4 | Keep fixed configuration in persistent, read-only storage. |

| 5 | Obtain the linked device object selected by this node. |

### Explanation

Most Zephyr device objects are created by macros during compilation and linking. Their configuration is already known when firmware starts. Initialization functions then configure hardware and establish runtime state. Obtaining a pointer later does not normally allocate a device or probe a bus.

This is different from calling malloc() to construct a peripheral object on demand. A static device has a stable identity and lifetime for the firmware image. The application can store its pointer in a static configuration structure without a runtime name search.

The node identifier is a preprocessor token used by macros. It is not a pointer or a runtime integer handle. DEVICE_DT_GET() converts the build-time relationship into a reference to a linked device symbol. If no driver creates that symbol, the build can fail at link time.

Do not confuse static construction with permanent readiness. A device may have failed its initialization function, depend on an unavailable controller, or require power-management actions before a particular operation. The object’s address can be valid even when using the hardware is not.

Design consequence

Use compile-time configuration for fixed board wiring. Use runtime settings for application choices that genuinely change while firmware runs, such as a UART baud rate when supported. Avoid representing rapidly changing application state as Devicetree properties; overlays are not a runtime settings database.

Experiment

Change an alias to select another existing device, rebuild and inspect the executable’s behavior. Then ask why editing only the overlay on your host cannot change firmware that is already flashed. The overlay affects the next build, not the running image.



## 7. Initialization levels and priorities

Initialization priority controls boot order within a level. It is independent of thread and IRQ priority.

### Source listing 1 (c)

```c

/* Fragment inside a driver initialization function. */
const struct training_config *cfg = dev->config; /* Access this instance’s immutable driver configuration. */

if (!i2c_is_ready_dt(&cfg->bus)) { /* Check controller readiness, not sensor acknowledgement. */
    return -ENODEV; /* Report that a required device is unavailable. */
} /* Close the current scope or structure definition. */
/* Initialize runtime state, then access the target if needed. */

```

| Line | Meaning |

| --- | --- |

| 1 | Fragment inside a driver initialization function. |

| 2 | Access this instance’s immutable driver configuration. |

| 3 | Check controller readiness, not sensor acknowledgement. |

| 4 | Report that a required device is unavailable. |

| 5 | Close the current scope or structure definition. |

| 6 | Initialize runtime state, then access the target if needed. |

### Explanation

Device initialization runs in defined phases. Common levels are PRE_KERNEL_1, PRE_KERNEL_2 and POST_KERNEL. SYS_INIT also supports other initialization levels for general system functions. Early phases are intended for essential hardware before ordinary kernel services are available. POST_KERNEL is the normal choice for a sensor driver that uses a working bus and kernel synchronization [R1, R18].

Within a level, a lower numeric initialization priority runs earlier. These priorities are not thread scheduling priorities. An initialization priority of 90 does not create a thread with priority 90, and it does not control the priority of an interrupt handler.

Dependencies require deliberate design. A sensor cannot successfully initialize before its I2C controller is usable. A phandle describes a relationship, but it is not permission to assume that any arbitrary choice of initialization priority will be automatically repaired. Inspect the controller and consumer priorities and check dependency readiness in the consumer’s init function.

Initialization should be bounded. Avoid waiting indefinitely for external hardware during boot. If a device needs a long startup interval, document the interval and choose an appropriate initialization or deferred-operation strategy. A permanently missing sensor should not silently freeze the whole product.

Debugging method

Set a breakpoint in the controller init function, then in the sensor init function, then in main(). Observe the order and return values. This separates “driver source was linked” from “driver initialization succeeded.” A successful build proves neither correct ordering nor successful electrical communication.



## 8. Readiness and device lookup

A valid pointer, a ready device and a successful transfer are separate checks.

### Source listing 1 (c)

```c

#include <zephyr/device.h> /* Import zephyr/device.h declarations. */
#include <zephyr/devicetree.h> /* Import zephyr/devicetree.h declarations. */
#include <zephyr/drivers/uart.h> /* Import zephyr/drivers/uart.h declarations. */
#include <errno.h> /* Import errno.h declarations. */

int send_marker(void) /* Declare the local value, buffer or state used below. */
{ /* Begin the function or control-flow body. */
    const struct device *u = /* Complete the current declaration or update the shown state. */
        DEVICE_DT_GET(DT_CHOSEN(zephyr_console)); /* Obtain the linked device object selected by this node. */
    if (!device_is_ready(u)) { /* Check that device initialization succeeded. */
        return -ENODEV; /* Report that a required device is unavailable. */
    } /* Close the current scope or structure definition. */
    uart_poll_out(u, '!'); /* Send one byte through the blocking polling interface. */
    return 0; /* Return the result to the caller without hiding errors. */
} /* Close the current scope or structure definition. */

```

| Line | Meaning |

| --- | --- |

| 1 | Import zephyr/device.h declarations. |

| 2 | Import zephyr/devicetree.h declarations. |

| 3 | Import zephyr/drivers/uart.h declarations. |

| 4 | Import errno.h declarations. |

| 5 | Declare the local value, buffer or state used below. |

| 6 | Begin the function or control-flow body. |

| 7 | Complete the current declaration or update the shown state. |

| 8 | Obtain the linked device object selected by this node. |

| 9 | Check that device initialization succeeded. |

| 10 | Report that a required device is unavailable. |

| 11 | Close the current scope or structure definition. |

| 12 | Send one byte through the blocking polling interface. |

| 13 | Return the result to the caller without hiding errors. |

| 14 | Close the current scope or structure definition. |

### Explanation

Use device_is_ready() before the first operation on a statically selected device. For a GPIO specification, gpio_is_ready_dt() checks the referenced controller. For an I2C specification, i2c_is_ready_dt() checks the bus controller; it does not test whether a target acknowledges its address.

This function assumes the chosen console is a UART-compatible device and that the application is allowed to write to it. The chosen property is a role selection, not a universal guarantee of API type. Board configuration determines the selected device.

A runtime name lookup through device_get_binding() can be useful when the name comes from a shell command or another runtime source. It can fail and return NULL, so always check the result. For fixed hardware, Devicetree-based selection usually makes configuration errors easier to catch earlier.

Readiness is not a health monitor. A ready I2C controller may later encounter a disconnected cable. A ready UART may receive framing errors. Every operation that returns a status still needs error handling. Do not replace return-code checks with a single readiness test at startup.

Exercise

Predict these outcomes separately: an undefined alias, a valid node with no device object, a device whose init fails, and a ready controller with an unplugged sensor. They fail at different stages: preprocessing, linking, runtime readiness and runtime transfer.



## 9. How a subsystem API reaches a driver

The public API dispatches through an operation table into the selected hardware driver.

### Source listing 1 (c)

```c

struct demo_api { /* Define the fields used by this structure or instance. */
    int (*set)(const struct device *dev, unsigned int value); /* Declare the local value, buffer or state used below. */
}; /* Close the current scope or structure definition. */

static inline int demo_set(const struct device *dev, /* Declare a private helper or callback function. */
                           unsigned int value) /* Declare the local value, buffer or state used below. */
{ /* Begin the function or control-flow body. */
    const struct demo_api *api = dev->api; /* Select the instance’s driver operation table. */
    return api->set(dev, value); /* Return the result to the caller without hiding errors. */
} /* Close the current scope or structure definition. */

```

| Line | Meaning |

| --- | --- |

| 1 | Define the fields used by this structure or instance. |

| 2 | Declare the local value, buffer or state used below. |

| 3 | Close the current scope or structure definition. |

| 4 | Declare a private helper or callback function. |

| 5 | Declare the local value, buffer or state used below. |

| 6 | Begin the function or control-flow body. |

| 7 | Select the instance’s driver operation table. |

| 8 | Return the result to the caller without hiding errors. |

| 9 | Close the current scope or structure definition. |

### Explanation

A subsystem defines a common contract. GPIO offers configuration and pin operations, UART offers character or buffer operations, and I2C offers transfers. Each hardware driver supplies function pointers implementing the supported operations. The public wrapper dispatches through the device’s API table.

The following is a simplified teaching model, not code to replace Zephyr’s real GPIO API. Production wrappers also handle validation, optional methods and configuration-dependent behavior.

The wrapper receives a device pointer, reads its operation table and calls the implementation with the same device pointer. The driver then obtains its private config and data. This is how one application call can work with several vendors’ peripherals without application-level register conditionals.

Modern Zephyr uses DEVICE_API(subsystem, name) for upstream subsystem API tables [R1]. The complete sensor driver later uses DEVICE_API(sensor, td_api). Do not invent a new public subsystem merely to wrap a sensor that already fits the sensor API.

Unsupported capability is part of the contract. A UART driver may implement polling but lack asynchronous support. Enabling a Kconfig symbol cannot manufacture a missing implementation. Check the documented error or capability path before designing the application around an optional function.

Trace exercise

Put a breakpoint at gpio_pin_set_dt(), step through its wrapper, and identify the final driver function. With optimization, wrappers may be inlined; use symbols and source-level disassembly when a breakpoint appears to move. The logical call layers still exist even if separate stack frames do not.



## 10. Separate configuration from mutable state

Keep one state object per instance and define exactly when cached data is valid.

### Source listing 1 (c)

```c

struct training_config { /* Define the fields used by this structure or instance. */
    struct i2c_dt_spec bus; /* Complete the current declaration or update the shown state. */
}; /* Close the current scope or structure definition. */

struct training_data { /* Define the fields used by this structure or instance. */
    struct k_mutex lock; /* Complete the current declaration or update the shown state. */
    int32_t temperature_micro_c; /* Declare the local value, buffer or state used below. */
    bool valid; /* Declare the local value, buffer or state used below. */
}; /* Close the current scope or structure definition. */

```

| Line | Meaning |

| --- | --- |

| 1 | Define the fields used by this structure or instance. |

| 2 | Complete the current declaration or update the shown state. |

| 3 | Close the current scope or structure definition. |

| 4 | Define the fields used by this structure or instance. |

| 5 | Complete the current declaration or update the shown state. |

| 6 | Declare the local value, buffer or state used below. |

| 7 | Declare the local value, buffer or state used below. |

| 8 | Close the current scope or structure definition. |

### Explanation

Good driver structure makes instance ownership obvious. Put values derived from Devicetree into a const configuration object. Put anything that changes after initialization into a per-instance data object. This reduces accidental cross-instance state sharing and clarifies synchronization.

The bus specification contains a controller pointer and target address. It is fixed for that firmware image. The cached temperature changes after a successful transfer, and the valid flag distinguishes “no reading yet” from a real zero-degree reading. The mutex protects both fields as one logical state.

Do not store pointers to short-lived stack objects in persistent driver data. A callback context or asynchronous transfer buffer may be used long after the initiating function returns. The lifetime must extend until the driver explicitly releases ownership or reports completion.

A cache has a contract

Decide whether a failed fetch invalidates the old sample or preserves it with an error status. Either approach can be valid, but callers must know which one applies. The worked driver invalidates its cache before a new fetch and leaves it invalid if the transfer fails. That prevents a later channel_get() from silently presenting an old reading as newly acquired.

Concurrency detail

A mutex around each function protects memory integrity. It does not necessarily make a separate fetch-plus-get pair atomic across two application threads. Another thread can fetch between the first thread’s fetch and get. If the application needs a specific sample association, serialize the pair in a single owner thread or use an application-level mutex.



## 11. Device definition macros and instances

One enabled compatible node creates one instance when the driver invokes the instantiation macro.

### Source listing 1 (c)

```c

/* Fragment showing the pattern; see pages 67–70 for real code. */
#define DT_DRV_COMPAT techdhaba_tmp102_training /* Normalize the compatible string for instance macros. */

#define TD_DEFINE(inst) /* Define this compile-time name or instance-generation macro. */ \
    static struct training_data td_data_##inst; /* Continue the multi-line driver instantiation macro. */ \
    static const struct training_config td_cfg_##inst = { /* Keep fixed configuration in persistent, read-only storage. */ \
        .bus = I2C_DT_SPEC_INST_GET(inst), /* Build the bus specification for this driver instance. */ \
    }; /* Close the current scope or structure definition. */ \
    DEVICE_DT_INST_DEFINE(inst, td_init, NULL, /* Register the object, init callback, state and API. */ \
        &td_data_##inst, &td_cfg_##inst, /* Continue the multi-line driver instantiation macro. */ \
        POST_KERNEL, CONFIG_SENSOR_INIT_PRIORITY, &td_api); /* Complete the current declaration or update the shown state. */

DT_INST_FOREACH_STATUS_OKAY(TD_DEFINE) /* Generate a device instance for each enabled matching node. */

```

| Line | Meaning |

| --- | --- |

| 1 | Fragment showing the pattern; see pages 67–70 for real code. |

| 2 | Normalize the compatible string for instance macros. |

| 3 | Define this compile-time name or instance-generation macro. |

| 4 | Continue the multi-line driver instantiation macro. |

| 5 | Keep fixed configuration in persistent, read-only storage. |

| 6 | Build the bus specification for this driver instance. |

| 7 | Close the current scope or structure definition. |

| 8 | Register the object, init callback, state and API. |

| 9 | Continue the multi-line driver instantiation macro. |

| 10 | Complete the current declaration or update the shown state. |

| 11 | Generate a device instance for each enabled matching node. |

### Explanation

DEVICE_DT_DEFINE() creates a device associated with a specific node identifier. DEVICE_DT_INST_DEFINE() is convenient inside a driver that supports every enabled node of a compatible type. DT_INST_FOREACH_STATUS_OKAY() expands an instance-generation macro for those matching nodes.

The ## operator creates distinct C identifiers such as td_data_0 and td_data_1. Each instance receives its own data and configuration while sharing the API table and implementation functions. The NULL argument here means the teaching driver does not supply a device power-management object.

Instance numbers are build-time enumeration details, not physical port numbers. Do not assume instance 0 means I2C controller 0 or the first sensor on a connector. Applications should select a meaningful alias or node label rather than depend on incidental instance ordering.

The compatible token used by DT_DRV_COMPAT is the C-normalized form of the DTS compatible string. For example, punctuation in “techdhaba,tmp102-training” becomes underscores. This is a macro convention, not a runtime string replacement performed by the driver.

Diagnostic experiment

Disable all matching sensor nodes and rebuild. The driver source may still compile, but the instance macro generates no sensor device. A remaining application reference to that sensor will then fail or be rejected by your compile-time checks.



## 12. Dependencies and hardware resources

A sensor depends on a working bus, correct mux, power and address straps.

### Additional teaching fragment (c)

```c

const struct td_config *cfg = dev->config; /* Access this instance’s immutable driver configuration. */
if (!i2c_is_ready_dt(&cfg->bus)) { /* Check controller readiness, not sensor acknowledgement. */
    return -ENODEV; /* Report that a required device is unavailable. */
} /* Close the current scope or structure definition. */

```

| Line | Meaning |

| --- | --- |

| 1 | Access this instance’s immutable driver configuration. |

| 2 | Check controller readiness, not sensor acknowledgement. |

| 3 | Report that a required device is unavailable. |

| 4 | Close the current scope or structure definition. |

### Explanation

A device can depend on several other resources: an I2C bus, a GPIO interrupt line, a regulator, a clock controller and a pin-control state. These are different relationships and may require different APIs. A sensor’s bus readiness does not prove that its power-enable GPIO has been asserted.

Map the dependencies before writing initialization code. For a powered external sensor, a plausible sequence is to verify the supply controller, enable the supply if owned by the driver, wait the documented startup interval, verify the bus controller, and then perform a harmless configuration or identity read. Each step needs a failure policy.

Keep ownership explicit. If a board-level power manager owns the regulator, the sensor driver should not independently turn it off. If an application owns a GPIO pin, a driver should not simultaneously reconfigure it. Shared resource ownership errors often look like intermittent electrical faults.

Example dependency record

Device dependency information can help framework operations, but it does not remove the need to follow subsystem contracts. Runtime power management, initialization ordering and application access control are separate concerns.

Exercise

A sensor works after a debugger reset but fails after cold power-on. List three dependency explanations: missing power-up delay, different reset state, or a supply that is not enabled before the first transfer. Then specify what measurement would distinguish each one.



## 13. Devicetree Kconfig and CMake cooperate

Devicetree describes hardware, Kconfig selects software and CMake selects compilation units.

### Source listing 1 (cmake)

```cmake

# Require a sufficiently recent CMake version.
cmake_minimum_required(VERSION 3.28.0)
# Load the Zephyr build environment.
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
# Name this standalone application project.
project(gpio_training)
# Add the indicated source file to the application build.
target_sources(app PRIVATE src/main.c)

```

| Line | Meaning |

| --- | --- |

| 1 | Require a sufficiently recent CMake version. |

| 2 | Load the Zephyr build environment. |

| 3 | Name this standalone application project. |

| 4 | Add the indicated source file to the application build. |

### Source listing 2 (conf)

```conf

# Enable GPIO support.
CONFIG_GPIO=y
# Enable printk diagnostics.
CONFIG_PRINTK=y

```

| Line | Meaning |

| --- | --- |

| 1 | Enable GPIO support. |

| 2 | Enable printk diagnostics. |

### Explanation

Devicetree describes hardware instances and their connections. Kconfig selects software features and driver support. CMake determines which source files enter the build. All three must agree. A valid overlay can still produce no usable device if the corresponding driver source is excluded.

For an ordinary GPIO application, CONFIG_GPIO=y enables the subsystem and relevant dependencies. Board and SoC defaults often select the concrete controller driver. The final .config is the evidence of what was actually selected; prj.conf expresses requested settings, which can be rejected when dependencies are unsatisfied.

This is a complete minimal CMakeLists.txt and a small prj.conf for the GPIO examples. A custom driver project later adds its driver source conditionally and supplies application Kconfig definitions.

Do not use Devicetree to decide algorithmic policy that belongs in Kconfig or runtime application settings. A pin connection is hardware description. Enabling a shell is software configuration. Choosing a current reporting interval may be a runtime parameter. There are exceptions, but this separation is a useful starting point.

Debugging checklist

Inspect the final node status, the matching binding, the final Kconfig symbol and the source compile command. If a custom driver never appears in the build log, no runtime investigation can make its device object exist.

Exercise

Intentionally remove CONFIG_GPIO from a minimal project and inspect the resulting configuration and build errors. Restore it before proceeding. Explain which generated artifact proves whether the symbol ended up enabled.



## 14. Thread context interrupt context and locking

An ISR signals work. A thread performs operations that can wait.

### Source listing 1 (c)

```c

K_SEM_DEFINE(service_needed, 0, 1); /* Create a persistent semaphore with initial count zero. */

/* Fragment inside an interrupt callback. */
k_sem_give(&service_needed); /* Signal a waiting thread without blocking this callback. */

/* Fragment inside a worker thread. */
for (;;) { /* Repeat the bounded work or application service loop. */
    k_sem_take(&service_needed, K_FOREVER); /* Wait for the event under the stated timeout policy. */
    /* Perform bounded processing or synchronous bus access. */
} /* Close the current scope or structure definition. */

```

| Line | Meaning |

| --- | --- |

| 1 | Create a persistent semaphore with initial count zero. |

| 2 | Fragment inside an interrupt callback. |

| 3 | Signal a waiting thread without blocking this callback. |

| 4 | Fragment inside a worker thread. |

| 5 | Repeat the bounded work or application service loop. |

| 6 | Wait for the event under the stated timeout policy. |

| 7 | Perform bounded processing or synchronous bus access. |

| 8 | Close the current scope or structure definition. |

### Explanation

An API’s signature does not tell you whether it may block. Read its contract and the implementation’s supported context. Synchronous I2C transfers commonly wait for completion and belong in thread context. A GPIO callback or UART interrupt callback should perform bounded work and hand longer processing to a thread.

Use a semaphore to signal that work is needed, a message queue to preserve individual items, or a work item for deferred processing. Each has different loss and coalescing behavior. A semaphore with a maximum count of one represents “something needs service,” not a complete history of every edge.

A mutex is suitable for thread-owned shared state and transactions. Do not take a blocking mutex from an ISR. A spinlock protects very short critical sections but must not surround sleeping or blocking bus operations. volatile does not provide mutual exclusion, atomicity or a message-passing protocol.

Think about queue overflow before it occurs. If a UART receives faster than a parser consumes, choose whether to drop bytes, reject complete frames, apply flow control or increase buffering. Silently ignoring a failed queue insertion can transform a valid command into a different corrupted command.

Review question

Why is a successful callback registration insufficient evidence of a correct design? Because callback context, buffer lifetime, overflow policy and concurrent access still determine correctness. Registering the function only establishes where events will be delivered.



## 15. Power management and device lifecycle

A device pointer can remain valid while its hardware is suspended.

### Source listing 1 (c)

```c

/* Conceptual control flow; use only with a documented PM contract. */
ret = pm_device_runtime_get(dev); /* Acquire a runtime PM usage reference before access. */
if (ret < 0) { /* Handle the negative error before using the result. */
    return ret; /* Return the result to the caller without hiding errors. */
} /* Close the current scope or structure definition. */
ret = perform_documented_operation(dev); /* Pass these arguments to the operation shown here. */
int pm_ret = pm_device_runtime_put(dev); /* Release the runtime PM reference after the operation. */
return ret < 0 ? ret : pm_ret; /* Return the result to the caller without hiding errors. */

```

| Line | Meaning |

| --- | --- |

| 1 | Conceptual control flow; use only with a documented PM contract. |

| 2 | Acquire a runtime PM usage reference before access. |

| 3 | Handle the negative error before using the result. |

| 4 | Return the result to the caller without hiding errors. |

| 5 | Close the current scope or structure definition. |

| 6 | Pass these arguments to the operation shown here. |

| 7 | Release the runtime PM reference after the operation. |

| 8 | Return the result to the caller without hiding errors. |

### Explanation

Initialization success and current power state are related but different. A driver can exist and have initialized correctly while its hardware is suspended. Runtime power management adds usage counting and transitions when the driver and platform support it. Do not assume device_is_ready() automatically resumes a suspended peripheral [R17].

If an API requires the caller to manage runtime PM, balance every successful get with a put on all exit paths. If the driver manages PM internally, do not add a second ownership scheme without understanding its contract. A leaked usage count wastes power; a premature put can suspend hardware during an active transfer.

This fragment is not part of the complete TMP102 example. That example omits PM intentionally so that initialization, I2C communication and sensor dispatch remain visible. A production driver would need defined suspend/resume behavior, register restoration and interaction with shared supply ownership.

Dynamic initialization is another distinct feature. Some configurations support deferred initialization, but obtaining a device pointer is not itself an initialization request. Check the selected Zephyr version’s lifecycle APIs rather than assuming a general-purpose constructor/destructor model.

Experiment design

Measure current and wake-up latency only after a stable functional baseline exists. Record whether the bus controller, sensor and board supply each remain active. A low-power sensor mode does little if the MCU or debug interface dominates consumption.

Checkpoint

You should now be able to explain device identity, private state, API dispatch, initialization order, readiness and power state as separate concepts. The next section shows where the configuration for those device instances originates.



## 16. What Devicetree describes

Devicetree describes the fixed hardware topology used to build the image.

### Additional teaching fragment (dts)

```dts

/ { /* Open the named node or property scope. */
    aliases { ambient-temp = &room_sensor; }; /* Define application-facing hardware role names. */
}; /* Close this Devicetree scope. */

```

| Line | Meaning |

| --- | --- |

| 1 | Open the named node or property scope. |

| 2 | Define application-facing hardware role names. |

| 3 | Close this Devicetree scope. |

### Explanation

Devicetree is a structured description of hardware. Its nodes represent controllers, connected components, memory regions and other resources. Properties record addresses, interrupt routing, pin connections and compatible hardware types. The hierarchy carries meaning: an I2C target is normally a child of its bus controller [R2, R3].

In Zephyr’s ordinary build flow, DTS sources and overlays are processed into generated definitions used by C code. This is why DT_PROP() can provide a compile-time constant and why a change to an overlay requires rebuilding firmware. Devicetree is not interpreted as application C code at runtime.

A board file normally includes an SoC description and then enables and connects the peripherals present on that board. An application overlay changes only what the application needs: for example, adding an external sensor to an existing controller. Reusing the board’s established pin configuration is preferable to copying an entire board DTS into the application.

Three useful questions

• What hardware exists? Inspect the SoC and board nodes.

• Which hardware is enabled for this build? Inspect the final zephyr.dts.

• Which software will instantiate it? Inspect bindings, Kconfig and driver source.

An overlay can describe a sensor that is physically absent. The build system validates structure and binding requirements, not your breadboard wiring. Similarly, a correct schematic does not prove that the overlay selected the right controller.

Worked example

If temperature@48 is nested beneath an enabled I2C node, reg = <0x48> describes its target address on that bus. It is not a CPU register address. The same property name under a memory-mapped controller can describe an address region instead. The parent bus context determines how to interpret it.

Exercise

Open your generated zephyr.dts and locate the console, a GPIO controller and an I2C controller. Identify which facts came from the SoC description and which were added by the board.



## 17. Read DTS syntax confidently

A node label identifies a node in source. A property describes one part of that node.

### Source listing 1 (dts)

```dts

/ { /* Open the named node or property scope. */
    aliases { /* Define application-facing hardware role names. */
        ambient-temp = &room_sensor; /* Let the application select this temperature node by role. */
    }; /* Close this Devicetree scope. */
}; /* Close this Devicetree scope. */

&i2c_bus_label { /* Modify an existing node using its actual source label. */
    status = "okay"; /* Enable this node in the generated hardware description. */
    room_sensor: temperature@48 { /* Open the named node or property scope. */
        compatible = "ti,tmp102"; /* Select the driver family and matching binding. */
        reg = <0x48>; /* Describe the child address in its parent bus space. */
        status = "okay"; /* Enable this node in the generated hardware description. */
    }; /* Close this Devicetree scope. */
}; /* Close this Devicetree scope. */

```

| Line | Meaning |

| --- | --- |

| 1 | Open the named node or property scope. |

| 2 | Define application-facing hardware role names. |

| 3 | Let the application select this temperature node by role. |

| 4 | Close this Devicetree scope. |

| 5 | Close this Devicetree scope. |

| 6 | Modify an existing node using its actual source label. |

| 7 | Enable this node in the generated hardware description. |

| 8 | Open the named node or property scope. |

| 9 | Select the driver family and matching binding. |

| 10 | Describe the child address in its parent bus space. |

| 11 | Enable this node in the generated hardware description. |

| 12 | Close this Devicetree scope. |

| 13 | Close this Devicetree scope. |

### Explanation

A DTS node has a name, optional unit address, optional labels, properties and children. Semicolons terminate properties and node definitions. Angle brackets contain integer cells; double quotes contain strings; square brackets contain raw byte values.

This is an adaptation template. Replace i2c_bus_label with a real existing controller label. The example illustrates a production compatible string; the educational custom driver later uses a different compatible so the two drivers cannot claim the same node.

room_sensor is a node label. temperature is the node name. @48 is the unit address. compatible identifies the hardware programming interface used for binding matching. reg supplies the address value. These fields are related but are not interchangeable.

The root node is written as /. A reference such as &i2c_bus_label reopens an already labeled node and modifies it. It does not create a new C variable. Braces nest the sensor beneath the controller, which establishes the bus relationship used by I2C_DT_SPEC_GET().

DTS preprocessing allows includes and symbolic constants. Include the appropriate dt-bindings header for flags instead of copying unexplained numeric values. A flag macro documents intention and avoids mixing values from unrelated namespaces.

Common syntax mistakes

A missing semicolon can produce an error on the following line. A misspelled node label produces an unresolved reference. An address written as "0x48" is a string rather than an integer cell and can violate the binding’s expected type.



## 18. Node labels aliases paths and chosen roles

Use an alias for an application role and chosen for a system role.

### Source listing 1 (c)

```c

#define A DT_NODELABEL(room_sensor) /* Select a node by its DTS source label. */
#define B DT_ALIAS(ambient_temp) /* Select the application role using a normalized alias token. */
#define C DT_CHOSEN(zephyr_console) /* Select the node assigned to this system role. */
#define D DT_PATH(leds, led_0) /* Select the node by its normalized path components. */

```

| Line | Meaning |

| --- | --- |

| 1 | Select a node by its DTS source label. |

| 2 | Select the application role using a normalized alias token. |

| 3 | Select the node assigned to this system role. |

| 4 | Select the node by its normalized path components. |

### Explanation

A node label is a source-level name attached to a node. An alias is a property under /aliases that points to a node. A chosen entry selects a node for a system role. A path identifies a node by its place in the hierarchy. Choose the form that expresses your intent.

These are node identifiers, not C strings. A and B can resolve to the same node even though they use different naming mechanisms. D is sensitive to the exact node hierarchy and is often less portable than a board alias.

For reusable application code, an alias such as ambient-temp lets each board overlay choose a different physical sensor without changing the application source. The application asks for its role. The board integration selects the hardware that fulfills the role.

A chosen property such as zephyr,console has framework meaning. Inventing a chosen property does not automatically make a subsystem use it. Custom application aliases are usually clearer for application-specific selections unless an existing subsystem defines an appropriate chosen contract.

Do not confuse a node label with the historical label string property. A DTS node label appears before a colon; a label property is a string inside the node. device_get_binding() works with device names, not arbitrary node labels. Prefer current Devicetree macros for fixed selection.

Exercise

Add a second alias pointing at the same LED node. Build an application that uses either alias and compare the resulting GPIO specification. Then move only one alias to another LED. Explain why no driver implementation change is needed.



## 19. Properties and their types

The binding determines the meaning and type of each property.

### Source listing 1 (dts)

```dts

/* Illustrative properties, requiring an appropriate binding. */
example { /* Open the named node or property scope. */
    sample-period-ms = <250>; /* Assign the property using the binding’s expected type. */
    channel-names = "ambient", "board"; /* Assign the property using the binding’s expected type. */
    calibration = [01 7f a0]; /* Assign the property using the binding’s expected type. */
    wakeup-source; /* Open the named node or property scope. */
}; /* Close this Devicetree scope. */

```

| Line | Meaning |

| --- | --- |

| 1 | Illustrative properties, requiring an appropriate binding. |

| 2 | Open the named node or property scope. |

| 3 | Assign the property using the binding’s expected type. |

| 4 | Assign the property using the binding’s expected type. |

| 5 | Assign the property using the binding’s expected type. |

| 6 | Open the named node or property scope. |

| 7 | Close this Devicetree scope. |

### Explanation

A property’s syntax describes its encoded value, and its binding describes its intended type and meaning. Common types include int, array, string, string-array, boolean, phandle and phandle-array. A boolean is true by being present; it is not written as a C-style assignment to true.

The binding must declare the relevant properties if driver macros expect generated accessors for them. Adding an arbitrary property to DTS does not guarantee every desired DT_PROP() expansion will exist or have the meaning you intended.

Use DT_PROP(node, sample_period_ms) for a required scalar property and DT_PROP_OR(node, property, fallback) when a documented optional default is appropriate. Defaults should represent meaningful hardware assumptions. A guessed default pin number can hide a wiring mistake; it is often better to require the property and fail the build.

A property value may be syntactically valid but semantically wrong. A bus clock value can exceed what a target or board routing supports. A GPIO flag can reverse the logical meaning of a button. Bindings catch some mistakes, but electrical constraints and datasheet requirements still need review.

Practical classification

Fixed wiring, addresses and interrupt polarity belong naturally in hardware description. A retry policy, cloud reporting interval or user alarm threshold often belongs in application configuration instead. Keeping this boundary clear makes the same hardware description reusable across several applications.

Exercise

Write one integer, one boolean and one phandle property in a scratch overlay, then explain which C macro family would consume each. Do not add unsupported properties to production bindings merely to make an example compile.



## 20. Addresses sizes and the reg property

reg describes an address in the parent bus address space.

### Source listing 1 (dts)

```dts

/* Simplified memory-mapped example, not RW612 addresses. */
soc { /* Open the named node or property scope. */
    #address-cells = <1>; /* Specify how many cells encode a child address. */
    #size-cells = <1>; /* Specify how many cells encode a child range size. */
    demo@40001000 { /* Open the named node or property scope. */
        reg = <0x40001000 0x1000>; /* Describe the child address in its parent bus space. */
    }; /* Close this Devicetree scope. */
}; /* Close this Devicetree scope. */

```

| Line | Meaning |

| --- | --- |

| 1 | Simplified memory-mapped example, not RW612 addresses. |

| 2 | Open the named node or property scope. |

| 3 | Specify how many cells encode a child address. |

| 4 | Specify how many cells encode a child range size. |

| 5 | Open the named node or property scope. |

| 6 | Describe the child address in its parent bus space. |

| 7 | Close this Devicetree scope. |

| 8 | Close this Devicetree scope. |

### Source listing 2 (dts)

```dts

/* Simplified I2C child representation. */
&i2c_bus_label { /* Modify an existing node using its actual source label. */
    #address-cells = <1>; /* Specify how many cells encode a child address. */
    #size-cells = <0>; /* Specify how many cells encode a child range size. */
    temperature@48 { reg = <0x48>; }; /* Describe the child address in its parent bus space. */
}; /* Close this Devicetree scope. */

```

| Line | Meaning |

| --- | --- |

| 1 | Simplified I2C child representation. |

| 2 | Modify an existing node using its actual source label. |

| 3 | Specify how many cells encode a child address. |

| 4 | Specify how many cells encode a child range size. |

| 5 | Describe the child address in its parent bus space. |

| 6 | Close this Devicetree scope. |

### Explanation

The meaning of reg comes from the parent bus. A memory-mapped peripheral typically uses address and size cells. An I2C target normally uses its bus address. The parent’s #address-cells and #size-cells determine how many cells belong to each portion.

The second fragment is structural illustration only; a usable sensor also needs its compatible and binding. The unit address should agree with the first address in reg under the relevant naming rules. Writing temperature@49 with reg = <0x48> makes the description misleading even if some build paths tolerate it.

DT_REG_ADDR() retrieves a node’s address according to generated data. For an I2C target that value is a target address, not a CPU pointer. Do not cast it to volatile uint32_t * and dereference it. Use the bus API to communicate with the target.

Conversely, a memory-mapped controller driver may use the address through Zephyr’s MMIO mechanisms and architecture-specific mapping support. Applications should normally avoid direct register access when a subsystem driver owns the peripheral.

Review question

Why is the same C macro name insufficient to tell whether an address is directly dereferenceable? Because the bus context and driver contract determine the address space. An address is meaningful only within that context.



## 21. Interrupts clocks and resource references

Interrupt and clock properties refer to provider-specific resources.

### Source listing 1 (c)

```c

/* Driver-side fragments; actual bindings determine validity. */
#define IRQ_NUM DT_IRQN(DT_DRV_INST(0)) /* Define this compile-time name or instance-generation macro. */
#define IRQ_PRIO DT_IRQ(DT_DRV_INST(0), priority) /* Define this compile-time name or instance-generation macro. */

```

| Line | Meaning |

| --- | --- |

| 1 | Driver-side fragments; actual bindings determine validity. |

| 2 | Define this compile-time name or instance-generation macro. |

| 3 | Define this compile-time name or instance-generation macro. |

### Explanation

A controller may need an interrupt line, a clock source and reset control before any transfer is possible. Devicetree expresses these relationships through properties such as interrupts, interrupt-parent, clocks and resets. Their cell layouts are defined by the referenced controller’s binding, not by a universal fixed format.

Never copy an interrupt tuple from another SoC solely because both devices are ARM-based. A tuple may encode an interrupt number, priority and trigger information differently. Likewise, clock cells may contain an index, bus selector or vendor-specific encoding.

These macros illustrate extracting an interrupt number and a named interrupt cell. They are not portable replacement code for every controller. The actual driver may use instance macros, IRQ_CONNECT(), an IRQ configuration callback and vendor clock APIs.

Clock frequency and bus frequency are different. An I2C clock-frequency property requests the serial bus rate, while the peripheral’s source clock may run much faster. The controller driver computes divider values from the source clock. Wrong source-clock setup can make a nominal 100 kHz request produce the wrong waveform.

Debugging sequence

If a controller is ready but no transfer completes, inspect clock enablement and pinctrl before assuming the sensor protocol is wrong. If interrupts never arrive, inspect the IRQ number, enable state and peripheral interrupt flags. If they arrive continuously, determine which status condition must be acknowledged.

Exercise

Find the clock and interrupt properties for the selected UART in your generated DTS. Follow each phandle to its provider and read that provider’s binding. Write down the meaning of every cell instead of treating the tuple as an opaque magic number.



## 22. Phandles and specifier arrays

A phandle selects a provider. The following cells describe its resource.

### Source listing 1 (dts)

```dts

/* Generic example only; gpio0 and pin 7 are placeholders. */
reset-gpios = <&gpio0 7 GPIO_ACTIVE_LOW>; /* Assign the property using the binding’s expected type. */

```

| Line | Meaning |

| --- | --- |

| 1 | Generic example only; gpio0 and pin 7 are placeholders. |

| 2 | Assign the property using the binding’s expected type. |

### Source listing 2 (c)

```c

/* Consumer fragment with a valid reset-gpios binding. */
static const struct gpio_dt_spec reset = /* Keep fixed configuration in persistent, read-only storage. */
    GPIO_DT_SPEC_GET(DT_NODELABEL(my_device), reset_gpios); /* Extract controller, pin and polarity from Devicetree. */

```

| Line | Meaning |

| --- | --- |

| 1 | Consumer fragment with a valid reset-gpios binding. |

| 2 | Keep fixed configuration in persistent, read-only storage. |

| 3 | Extract controller, pin and polarity from Devicetree. |

### Explanation

A phandle refers to another node. A phandle-array combines a reference with provider-defined cells. GPIO properties commonly use a controller reference, a pin number and flags. The consumer binding and provider binding together define the relationship.

Here the GPIO controller provides the pin namespace. Pin 7 means a pin within that controller, not necessarily connector pin 7 or package ball 7. The active-low flag describes logical assertion: an active reset corresponds to a low electrical level.

The resulting specification keeps the controller, pin and flags together. This is safer than independently copying values into three unrelated variables and later forgetting which flags belong to which pin.

For an array containing several GPIO entries, use the indexed accessor for the correct element and document the ordering. If the hardware has named signals, distinct properties such as reset-gpios and irq-gpios can be more readable than a single unnamed list, provided the binding follows the relevant conventions.

A missing provider object and an invalid specifier are different failures. A bad cell count is typically a Devicetree validation problem. A valid GPIO specification referencing a controller whose driver is absent can become a link or readiness problem.

Exercise

Trace a button’s gpios property to its GPIO controller. Identify the controller node, pin number and active level. Then predict gpio_pin_get_dt() when the electrical input is low. Your answer must account for GPIO_ACTIVE_LOW rather than equating logical one with high voltage.



## 23. Bindings connect hardware description to meaning

A YAML binding turns properties into a typed hardware contract.

### Source listing 1 (yaml)

```yaml

# dts/bindings/sensor/techdhaba,tmp102-training.yaml
# dts/bindings/sensor/techdhaba,tmp102-training.yaml
# Private teaching compatible, not an upstream vendor claim.
# Private teaching compatible, not an upstream vendor claim.
# Describe the hardware contract in readable words.
description: TMP102 normal mode training implementation
# Match this binding to the exact DTS compatible string.
compatible: "techdhaba,tmp102-training"
# Inherit standard I2C target properties.
include: i2c-device.yaml

```

| Line | Meaning |

| --- | --- |

| 1 | dts/bindings/sensor/techdhaba,tmp102-training.yaml |

| 2 | Private teaching compatible, not an upstream vendor claim. |

| 3 | Describe the hardware contract in readable words. |

| 4 | Match this binding to the exact DTS compatible string. |

| 5 | Inherit standard I2C target properties. |

### Explanation

A binding is a YAML schema that documents and validates a class of nodes. The compatible string selects the relevant hardware description, while properties specify required values and types. Reusable includes such as i2c-device.yaml supply common bus-device rules [R4].

This is the binding used by the complete project. It intentionally adds no invented tuning properties. The inherited I2C rules supply the target address requirement. The teaching driver supports only the documented subset described on page 64.

A binding does not itself compile a driver. It enables meaningful generation and validation of node properties. A separate driver source must define the matching DT_DRV_COMPAT token and instantiate device objects. Kconfig and CMake must include that source.

For a real reusable upstream binding, follow Zephyr’s vendor-prefix and binding review conventions. The techdhaba prefix here is local training material; it should not be presented as an already registered upstream prefix. A project may need local vendor-prefix metadata or a registered prefix when promoted beyond the training workspace.

Schema design exercise

Suppose a device supports a hardware-selectable sample rate. Decide whether it is fixed board wiring, a boot configuration property or a runtime sensor attribute. Do not add a Devicetree property merely because it is convenient to read with DT_PROP(). The public interface should reflect the hardware and intended lifecycle.

Failure analysis

If DT_PROP() expands to an undefined generated macro, inspect the matched binding and property spelling first. A node that appears in zephyr.dts is not proof that the expected binding matched or generated the accessor you intended.



## 24. Why ambient temp becomes ambient_temp in C

DTS names use hyphens. C access macros use normalized identifiers.

### Source listing 1 (dts)

```dts

/ { /* Open the named node or property scope. */
    aliases { /* Define application-facing hardware role names. */
        ambient-temp = &room_sensor; /* Let the application select this temperature node by role. */
    }; /* Close this Devicetree scope. */
}; /* Close this Devicetree scope. */

```

| Line | Meaning |

| --- | --- |

| 1 | Open the named node or property scope. |

| 2 | Define application-facing hardware role names. |

| 3 | Let the application select this temperature node by role. |

| 4 | Close this Devicetree scope. |

| 5 | Close this Devicetree scope. |

### Source listing 2 (c)

```c

#define TEMP_NODE DT_ALIAS(ambient_temp) /* Select the application role using a normalized alias token. */
/* Correct: an identifier token, not a quoted string. */
const struct device *temp = DEVICE_DT_GET(TEMP_NODE); /* Obtain the linked device object selected by this node. */

```

| Line | Meaning |

| --- | --- |

| 1 | Select the application role using a normalized alias token. |

| 2 | Correct: an identifier token, not a quoted string. |

| 3 | Obtain the linked device object selected by this node. |

### Explanation

DTS names can contain characters that are unsuitable inside C preprocessor identifiers. Zephyr’s C-facing Devicetree macros use normalized tokens. Hyphens become underscores; punctuation in compatible strings is normalized similarly. This happens during build-time macro generation and naming, not through a runtime conversion function.

DT_ALIAS("ambient-temp") is wrong because the macro expects a token used to construct another identifier, not a C string. DT_ALIAS(ambient-temp) is also wrong because C sees a subtraction-like token sequence rather than one identifier.

The same principle applies to property names. A property named sample-period-ms is consumed as sample_period_ms. A compatible string “vendor,example-sensor” commonly maps to DT_DRV_COMPAT vendor_example_sensor. Node labels are already convenient source identifiers, so choose clear labels that do not depend on elaborate punctuation.

Normalization does not change the hardware identity. The generated macro still points to the node selected by the original DTS alias. The alias, node label, device name and C variable can all have different spellings while referring to the same device instance.

Worked exercise

Given aliases { board-status = &led_node; }; write the C node identifier. Answer: DT_ALIAS(board_status). Then obtain a GPIO specification with GPIO_DT_SPEC_GET(DT_ALIAS(board_status), gpios), assuming the selected node has a valid gpios property.

Debugging technique

Search the generated header for ambient_temp. This makes the transformation visible and helps distinguish a spelling error from an overlay that was never included in the build.



## 25. Select the right Devicetree macro

Select the node first, then select the property or runtime device you need.

### Source listing 1 (c)

```c

#include <zephyr/devicetree.h> /* Import zephyr/devicetree.h declarations. */
#include <zephyr/sys/util.h> /* Import zephyr/sys/util.h declarations. */

#define TEMP_NODE DT_ALIAS(ambient_temp) /* Select the application role using a normalized alias token. */
BUILD_ASSERT(DT_NODE_HAS_STATUS(TEMP_NODE, okay), /* Reject an invalid hardware assumption at build time. */
             "Enable the ambient-temp sensor alias"); /* Complete the current declaration or update the shown state. */

```

| Line | Meaning |

| --- | --- |

| 1 | Import zephyr/devicetree.h declarations. |

| 2 | Import zephyr/sys/util.h declarations. |

| 3 | Select the application role using a normalized alias token. |

| 4 | Reject an invalid hardware assumption at build time. |

| 5 | Complete the current declaration or update the shown state. |

### Explanation

Different macros answer different questions. Keep selection, property extraction and device-object access separate. A node identifier is the starting point; a property macro reads configuration; a device macro references a driver instance [R5].

Use compile-time assertions when the application requires hardware to exist. A clear diagnostic is better than a long generated-macro error.

This assertion checks node status. It does not prove that a sensor driver is linked or that the sensor is present. Follow it with DEVICE_DT_GET() and a runtime readiness check when using the sensor API.

Optional hardware requires a different design. Use status/existence checks to conditionally compile optional features, or use an appropriate OR_NULL macro where its documented semantics fit. Do not turn every missing required device into NULL and silently continue; that hides integration errors.

Exercise

For an LED, explain why GPIO_DT_SPEC_GET() is usually the useful accessor. For an I2C sensor accessed through the sensor subsystem, explain why DEVICE_DT_GET() selects the sensor device rather than merely its bus.



## 26. Overlays modify the application hardware view

An overlay changes the next firmware build. It does not edit a running device.

### Source listing 1 (dts)

```dts

/* Adaptation template: use an existing controller label. */
&i2c_bus_label { /* Modify an existing node using its actual source label. */
    status = "okay"; /* Enable this node in the generated hardware description. */
    clock-frequency = <100000>; /* Request a 100 kHz I2C bus frequency. */
    room_sensor: temperature@48 { /* Open the named node or property scope. */
        compatible = "ti,tmp102"; /* Select the driver family and matching binding. */
        reg = <0x48>; /* Describe the child address in its parent bus space. */
    }; /* Close this Devicetree scope. */
}; /* Close this Devicetree scope. */

/ { /* Open the named node or property scope. */
    aliases { ambient-temp = &room_sensor; }; /* Define application-facing hardware role names. */
}; /* Close this Devicetree scope. */

```

| Line | Meaning |

| --- | --- |

| 1 | Adaptation template: use an existing controller label. |

| 2 | Modify an existing node using its actual source label. |

| 3 | Enable this node in the generated hardware description. |

| 4 | Request a 100 kHz I2C bus frequency. |

| 5 | Open the named node or property scope. |

| 6 | Select the driver family and matching binding. |

| 7 | Describe the child address in its parent bus space. |

| 8 | Close this Devicetree scope. |

| 9 | Close this Devicetree scope. |

| 10 | Open the named node or property scope. |

| 11 | Define application-facing hardware role names. |

| 12 | Close this Devicetree scope. |

### Explanation

An overlay is a Devicetree source fragment applied to the board description during the build. It can enable a controller, replace a property, add a child device, add an alias or remove a property. It is not a runtime plug-in and is not automatically applied to already-flashed firmware.

Reopening the controller changes its final properties without duplicating the full SoC node. Adding the child describes an external component. Adding the alias lets the application remain independent of the controller’s physical instance name.

When overlays assign the same property repeatedly, later applied values can replace earlier ones. Treat overlay order as part of the build configuration and inspect the merged output. Avoid scattering conflicting assignments across many files because the final result becomes difficult to explain.

Deletion syntax exists, such as /delete-property/ property-name; within a node, but use it deliberately. Removing a required property can invalidate the node’s binding. Disabling a peripheral that shares pins may be clearer than deleting arbitrary properties from it.

Practical rule

Change only what the application owns. If the board already provides correct controller pinctrl and clock setup, preserve it. If a different connector requires new pins, verify the board schematic and SoC pin functions before adding a pinctrl state.

Exercise

Change only clock-frequency, rebuild and compare the final node. Confirm that the change appears in zephyr.dts before measuring SCL. A changed source overlay is not evidence that the build selected it.



## 27. Overlay selection and build reproducibility

An explicit overlay path and pristine build make hardware experiments reproducible.

### Source listing 1 (sh)

```sh

# Line 1: Build in an isolated directory using the selected board.
# Line 2: Continue the command with its board, path or search arguments.
# Line 3: Pass this exact overlay list to CMake.
west build -p always -d build/temp \
  -b frdm_rw612/rw612 /path/to/temp_app -- \
  -DDTC_OVERLAY_FILE=/path/to/temp_app/app.overlay

```

Shell note: the table below explains each physical line. Copy the original command without inserting comments between backslash continuations.

```sh

west build -p always -d build/temp \
  -b frdm_rw612/rw612 /path/to/temp_app -- \
  -DDTC_OVERLAY_FILE=/path/to/temp_app/app.overlay

```

| Line | Meaning |

| --- | --- |

| 1 | Build in an isolated directory using the selected board. |

| 2 | Continue the command with its board, path or search arguments. |

| 3 | Pass this exact overlay list to CMake. |

### Source listing 2 (sh)

```sh

# Line 1: Build in an isolated directory using the selected board.
# Line 2: Continue the command with its board, path or search arguments.
# Line 3: Pass this exact overlay list to CMake.
west build -p always -d build/lab \
  -b frdm_rw612/rw612 /path/to/app -- \
  '-DDTC_OVERLAY_FILE=base.overlay;lab.overlay'

```

Shell note: the table below explains each physical line. Copy the original command without inserting comments between backslash continuations.

```sh

west build -p always -d build/lab \
  -b frdm_rw612/rw612 /path/to/app -- \
  '-DDTC_OVERLAY_FILE=base.overlay;lab.overlay'

```

| Line | Meaning |

| --- | --- |

| 1 | Build in an isolated directory using the selected board. |

| 2 | Continue the command with its board, path or search arguments. |

| 3 | Pass this exact overlay list to CMake. |

### Explanation

Zephyr can discover overlays from application and board-specific locations, and it can accept an explicit DTC_OVERLAY_FILE. Discovery rules depend on board qualifiers and build settings. For a teaching experiment, an explicit path makes the selected overlay easy to audit [R2, R6].

DTC_OVERLAY_FILE may contain a semicolon-separated list of overlays. Quote the value so the shell does not interpret semicolons. EXTRA_DTC_OVERLAY_FILE can append additional overlays in supported versions. Read the build log to confirm the actual files and order.

Relative paths must resolve as intended by the build system. Absolute paths are useful while debugging; repository-relative, documented project layouts are better for a reusable team project. Do not keep machine-specific home-directory paths in shared build instructions.

CMake caches configuration. If you switch applications, boards or overlay selections, use a pristine build or a new build directory. A stale build can make a correct overlay appear ineffective and can produce source-directory mismatch errors unrelated to the code itself.

Evidence to retain

Save the command line, selected overlay log lines and final zephyr.dts. This lets another engineer reconstruct the exact hardware description. Merely emailing app.overlay is insufficient when a second overlay or board revision changed the final values.

Exercise

Apply two overlays that set different UART speeds. Predict the final speed from the logged order, then verify the generated tree. Restore a known working configuration before continuing with hardware tests.



## 28. Pin control is different from GPIO

Pinctrl selects pad functions. GPIO configures and accesses a digital pin.

### Source listing 1 (dts)

```dts

/* Structural template only: labels must exist for your SoC. */
&uart_bus_label { /* Modify an existing node using its actual source label. */
    status = "okay"; /* Enable this node in the generated hardware description. */
    pinctrl-0 = <&verified_uart_pins>; /* Reference a verified SoC pin-mux configuration. */
    pinctrl-names = "default"; /* Name the normal pinctrl state. */
    current-speed = <115200>; /* Select the default UART baud rate. */
}; /* Close this Devicetree scope. */

```

| Line | Meaning |

| --- | --- |

| 1 | Structural template only: labels must exist for your SoC. |

| 2 | Modify an existing node using its actual source label. |

| 3 | Enable this node in the generated hardware description. |

| 4 | Reference a verified SoC pin-mux configuration. |

| 5 | Name the normal pinctrl state. |

| 6 | Select the default UART baud rate. |

| 7 | Close this Devicetree scope. |

### Explanation

Pin control selects the peripheral function and electrical configuration of pads. GPIO reads or drives a pad as a general-purpose signal. A UART TX pad must be routed to the UART peripheral; configuring it as a GPIO output does not make UART bytes appear there [R7].

A controller often references a named default pinctrl state. Some drivers also support a sleep state for low-power operation. The contents of the state are SoC-specific, so copying pinmux values from STM32, Nordic or another NXP family is unsafe.

verified_uart_pins must be defined using the correct SoC binding and pin functions. This fragment is deliberately not presented as a complete FRDM-RW612 pin assignment. For that board, start from its checked-in DTS and pinctrl file, then verify connector routing against the schematic.

Pin conflicts are a system problem. Two enabled peripherals can request the same pad, or a board-level jumper can connect a pad to another function. A successful build does not necessarily detect every electrical conflict. Write down which peripheral owns each external signal.

Debugging method

If a UART driver returns success but the expected header pin is silent, inspect pinctrl and the actual connector. If an I2C line stays low, check pull-ups, external devices and pin function. If GPIO reads never change, verify that another peripheral has not taken control of the pad.

Exercise

Create a signal mapping with columns for connector pin, schematic net, SoC pad, controller signal and DTS pinctrl entry. This mapping is the bridge between software names and physical probes.



## 29. Apply the model to FRDM RW612

Use the board DTS and schematic together before choosing external signals.

### Source listing 1 (sh)

```sh

# Line 1: Search the named source or generated artifact for evidence.
# Line 2: Continue the command with its board, path or search arguments.
# Line 3: Search the named source or generated artifact for evidence.
# Line 4: Continue the command with its board, path or search arguments.
rg -n 'aliases|chosen|led0|sw0|uart|i2c' \
  boards/nxp/frdm_rw612
rg -n 'gpio|pinctrl|flexcomm' \
  boards/nxp/frdm_rw612

```

Shell note: the table below explains each physical line. Copy the original command without inserting comments between backslash continuations.

```sh

rg -n 'aliases|chosen|led0|sw0|uart|i2c' \
  boards/nxp/frdm_rw612
rg -n 'gpio|pinctrl|flexcomm' \
  boards/nxp/frdm_rw612

```

| Line | Meaning |

| --- | --- |

| 1 | Search the named source or generated artifact for evidence. |

| 2 | Continue the command with its board, path or search arguments. |

| 3 | Search the named source or generated artifact for evidence. |

| 4 | Continue the command with its board, path or search arguments. |

### Explanation

The FRDM-RW612 provides an RW612 application MCU, board LEDs, a user interface and external expansion connections. Official Zephyr board documentation identifies the current target as frdm_rw612/rw612 and documents the debug/console connection [R8]. Your local board files remain the exact source for the firmware you build.

Do not assume that the device has two general-purpose application CPUs available for Zephyr SMP simply because the chip contains radio processing cores. Application CPU topology, radio firmware and device peripherals are different architectural concerns. This manual treats the ordinary RW612 Zephyr application target as the application MCU environment.

Inspect the board before choosing names.

Run these searches from your Zephyr source root. Use rg --files boards/nxp/frdm_rw612 to discover the exact filenames in your version. Board paths and split files can evolve.

For portable exercises, prefer DT_ALIAS(led0) and DT_ALIAS(sw0) after confirming they exist. For UART, inspect the chosen console and determine whether it is already owned by logging or shell code. For an external I2C sensor, identify a controller whose signals are actually exposed and configured on the intended connector.

Hardware boundary

The TMP102 used later is an external sensor for the driver lesson. This manual does not claim that the FRDM-RW612 has an onboard TMP102. The board’s internal temperature measurement facilities, if used, require their own documented driver and channel configuration.

Checkpoint

Before wiring, record the board revision, connector pins, voltage level, bus label and pinctrl group. Do not infer connector pin numbers from a GPIO controller’s local pin index.



## 30. Overlay laboratory with aliases

Application aliases let portable source select board-specific hardware.

### Source listing 1 (dts)

```dts

/* app.overlay — adaptation template */
/ { /* Open the named node or property scope. */
    aliases { /* Define application-facing hardware role names. */
        training-led = &verified_led_node; /* Assign the property using the binding’s expected type. */
        training-button = &verified_button_node; /* Assign the property using the binding’s expected type. */
    }; /* Close this Devicetree scope. */
}; /* Close this Devicetree scope. */

```

| Line | Meaning |

| --- | --- |

| 1 | app.overlay — adaptation template |

| 2 | Open the named node or property scope. |

| 3 | Define application-facing hardware role names. |

| 4 | Assign the property using the binding’s expected type. |

| 5 | Assign the property using the binding’s expected type. |

| 6 | Close this Devicetree scope. |

| 7 | Close this Devicetree scope. |

### Source listing 2 (c)

```c

/* Consumer fragments after adapting the overlay. */
static const struct gpio_dt_spec led = /* Keep fixed configuration in persistent, read-only storage. */
    GPIO_DT_SPEC_GET(DT_ALIAS(training_led), gpios); /* Extract controller, pin and polarity from Devicetree. */
static const struct gpio_dt_spec button = /* Keep fixed configuration in persistent, read-only storage. */
    GPIO_DT_SPEC_GET(DT_ALIAS(training_button), gpios); /* Extract controller, pin and polarity from Devicetree. */

```

| Line | Meaning |

| --- | --- |

| 1 | Consumer fragments after adapting the overlay. |

| 2 | Keep fixed configuration in persistent, read-only storage. |

| 3 | Extract controller, pin and polarity from Devicetree. |

| 4 | Keep fixed configuration in persistent, read-only storage. |

| 5 | Extract controller, pin and polarity from Devicetree. |

### Explanation

This exercise teaches overlay mechanics without guessing raw GPIO numbers. First build a board sample and locate the actual LED and button node labels. Then add application aliases pointing to those existing nodes. The only names you adapt are verified labels from your board source.

The aliases add an application vocabulary without changing the underlying wiring. The existing nodes continue to provide the correct controller, pin and polarity. This is a safer first exercise than inventing a new gpio-leds subtree with unverified pins.

Build, inspect zephyr.dts and search for training-led. Then inspect the generated header for training_led. You should be able to explain both spellings and show that they resolve to the same hardware node.

Next, change only the training-led alias to another board LED, if one is available. Keep the C source unchanged. The output should move to the selected LED after rebuilding and flashing. If it does not, check the selected overlay and flash build directory before changing the GPIO code.

Review questions

What happens if the referenced node label does not exist? What happens if the selected node exists but has no gpios property? What happens if the GPIO controller’s driver is disabled? These are three distinct integration errors with different evidence.

Completion criterion

You can demonstrate a hardware selection change entirely through the overlay and explain why the generic GPIO application did not require a new driver.



## 31. Inspect the generated build artifacts

The generated DTS and .config show what the build actually selected.

### Source listing 1 (sh)

```sh

# Line 1: Search the named source or generated artifact for evidence.
# Line 2: Continue the command with its board, path or search arguments.
# Line 3: Search the named source or generated artifact for evidence.
# Line 4: Continue the command with its board, path or search arguments.
# Line 5: Search the named source or generated artifact for evidence.
# Line 6: Continue the command with its board, path or search arguments.
rg -n 'ambient-temp|temperature@48|status' \
  build/temp/zephyr/zephyr.dts
rg -n 'ambient_temp|tmp102_training' \
  build/temp/zephyr/include/generated/zephyr/devicetree_generated.h
rg -n 'CONFIG_I2C|CONFIG_SENSOR|CONFIG_TD_TMP102' \
  build/temp/zephyr/.config

```

Shell note: the table below explains each physical line. Copy the original command without inserting comments between backslash continuations.

```sh

rg -n 'ambient-temp|temperature@48|status' \
  build/temp/zephyr/zephyr.dts
rg -n 'ambient_temp|tmp102_training' \
  build/temp/zephyr/include/generated/zephyr/devicetree_generated.h
rg -n 'CONFIG_I2C|CONFIG_SENSOR|CONFIG_TD_TMP102' \
  build/temp/zephyr/.config

```

| Line | Meaning |

| --- | --- |

| 1 | Search the named source or generated artifact for evidence. |

| 2 | Continue the command with its board, path or search arguments. |

| 3 | Search the named source or generated artifact for evidence. |

| 4 | Continue the command with its board, path or search arguments. |

| 5 | Search the named source or generated artifact for evidence. |

| 6 | Continue the command with its board, path or search arguments. |

### Explanation

The merged Devicetree is the hardware description the build actually used. The generated header is the macro interface the C compiler sees. The final .config is the resolved software feature selection. The map file and executable show which symbols survived linking.

Search paths must match your actual -d directory. Do not edit generated files to repair the build; changes will be overwritten. Fix the source overlay, binding, Kconfig or driver definition that produced them.

A useful evidence chain is: alias resolves to sensor node; sensor node has the expected compatible and address; parent bus is enabled; driver Kconfig is enabled; driver source compiles; instance symbol exists; initialization returns success; application transfer succeeds. Each step answers a narrower question than “does it work?”

Dependency ordinals may appear in generated symbol names and linker errors. They are build-specific identifiers, not stable hardware numbers. Use the generated header’s node ordering information to map an ordinal back to its node in that build.

Experiment

Disable the sensor node and rebuild. Compare the DTS, generated macros and linker behavior. Then restore it and disable only the custom driver’s Kconfig symbol. Explain why the node can remain in the tree while its device object disappears.

Checkpoint

You should be able to locate a configuration mistake without attaching a debugger. Build artifacts are often the fastest way to resolve a Devicetree or source-selection problem.



## 32. Diagnose Devicetree failures by stage

Locate the first failing stage before changing code or wires.

### Additional teaching fragment (sh)

```sh

# Line 1: Search the named source or generated artifact for evidence.
# Line 2: Search the named source or generated artifact for evidence.
# Line 3: Search the named source or generated artifact for evidence.
rg -n 'ambient-temp|temperature@48' build/temp/zephyr/zephyr.dts
rg -n 'CONFIG_I2C|CONFIG_SENSOR' build/temp/zephyr/.config
rg -n 'td_tmp102.c' build/temp/compile_commands.json

```

Shell note: the table below explains each physical line. Copy the original command without inserting comments between backslash continuations.

```sh

rg -n 'ambient-temp|temperature@48' build/temp/zephyr/zephyr.dts
rg -n 'CONFIG_I2C|CONFIG_SENSOR' build/temp/zephyr/.config
rg -n 'td_tmp102.c' build/temp/compile_commands.json

```

| Line | Meaning |

| --- | --- |

| 1 | Search the named source or generated artifact for evidence. |

| 2 | Search the named source or generated artifact for evidence. |

| 3 | Search the named source or generated artifact for evidence. |

### Explanation

Do not treat every generated-macro error as a mysterious compiler problem. Classify the failure by the earliest stage that reports it. A parser error, binding error, C preprocessing error, linker error and runtime failure imply different causes [R6].

A valid node with status = "okay" does not guarantee that a driver allocates a device for it. Grouping and descriptive nodes often do not have their own device object. Confirm that you are requesting the correct node, especially for GPIO consumers.

When an overlay appears ignored, perform a pristine build and inspect the log for the selected file. If a source-directory mismatch appears, use a new build directory rather than trying to fix DTS syntax. These errors arise before the intended hardware experiment begins.

Worked diagnosis

An application uses DEVICE_DT_GET(DT_ALIAS(ambient_temp)) and the linker reports a missing device symbol. Check that ambient-temp points to the sensor, that the compatible matches the driver, that the driver source is built, and that DT_INST_FOREACH_STATUS_OKAY expands for that node. Checking SDA voltage is premature until the firmware links.

Exercise

Create one intentional typo in an alias and one intentional disabled driver configuration in separate builds. Save the first meaningful error from each. Explain why the fixes belong in different files.



## 33. GPIO logical values and electrical levels

Logical GPIO values include polarity. Raw values represent electrical levels.

### Source listing 1 (c)

```c

int state = gpio_pin_get_dt(&button); /* Read logical input state, accounting for polarity. */
if (state < 0) { /* Check this condition before taking the following path. */
    return state; /* Return the result to the caller without hiding errors. */
} /* Close the current scope or structure definition. */
if (state == 1) { /* Check this condition before taking the following path. */
    /* Button is logically active. */
} /* Close the current scope or structure definition. */

```

| Line | Meaning |

| --- | --- |

| 1 | Read logical input state, accounting for polarity. |

| 2 | Check this condition before taking the following path. |

| 3 | Return the result to the caller without hiding errors. |

| 4 | Close the current scope or structure definition. |

| 5 | Check this condition before taking the following path. |

| 6 | Button is logically active. |

| 7 | Close the current scope or structure definition. |

### Explanation

GPIO APIs separate logical assertion from physical voltage. For an active-high signal, logical one corresponds to a high electrical level. For an active-low signal, logical one corresponds to a low electrical level. The Devicetree flags carry this polarity into the _dt helpers [R9].

An active-low LED is illuminated when its output is low. gpio_pin_set_dt(&led, 1) requests the active state, so the helper handles the inversion. Writing raw port values bypasses that logical interpretation and requires you to reason about electrical levels explicitly.

Input values follow the same idea. An active-low button pulled high when released can return logical zero when released and logical one when pressed through gpio_pin_get_dt(). This makes application logic easier to read across different boards.

Do not interpret a negative return code as a pressed button. gpio_pin_get_dt() returns a nonnegative state on success and a negative error on failure. Code such as if (gpio_pin_get_dt(&button)) is wrong because an error is also nonzero.

Exercise

For an active-low reset line, predict the physical voltage after gpio_pin_set_dt(&reset, 1). Then explain why replacing the helper with a raw high write would reverse the intended reset state.



## 34. Build a GPIO specification

A GPIO specification combines controller, local pin number and flags.

### Source listing 1 (c)

```c

#include <zephyr/kernel.h> /* Import zephyr/kernel.h declarations. */
#include <zephyr/device.h> /* Import zephyr/device.h declarations. */
#include <zephyr/devicetree.h> /* Import zephyr/devicetree.h declarations. */
#include <zephyr/drivers/gpio.h> /* Import zephyr/drivers/gpio.h declarations. */
#include <errno.h> /* Import errno.h declarations. */

static const struct gpio_dt_spec led = /* Keep fixed configuration in persistent, read-only storage. */
    GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios); /* Extract controller, pin and polarity from Devicetree. */
static const struct gpio_dt_spec button = /* Keep fixed configuration in persistent, read-only storage. */
    GPIO_DT_SPEC_GET(DT_ALIAS(sw0), gpios); /* Extract controller, pin and polarity from Devicetree. */

```

| Line | Meaning |

| --- | --- |

| 1 | Import zephyr/kernel.h declarations. |

| 2 | Import zephyr/device.h declarations. |

| 3 | Import zephyr/devicetree.h declarations. |

| 4 | Import zephyr/drivers/gpio.h declarations. |

| 5 | Import errno.h declarations. |

| 6 | Keep fixed configuration in persistent, read-only storage. |

| 7 | Extract controller, pin and polarity from Devicetree. |

| 8 | Keep fixed configuration in persistent, read-only storage. |

| 9 | Extract controller, pin and polarity from Devicetree. |

### Source listing 2 (c)

```c

if (!gpio_is_ready_dt(&led) || !gpio_is_ready_dt(&button)) { /* Check the GPIO controller before using the pin. */
    return -ENODEV; /* Report that a required device is unavailable. */
} /* Close the current scope or structure definition. */

```

| Line | Meaning |

| --- | --- |

| 1 | Check the GPIO controller before using the pin. |

| 2 | Report that a required device is unavailable. |

| 3 | Close the current scope or structure definition. |

### Explanation

A gpio_dt_spec binds a controller device, local pin index and Devicetree flags. It is the natural application representation of a GPIO consumer. The consumer node can be an LED, button or a peripheral’s reset signal; the controller device performs the operation.

These declarations assume led0 and sw0 exist in the selected board tree. They are shared by the GPIO examples that follow. If your board uses different aliases, adapt an overlay rather than replacing the source with hard-coded port and pin numbers.

Check both referenced controllers before configuration. The LED and button may be on the same controller or different ones. gpio_is_ready_dt() does not configure the pin; it only checks the controller’s readiness.

Keep specifications static const when wiring does not change. This communicates lifetime and avoids accidentally modifying polarity or pin selection at runtime. Do not cast away const to repurpose the same object for another pin.

Review question

Why does the specification contain a device pointer to the GPIO controller rather than a pointer to the LED node? Because the LED node contributes wiring data, while the GPIO controller driver implements configuration, reads, writes and interrupts.

Experiment

Print led.port->name and led.pin after initialization. Compare them with zephyr.dts and the schematic. The controller-local pin number should agree with the DTS specifier, not necessarily with the external connector’s printed pin number.



## 35. Configure GPIO direction and initial state

Configure a safe initial logical output before the first write.

### Source listing 1 (c)

```c

int ret = gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE); /* Apply pin direction and combine Devicetree flags. */
if (ret < 0) { /* Handle the negative error before using the result. */
    return ret; /* Return the result to the caller without hiding errors. */
} /* Close the current scope or structure definition. */
ret = gpio_pin_configure_dt(&button, GPIO_INPUT); /* Apply pin direction and combine Devicetree flags. */
if (ret < 0) { /* Handle the negative error before using the result. */
    return ret; /* Return the result to the caller without hiding errors. */
} /* Close the current scope or structure definition. */

```

| Line | Meaning |

| --- | --- |

| 1 | Apply pin direction and combine Devicetree flags. |

| 2 | Handle the negative error before using the result. |

| 3 | Return the result to the caller without hiding errors. |

| 4 | Close the current scope or structure definition. |

| 5 | Apply pin direction and combine Devicetree flags. |

| 6 | Handle the negative error before using the result. |

| 7 | Return the result to the caller without hiding errors. |

| 8 | Close the current scope or structure definition. |

### Explanation

Configure a pin before using it. An output should start in a defined state, especially for reset, chip-select and power-enable signals. GPIO_OUTPUT_INACTIVE expresses a logical inactive state and works with polarity flags when used through gpio_pin_configure_dt().

The helper combines the Devicetree flags with the requested operation flags. Pull-up or pull-down settings may already be supplied by the board description. Do not blindly add both an internal pull and an external resistor assumption; inspect the board wiring and controller’s supported electrical options.

A floating input can alternate unpredictably and mimic software bugs. A button circuit normally establishes a stable released level through a pull resistor. Debounce solves mechanical transitions around a press or release; it does not solve an electrically floating input.

Output glitches matter. If a control signal must remain inactive during boot, the board’s reset defaults, pinctrl configuration and driver initialization sequence all contribute. A later gpio_pin_set_dt() cannot undo a harmful pulse that occurred before the application started.

Error handling

A controller may reject unsupported configuration flags. Preserve the error code and report which pin failed. Do not continue into a polling loop after configuration failure, because later readings will be difficult to interpret.

Exercise

Configure an LED initially inactive, delay one second, then assert it. Observe whether any earlier flash occurs at reset. If it does, investigate reset and boot configuration separately from the application’s first GPIO call.



## 36. Complete polling button application

Detect a sampled transition so a held button does not repeatedly toggle.

### Source listing 1 (c)

```c

#include <zephyr/kernel.h> /* Import zephyr/kernel.h declarations. */
#include <zephyr/drivers/gpio.h> /* Import zephyr/drivers/gpio.h declarations. */
#include <zephyr/sys/printk.h> /* Import zephyr/sys/printk.h declarations. */

static const struct gpio_dt_spec led = /* Keep fixed configuration in persistent, read-only storage. */
    GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios); /* Extract controller, pin and polarity from Devicetree. */
static const struct gpio_dt_spec button = /* Keep fixed configuration in persistent, read-only storage. */
    GPIO_DT_SPEC_GET(DT_ALIAS(sw0), gpios); /* Extract controller, pin and polarity from Devicetree. */

int main(void) /* Declare the local value, buffer or state used below. */
{ /* Begin the function or control-flow body. */
    if (!gpio_is_ready_dt(&led) || !gpio_is_ready_dt(&button)) { /* Check the GPIO controller before using the pin. */
        printk("GPIO controller not ready\n"); /* Print the diagnostic or measurement in thread context. */
        return 0; /* Return the result to the caller without hiding errors. */
    } /* Close the current scope or structure definition. */
    int ret = gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE); /* Apply pin direction and combine Devicetree flags. */
    if (ret == 0) ret = gpio_pin_configure_dt(&button, GPIO_INPUT); /* Apply pin direction and combine Devicetree flags. */
    if (ret < 0) { printk("configure: %d\n", ret); return 0; } /* Print the diagnostic or measurement in thread context. */
    int previous = gpio_pin_get_dt(&button); /* Read logical input state, accounting for polarity. */
    if (previous < 0) return 0; /* Handle the negative error before using the result. */
    for (;;) { /* Repeat the bounded work or application service loop. */
        int now = gpio_pin_get_dt(&button); /* Read logical input state, accounting for polarity. */
        if (now < 0) { printk("read: %d\n", now); return 0; } /* Print the diagnostic or measurement in thread context. */
        if (now == 1 && previous == 0) { /* Check this condition before taking the following path. */
            ret = gpio_pin_toggle_dt(&led); /* Toggle the selected output and preserve its error status. */
            if (ret < 0) { printk("toggle: %d\n", ret); return 0; } /* Print the diagnostic or measurement in thread context. */
        } /* Close the current scope or structure definition. */
        previous = now; /* Complete the current declaration or update the shown state. */
        k_msleep(10); /* Sleep in thread context and let other threads run. */
    } /* Close the current scope or structure definition. */
} /* Close the current scope or structure definition. */

```

| Line | Meaning |

| --- | --- |

| 1 | Import zephyr/kernel.h declarations. |

| 2 | Import zephyr/drivers/gpio.h declarations. |

| 3 | Import zephyr/sys/printk.h declarations. |

| 4 | Keep fixed configuration in persistent, read-only storage. |

| 5 | Extract controller, pin and polarity from Devicetree. |

| 6 | Keep fixed configuration in persistent, read-only storage. |

| 7 | Extract controller, pin and polarity from Devicetree. |

| 8 | Declare the local value, buffer or state used below. |

| 9 | Begin the function or control-flow body. |

| 10 | Check the GPIO controller before using the pin. |

| 11 | Print the diagnostic or measurement in thread context. |

| 12 | Return the result to the caller without hiding errors. |

| 13 | Close the current scope or structure definition. |

| 14 | Apply pin direction and combine Devicetree flags. |

| 15 | Apply pin direction and combine Devicetree flags. |

| 16 | Print the diagnostic or measurement in thread context. |

| 17 | Read logical input state, accounting for polarity. |

| 18 | Handle the negative error before using the result. |

| 19 | Repeat the bounded work or application service loop. |

| 20 | Read logical input state, accounting for polarity. |

| 21 | Print the diagnostic or measurement in thread context. |

| 22 | Check this condition before taking the following path. |

| 23 | Toggle the selected output and preserve its error status. |

| 24 | Print the diagnostic or measurement in thread context. |

| 25 | Close the current scope or structure definition. |

| 26 | Complete the current declaration or update the shown state. |

| 27 | Sleep in thread context and let other threads run. |

| 28 | Close the current scope or structure definition. |

| 29 | Close the current scope or structure definition. |

### Explanation

This complete src/main.c toggles led0 only on a sampled inactive-to-active transition of sw0. It is intentionally the simplest edge-detection example; the next page adds stable-state debounce. Use the minimal CMakeLists.txt and GPIO prj.conf from page 14.

Holding the button does not repeatedly toggle the LED because previous becomes one. Releasing the button updates previous to zero, preparing for the next press. A button already held at startup is treated as the initial state rather than a new press.

Mechanical bounce can still produce multiple sampled transitions. Increasing the sleep interval is not a rigorous debounce method and can miss short presses. Measure the behavior, then replace the loop with the stable-state algorithm on page 38.



## 37. Debounce by accepting a stable state

Accept a new button state only after it remains stable long enough.

### Source listing 1 (c)

```c

/* Replace the polling state setup and loop from page 37. */
int stable = gpio_pin_get_dt(&button); /* Read logical input state, accounting for polarity. */
if (stable < 0) return 0; /* Handle the negative error before using the result. */
int candidate = stable; /* Declare the local value, buffer or state used below. */
int64_t changed_at = k_uptime_get(); /* Read elapsed boot time in milliseconds. */
for (;;) { /* Repeat the bounded work or application service loop. */
    int sample = gpio_pin_get_dt(&button); /* Read logical input state, accounting for polarity. */
    if (sample < 0) { /* Handle the negative error before using the result. */
        printk("button read: %d\n", sample); /* Print the diagnostic or measurement in thread context. */
        return 0; /* Return the result to the caller without hiding errors. */
    } /* Close the current scope or structure definition. */
    int64_t now = k_uptime_get(); /* Read elapsed boot time in milliseconds. */
    if (sample != candidate) { /* Check this condition before taking the following path. */
        candidate = sample; /* Complete the current declaration or update the shown state. */
        changed_at = now; /* Complete the current declaration or update the shown state. */
    } /* Close the current scope or structure definition. */
    if (candidate != stable && now - changed_at >= 30) { /* Check this condition before taking the following path. */
        stable = candidate; /* Complete the current declaration or update the shown state. */
        if (stable == 1) { /* Check this condition before taking the following path. */
            int rc = gpio_pin_toggle_dt(&led); /* Toggle the selected output and preserve its error status. */
            if (rc < 0) { printk("toggle: %d\n", rc); return 0; } /* Print the diagnostic or measurement in thread context. */
        } /* Close the current scope or structure definition. */
    } /* Close the current scope or structure definition. */
    k_msleep(5); /* Sleep in thread context and let other threads run. */
} /* Close the current scope or structure definition. */

```

| Line | Meaning |

| --- | --- |

| 1 | Replace the polling state setup and loop from page 37. |

| 2 | Read logical input state, accounting for polarity. |

| 3 | Handle the negative error before using the result. |

| 4 | Declare the local value, buffer or state used below. |

| 5 | Read elapsed boot time in milliseconds. |

| 6 | Repeat the bounded work or application service loop. |

| 7 | Read logical input state, accounting for polarity. |

| 8 | Handle the negative error before using the result. |

| 9 | Print the diagnostic or measurement in thread context. |

| 10 | Return the result to the caller without hiding errors. |

| 11 | Close the current scope or structure definition. |

| 12 | Read elapsed boot time in milliseconds. |

| 13 | Check this condition before taking the following path. |

| 14 | Complete the current declaration or update the shown state. |

| 15 | Complete the current declaration or update the shown state. |

| 16 | Close the current scope or structure definition. |

| 17 | Check this condition before taking the following path. |

| 18 | Complete the current declaration or update the shown state. |

| 19 | Check this condition before taking the following path. |

| 20 | Toggle the selected output and preserve its error status. |

| 21 | Print the diagnostic or measurement in thread context. |

| 22 | Close the current scope or structure definition. |

| 23 | Close the current scope or structure definition. |

| 24 | Sleep in thread context and let other threads run. |

| 25 | Close the current scope or structure definition. |

### Explanation

A useful software debounce algorithm tracks a candidate state and the time when it last changed. Accept the candidate only after it has remained unchanged for a chosen interval. Toggle only when the accepted state changes from inactive to active.

Thirty milliseconds is a teaching choice, not a universal switch specification. Choose a value based on measured bounce and user-interface latency requirements. The algorithm also debounces release, which prevents a short release bounce from immediately enabling another press event.

A press shorter than the stability interval may be ignored by design. That is acceptable for many human buttons but unsuitable for pulse counting. For an encoder or timing input, use hardware capture, an appropriate counter peripheral or a carefully designed interrupt path.

Test cases

Press slowly, hold for several seconds, release slowly, tap rapidly and start the firmware while holding the button. Record the expected number of toggles. A good test checks behavior at boundaries rather than only confirming that one ordinary press works.



## 38. GPIO interrupts and callback lifetime

A registered callback object must outlive every possible invocation.

### Source listing 1 (c)

```c

static struct gpio_callback button_cb; /* Complete the current declaration or update the shown state. */
K_SEM_DEFINE(button_event, 0, 1); /* Create a persistent semaphore with initial count zero. */

static void button_isr(const struct device *port, /* Declare a private helper or callback function. */
                       struct gpio_callback *cb, /* Complete the current declaration or update the shown state. */
                       gpio_port_pins_t pins) /* Declare the local value, buffer or state used below. */
{ /* Begin the function or control-flow body. */
    ARG_UNUSED(port); /* Explicitly mark callback arguments that are unused. */
    ARG_UNUSED(cb); /* Explicitly mark callback arguments that are unused. */
    if (pins & BIT(button.pin)) { /* Check this condition before taking the following path. */
        k_sem_give(&button_event); /* Signal a waiting thread without blocking this callback. */
    } /* Close the current scope or structure definition. */
} /* Close the current scope or structure definition. */

```

| Line | Meaning |

| --- | --- |

| 1 | Complete the current declaration or update the shown state. |

| 2 | Create a persistent semaphore with initial count zero. |

| 3 | Declare a private helper or callback function. |

| 4 | Complete the current declaration or update the shown state. |

| 5 | Declare the local value, buffer or state used below. |

| 6 | Begin the function or control-flow body. |

| 7 | Explicitly mark callback arguments that are unused. |

| 8 | Explicitly mark callback arguments that are unused. |

| 9 | Check this condition before taking the following path. |

| 10 | Signal a waiting thread without blocking this callback. |

| 11 | Close the current scope or structure definition. |

| 12 | Close the current scope or structure definition. |

### Explanation

Interrupt mode avoids repeatedly polling an input, but it does not eliminate bounce or concurrency. Configure the pin, create a persistent callback object, register it, and then enable the interrupt. GPIO_INT_EDGE_TO_ACTIVE expresses the logical transition into the active state.

The callback object must remain alive while registered. A local automatic struct gpio_callback inside an initialization function would become invalid after the function returns. Static storage or a long-lived driver data structure is appropriate.

The pins argument is a mask of reported pins, not a single pin number. Test it with BIT(button.pin). Registering a mask for one pin reduces unrelated callbacks, but checking the mask still documents the intended event source.

Keep the ISR short. Do not perform blocking I2C operations, sleep for debounce or print long messages there. Signal a worker and return. Logging can itself involve buffering, locks or UART output, so excessive ISR diagnostics can change timing and obscure the fault being investigated.

Event semantics

A binary semaphore coalesces multiple interrupts while one event is pending. This can be useful for “service the button” but is not a precise edge counter. If every edge matters, use a counter or queue sized and synchronized for the expected event rate.

Exercise

Explain why a button that generates five bounce edges might result in one semaphore wakeup, several wakeups or one wakeup followed by another later. Scheduling and semaphore saturation affect the observed behavior.



## 39. Register and enable a GPIO interrupt

Install the callback before enabling the interrupt.

### Source listing 1 (c)

```c

static int setup_button_interrupt(void) /* Declare a private helper or callback function. */
{ /* Begin the function or control-flow body. */
    if (!gpio_is_ready_dt(&button)) return -ENODEV; /* Check the GPIO controller before using the pin. */
    int ret = gpio_pin_configure_dt(&button, GPIO_INPUT); /* Apply pin direction and combine Devicetree flags. */
    if (ret < 0) return ret; /* Handle the negative error before using the result. */
    gpio_init_callback(&button_cb, button_isr, BIT(button.pin)); /* Initialize the persistent callback and its pin mask. */
    ret = gpio_add_callback(button.port, &button_cb); /* Register the callback with its GPIO controller. */
    if (ret < 0) return ret; /* Handle the negative error before using the result. */
    ret = gpio_pin_interrupt_configure_dt( /* Select and enable the requested interrupt mode. */
        &button, GPIO_INT_EDGE_TO_ACTIVE); /* Complete the current declaration or update the shown state. */
    if (ret < 0) { /* Handle the negative error before using the result. */
        gpio_remove_callback(button.port, &button_cb); /* Remove the callback after setup fails or during teardown. */
    } /* Close the current scope or structure definition. */
    return ret; /* Return the result to the caller without hiding errors. */
} /* Close the current scope or structure definition. */

```

| Line | Meaning |

| --- | --- |

| 1 | Declare a private helper or callback function. |

| 2 | Begin the function or control-flow body. |

| 3 | Check the GPIO controller before using the pin. |

| 4 | Apply pin direction and combine Devicetree flags. |

| 5 | Handle the negative error before using the result. |

| 6 | Initialize the persistent callback and its pin mask. |

| 7 | Register the callback with its GPIO controller. |

| 8 | Handle the negative error before using the result. |

| 9 | Select and enable the requested interrupt mode. |

| 10 | Complete the current declaration or update the shown state. |

| 11 | Handle the negative error before using the result. |

| 12 | Remove the callback after setup fails or during teardown. |

| 13 | Close the current scope or structure definition. |

| 14 | Return the result to the caller without hiding errors. |

| 15 | Close the current scope or structure definition. |

### Explanation

This setup fragment continues page 39 and assumes the GPIO specifications from page 35. The callback must be installed before interrupts are enabled. Return-code checks identify whether configuration, registration or interrupt mode failed.

A worker can wait for button_event and perform application work. This fragment deliberately does not claim to provide complete debounce. Adding a fixed sleep after each event is a lockout policy; it may suppress some bounce but does not prove that the signal became stable.

For teardown, disable the interrupt before removing the callback and releasing its storage. Consider an in-flight callback or queued work item before freeing related state. Static application examples avoid dynamic lifetime problems, but reusable drivers must define them.

Edge versus level

An edge interrupt reports a transition. A level interrupt can remain asserted until the input condition is removed. If a level-triggered interrupt is repeatedly enabled without servicing the source, the CPU can be trapped in repeated interrupt handling. Select the mode that matches the hardware signal and driver protocol.

Experiment

Use a logic analyzer to compare raw button transitions with worker messages. The GPIO interrupt hardware sees edges; your application sees scheduled processing later. Measure both latency and bounce instead of assuming one callback equals one human press.



## 40. Defer button processing with delayed work

Both-edge rescheduling implements a quiet-period policy in thread context.

### Source listing 1 (c)

```c

/* Fragments: specifications and configured GPIOs are assumed. */
static int accepted; /* Complete the current declaration or update the shown state. */
static void debounce_work(struct k_work *work) /* Declare a private helper or callback function. */
{ /* Begin the function or control-flow body. */
    ARG_UNUSED(work); /* Explicitly mark callback arguments that are unused. */
    int value = gpio_pin_get_dt(&button); /* Read logical input state, accounting for polarity. */
    if (value < 0) { printk("read failed: %d\n", value); return; } /* Print the diagnostic or measurement in thread context. */
    if (value != accepted) { /* Check this condition before taking the following path. */
        accepted = value; /* Complete the current declaration or update the shown state. */
        if (value == 1) { /* Check this condition before taking the following path. */
            int rc = gpio_pin_toggle_dt(&led); /* Toggle the selected output and preserve its error status. */
            if (rc < 0) printk("toggle failed: %d\n", rc); /* Print the diagnostic or measurement in thread context. */
        } /* Close the current scope or structure definition. */
    } /* Close the current scope or structure definition. */
} /* Close the current scope or structure definition. */
K_WORK_DELAYABLE_DEFINE(debounce, debounce_work); /* Create persistent delayed work bound to its handler. */

static void edge_isr(const struct device *port, /* Declare a private helper or callback function. */
                     struct gpio_callback *cb, /* Complete the current declaration or update the shown state. */
                     gpio_port_pins_t pins) /* Declare the local value, buffer or state used below. */
{ /* Begin the function or control-flow body. */
    ARG_UNUSED(port); ARG_UNUSED(cb); /* Explicitly mark callback arguments that are unused. */
    if (pins & BIT(button.pin)) { /* Check this condition before taking the following path. */
        k_work_reschedule(&debounce, K_MSEC(30)); /* Restart the debounce interval without sleeping in the ISR. */
    } /* Close the current scope or structure definition. */
} /* Close the current scope or structure definition. */

```

| Line | Meaning |

| --- | --- |

| 1 | Fragments: specifications and configured GPIOs are assumed. |

| 2 | Complete the current declaration or update the shown state. |

| 3 | Declare a private helper or callback function. |

| 4 | Begin the function or control-flow body. |

| 5 | Explicitly mark callback arguments that are unused. |

| 6 | Read logical input state, accounting for polarity. |

| 7 | Print the diagnostic or measurement in thread context. |

| 8 | Check this condition before taking the following path. |

| 9 | Complete the current declaration or update the shown state. |

| 10 | Check this condition before taking the following path. |

| 11 | Toggle the selected output and preserve its error status. |

| 12 | Print the diagnostic or measurement in thread context. |

| 13 | Close the current scope or structure definition. |

| 14 | Close the current scope or structure definition. |

| 15 | Close the current scope or structure definition. |

| 16 | Create persistent delayed work bound to its handler. |

| 17 | Declare a private helper or callback function. |

| 18 | Complete the current declaration or update the shown state. |

| 19 | Declare the local value, buffer or state used below. |

| 20 | Begin the function or control-flow body. |

| 21 | Explicitly mark callback arguments that are unused. |

| 22 | Check this condition before taking the following path. |

| 23 | Restart the debounce interval without sleeping in the ISR. |

| 24 | Close the current scope or structure definition. |

| 25 | Close the current scope or structure definition. |

### Explanation

A delayable work item can implement a quiet-period debounce policy. Reschedule it on both edges, then sample the pin after the input has been quiet. This is an alternative to the semaphore example, not code to combine with it unchanged [R19].

Initialize accepted from a successful pin read before enabling GPIO_INT_EDGE_BOTH. Register edge_isr with a persistent callback object. Both-edge observation allows release bounce to restart the quiet interval as well as press bounce.

The work handler runs in thread context but shares the system workqueue with other work unless you create a dedicated queue. Keep its execution short. A slow bus transfer or long sleep can delay unrelated work. For this LED example, the handler performs only a pin read and optional toggle.

Limitations

An edge arriving while the handler executes requires careful reasoning about rescheduling and accepted state. This teaching pattern is suitable for a human button; applications needing strict event ordering should use a dedicated input state machine and tests covering races. Disable interrupts and synchronize pending work during teardown.



## 41. Port operations and GPIO driver internals

Port operations share a controller and use explicit masks and polarity rules.

### Source listing 1 (c)

```c

/* Fragment: mask and values use controller-local bit positions. */
gpio_port_pins_t mask = BIT(2) | BIT(3); /* Declare the local value, buffer or state used below. */
gpio_port_value_t values = BIT(2); /* Declare the local value, buffer or state used below. */
int ret = gpio_port_set_masked_raw(port, mask, values); /* Declare the local value, buffer or state used below. */

```

| Line | Meaning |

| --- | --- |

| 1 | Fragment: mask and values use controller-local bit positions. |

| 2 | Declare the local value, buffer or state used below. |

| 3 | Declare the local value, buffer or state used below. |

| 4 | Declare the local value, buffer or state used below. |

### Explanation

Pin helpers are convenient for individual signals. Port operations manipulate a mask of pins on the same controller and can be useful for parallel outputs. Raw port operations use physical levels; logical pin helpers account for active-low metadata. Do not mix the two models without explicitly converting polarity.

This requests pin 2 high and pin 3 low on one controller. It assumes both pins are configured as outputs and safe to drive. It is not a portable FRDM-RW612 wiring example. Pins on different controllers cannot be updated by one port operation.

Inside a GPIO controller driver, the generic API eventually reaches functions that manipulate hardware registers or a lower-level bus. An on-chip GPIO can often complete quickly through MMIO. An I2C GPIO expander may need a bus transaction and can have different context and latency constraints. “GPIO” does not automatically mean constant-time register access.

The framework defines common GPIO driver config/data prefixes for controller implementations. If writing a real GPIO controller driver, follow those structures and the backend API requirements rather than copying the simpler sensor-driver layout from this manual.

Concurrency

A read-modify-write sequence on a shared output register can lose another writer’s change unless the hardware or driver provides atomic set/clear behavior or appropriate locking. Prefer subsystem operations that preserve unrelated pins and avoid independent raw register access from application code.

Exercise

Explain why toggling a shared output from two threads can produce surprising results even when each individual API call is valid. Define a single owner or an explicit application synchronization policy before using that signal as shared state.



## 42. GPIO laboratory and acceptance criteria

Test press, hold, release, bounce, startup state and error paths.

### Additional teaching fragment (c)

```c

int level = gpio_pin_get_dt(&button); /* Read logical input state, accounting for polarity. */
if (level < 0) { /* Handle the negative error before using the result. */
    printk("GPIO read failed: %d\n", level); /* Print the diagnostic or measurement in thread context. */
} /* Close the current scope or structure definition. */
/* Repeat with released, held and bouncing inputs. */

```

| Line | Meaning |

| --- | --- |

| 1 | Read logical input state, accounting for polarity. |

| 2 | Handle the negative error before using the result. |

| 3 | Print the diagnostic or measurement in thread context. |

| 4 | Close the current scope or structure definition. |

| 5 | Repeat with released, held and bouncing inputs. |

### Explanation

Build the polling application, then add stable-state debounce. Keep the same wiring and aliases so that the only changing variable is the algorithm. Finally, compare the interrupt-based design while preserving the same user-visible behavior.

Acceptance criteria

• One accepted press causes one toggle.

• Holding the button causes no repeated toggles.

• Release does not toggle the LED.

• Startup while pressed follows the documented policy.

• Read/configuration failures are reported rather than treated as presses.

• Active-low wiring requires no inverted application condition.

Record a timestamp for accepted presses in thread context. Compare the number of accepted events with the number of physical presses. Use a logic analyzer when possible to distinguish raw bounce from scheduling delay.

Fault injection

Temporarily select an alias without a gpios property and inspect the build error. Restore it, then change only the active-low flag in a controlled test configuration and predict the behavior before running. Do not modify actual power-enable or reset signals for a polarity experiment.

Architecture review

Draw the actual ownership chain in words: application alias selects a consumer node; the gpios property selects a GPIO controller and pin; the helper converts logical state using flags; the controller driver performs the hardware operation. This explanation should include why the LED child itself is not necessarily a device object.

Extension

Replace the LED with a status output for the later sensor application. Define three states: no valid sample, valid sample below threshold and valid sample above threshold. Use a single application owner for the LED. Avoid allowing both a button ISR and a sensor thread to toggle it independently, because a toggle has no stable meaning when several writers compete.

Checkpoint

You should now be able to write and explain GPIO configuration, logical reads and writes, debounce, callback registration and deferred processing without relying on hard-coded board pin numbers.



## 43. Choose a UART API deliberately

Choose UART by ownership, buffering and driver support.

### Additional teaching fragment (conf)

```conf

# Enable serial support.
CONFIG_SERIAL=y
# Enable the UART IRQ interface when supported.
CONFIG_UART_INTERRUPT_DRIVEN=y
# Use this configuration for the IRQ example only.
# Use this configuration for the IRQ example only.
# The async example uses CONFIG_UART_ASYNC_API instead.
# The async example uses CONFIG_UART_ASYNC_API instead.

```

| Line | Meaning |

| --- | --- |

| 1 | Enable serial support. |

| 2 | Enable the UART IRQ interface when supported. |

| 3 | Use this configuration for the IRQ example only. |

| 4 | The async example uses CONFIG_UART_ASYNC_API instead. |

### Explanation

Zephyr exposes polling, interrupt-driven and asynchronous UART interfaces. They solve different buffering and scheduling problems. A driver may support only a subset, so verify the selected hardware implementation before committing to an API [R10–R12].

uart_poll_in() is nonblocking when no character is available. uart_poll_out() can block while sending a character. A loop that repeatedly polls without sleeping can consume substantial CPU time. A loop that sleeps too long can lose input when hardware buffering fills.

Interrupt-driven code moves data between the hardware FIFO and application buffers in a callback. Parsing belongs in a thread. The application must handle partial FIFO reads/writes and queue overflow.

The asynchronous API reports events such as RX data readiness, buffer requests and TX completion. It is often implemented with DMA, but do not infer “no interrupts” or universal DMA support from the API name. Completion and error signaling still require a defined implementation.

Do not use interrupt-driven and asynchronous callbacks simultaneously on the same UART. They compete for the peripheral’s interrupt and callback machinery. Likewise, a shell or console backend may already own the UART you intend to use.

Selection exercise

For a 20-byte command once per second, polling or interrupt-driven reception may be sufficient. For continuous high-rate binary frames, buffering, flow control and an async-capable driver may be appropriate. Estimate bytes per second and worst-case processing delay before selecting buffer sizes.



## 44. Complete UART polling echo

Polling input can return immediately with no byte. Polling output can block.

### Source listing 1 (c)

```c

#include <zephyr/kernel.h> /* Import zephyr/kernel.h declarations. */
#include <zephyr/device.h> /* Import zephyr/device.h declarations. */
#include <zephyr/drivers/uart.h> /* Import zephyr/drivers/uart.h declarations. */

static const struct device *const uart = /* Keep fixed configuration in persistent, read-only storage. */
    DEVICE_DT_GET(DT_ALIAS(app_uart)); /* Obtain the linked device object selected by this node. */

int main(void) /* Declare the local value, buffer or state used below. */
{ /* Begin the function or control-flow body. */
    if (!device_is_ready(uart)) return 0; /* Check that device initialization succeeded. */
    for (;;) { /* Repeat the bounded work or application service loop. */
        unsigned char ch; /* Declare the local value, buffer or state used below. */
        int ret = uart_poll_in(uart, &ch); /* Try receiving one byte and inspect the return code. */
        if (ret == 0) { /* Continue only when the previous operation succeeded. */
            uart_poll_out(uart, ch); /* Send one byte through the blocking polling interface. */
        } else if (ret == -1) { /* Check this condition before taking the following path. */
            k_msleep(1); /* Sleep in thread context and let other threads run. */
        } else { /* Handle the alternative or successful path. */
            /* Report via a separate diagnostic channel if available. */
            return 0; /* Return the result to the caller without hiding errors. */
        } /* Close the current scope or structure definition. */
    } /* Close the current scope or structure definition. */
} /* Close the current scope or structure definition. */

```

| Line | Meaning |

| --- | --- |

| 1 | Import zephyr/kernel.h declarations. |

| 2 | Import zephyr/device.h declarations. |

| 3 | Import zephyr/drivers/uart.h declarations. |

| 4 | Keep fixed configuration in persistent, read-only storage. |

| 5 | Obtain the linked device object selected by this node. |

| 6 | Declare the local value, buffer or state used below. |

| 7 | Begin the function or control-flow body. |

| 8 | Check that device initialization succeeded. |

| 9 | Repeat the bounded work or application service loop. |

| 10 | Declare the local value, buffer or state used below. |

| 11 | Try receiving one byte and inspect the return code. |

| 12 | Continue only when the previous operation succeeded. |

| 13 | Send one byte through the blocking polling interface. |

| 14 | Check this condition before taking the following path. |

| 15 | Sleep in thread context and let other threads run. |

| 16 | Handle the alternative or successful path. |

| 17 | Report via a separate diagnostic channel if available. |

| 18 | Return the result to the caller without hiding errors. |

| 19 | Close the current scope or structure definition. |

| 20 | Close the current scope or structure definition. |

| 21 | Close the current scope or structure definition. |

### Source listing 2 (dts)

```dts

/* Adaptation template. */
/ { /* Open the named node or property scope. */
    aliases { app-uart = &verified_uart_node; }; /* Define application-facing hardware role names. */
}; /* Close this Devicetree scope. */

```

| Line | Meaning |

| --- | --- |

| 1 | Adaptation template. |

| 2 | Open the named node or property scope. |

| 3 | Define application-facing hardware role names. |

| 4 | Close this Devicetree scope. |

### Explanation

This complete src/main.c echoes received bytes through a UART selected by the application alias app-uart. The overlay must point that alias at a verified UART. Use a dedicated UART or disable conflicting shell/console RX ownership. Enable CONFIG_SERIAL=y in prj.conf.

The code distinguishes “no byte available” from other errors. It does not append line endings or parse commands. A terminal configured for local echo can display every character twice; disable local echo when verifying loopback behavior.

The one-millisecond sleep reduces busy polling but is not a guarantee against receive overrun. At 115200 baud with 8N1 framing, roughly 11,520 bytes per second can arrive continuously. A small hardware FIFO can fill while the application sleeps or another thread runs.

Exercise

Send isolated characters, then a long burst. Compare behavior. If bursts lose data, do not immediately increase thread priority; first calculate buffering capacity and choose a suitable receive architecture.



## 45. UART configuration and line format

Baud, parity, stop bits, data bits and flow control must match the peer.

### Source listing 1 (c)

```c

/* Fragment; enable CONFIG_UART_USE_RUNTIME_CONFIGURE=y. */
struct uart_config cfg = { /* Define the fields used by this structure or instance. */
    .baudrate = 115200, /* Bind the named field to this value or implementation. */
    .parity = UART_CFG_PARITY_NONE, /* Bind the named field to this value or implementation. */
    .stop_bits = UART_CFG_STOP_BITS_1, /* Bind the named field to this value or implementation. */
    .data_bits = UART_CFG_DATA_BITS_8, /* Bind the named field to this value or implementation. */
    .flow_ctrl = UART_CFG_FLOW_CTRL_NONE, /* Bind the named field to this value or implementation. */
}; /* Close the current scope or structure definition. */
int ret = uart_configure(uart, &cfg); /* Request runtime line settings and check support. */
if (ret < 0) { /* Handle the negative error before using the result. */
    /* Unsupported format or runtime configuration must be handled. */
    return ret; /* Return the result to the caller without hiding errors. */
} /* Close the current scope or structure definition. */

```

| Line | Meaning |

| --- | --- |

| 1 | Fragment; enable CONFIG_UART_USE_RUNTIME_CONFIGURE=y. |

| 2 | Define the fields used by this structure or instance. |

| 3 | Bind the named field to this value or implementation. |

| 4 | Bind the named field to this value or implementation. |

| 5 | Bind the named field to this value or implementation. |

| 6 | Bind the named field to this value or implementation. |

| 7 | Bind the named field to this value or implementation. |

| 8 | Close the current scope or structure definition. |

| 9 | Request runtime line settings and check support. |

| 10 | Handle the negative error before using the result. |

| 11 | Unsupported format or runtime configuration must be handled. |

| 12 | Return the result to the caller without hiding errors. |

| 13 | Close the current scope or structure definition. |

### Explanation

A UART connection requires agreement on baud rate, data bits, parity, stop bits and flow control. A Devicetree current-speed property commonly supplies the initial baud rate. Runtime configuration is optional and requires both Kconfig support and a driver implementation.

Reconfiguring a live UART while another subsystem transmits can corrupt traffic. Establish exclusive ownership and an idle state before changing the format. A successful uart_configure() does not update the external terminal’s settings; both ends must be changed consistently.

Physical wiring matters. Connect TX to the peer’s RX, RX to the peer’s TX and share ground. Verify logic voltage compatibility. A TTL/CMOS UART header is not an RS-232 voltage interface. Hardware flow control additionally requires correctly routed RTS/CTS signals and a peer that honors them.

Framing errors usually suggest a format mismatch, clock error or signal-integrity issue. Overrun means received data was not serviced fast enough. These are different problems; log the specific UART error flags when supported rather than labeling every failure “UART not working.”

Exercise

Calculate the approximate useful payload rate for 8N1 at 9600 and 115200 baud. Each byte consumes one start bit, eight data bits and one stop bit, so divide the baud rate by ten before accounting for protocol overhead.



## 46. Interrupt driven UART receive flow

An IRQ callback services the FIFO. A consumer thread parses bytes.

### Source listing 1 (c)

```c

/* Callback structure; the complete RX implementation is on page 48. */
if (!uart_irq_update(dev)) { /* Refresh UART IRQ status before testing event conditions. */
    return; /* Return the result to the caller without hiding errors. */
} /* Close the current scope or structure definition. */
if (uart_irq_rx_ready(dev)) { /* Check whether the receive FIFO needs servicing. */
    /* Read until uart_fifo_read() returns fewer bytes than requested. */
} /* Close the current scope or structure definition. */

```

| Line | Meaning |

| --- | --- |

| 1 | Callback structure; the complete RX implementation is on page 48. |

| 2 | Refresh UART IRQ status before testing event conditions. |

| 3 | Return the result to the caller without hiding errors. |

| 4 | Close the current scope or structure definition. |

| 5 | Check whether the receive FIFO needs servicing. |

| 6 | Read until uart_fifo_read() returns fewer bytes than requested. |

| 7 | Close the current scope or structure definition. |

### Explanation

The UART interrupt callback should update interrupt state, check the relevant condition and drain available receive data. Reading only one byte per callback can leave a level-triggered condition pending or lose data under load. The exact FIFO depth is hardware-dependent.

A robust architecture has three ownership stages: UART hardware receives bytes; the ISR copies them into a bounded queue; a thread consumes bytes and parses frames. This separates short hardware service from potentially slow application logic.

Call FIFO APIs in the context required by the interrupt-driven interface. Do not casually call uart_fifo_read() from an unrelated thread as though it were a generic buffered read function. The documented callback sequence matters.

Queue policy

A byte queue is simple for teaching but may be inefficient for high throughput. A ring buffer can reduce per-byte overhead, provided producer/consumer synchronization and overflow behavior are correct. If a frame is partially dropped, the parser must resynchronize rather than execute a truncated command.

Initialization order

Configure the UART, initialize queues and parser state, register the callback, then enable RX interrupts. Check uart_irq_callback_user_data_set() for unsupported API errors. Merely setting CONFIG_UART_INTERRUPT_DRIVEN=y does not guarantee support in every controller driver.

Exercise

Suppose the queue has 128 bytes and the parser can be delayed for 20 ms. At 115200 8N1, up to about 230 bytes can arrive in that interval. Explain why a 128-byte queue cannot guarantee lossless operation without flow control or a tighter scheduling bound.



## 47. UART receive callback with a bounded queue

A bounded queue needs an observable overflow policy.

### Source listing 1 (c)

```c

#include <zephyr/kernel.h> /* Import zephyr/kernel.h declarations. */
#include <zephyr/drivers/uart.h> /* Import zephyr/drivers/uart.h declarations. */
#include <zephyr/sys/atomic.h> /* Import zephyr/sys/atomic.h declarations. */

K_MSGQ_DEFINE(rxq, sizeof(uint8_t), 128, 1); /* Allocate a persistent bounded queue with copied items. */
static atomic_t dropped; /* Complete the current declaration or update the shown state. */
static const struct device *const uart = /* Keep fixed configuration in persistent, read-only storage. */
    DEVICE_DT_GET(DT_ALIAS(app_uart)); /* Obtain the linked device object selected by this node. */

static void rx_irq(const struct device *dev, void *user) /* Declare a private helper or callback function. */
{ /* Begin the function or control-flow body. */
    ARG_UNUSED(user); /* Explicitly mark callback arguments that are unused. */
    if (!uart_irq_update(dev) || !uart_irq_rx_ready(dev)) return; /* Refresh UART IRQ status before testing event conditions. */
    uint8_t bytes[16]; /* Declare the local value, buffer or state used below. */
    int n; /* Declare the local value, buffer or state used below. */
    do { /* Repeat the bounded work or application service loop. */
        n = uart_fifo_read(dev, bytes, sizeof(bytes)); /* Drain up to the requested number of FIFO bytes. */
        for (int i = 0; i < n; ++i) { /* Repeat the bounded work or application service loop. */
            if (k_msgq_put(&rxq, &bytes[i], K_NO_WAIT) != 0) { /* Copy one item into the queue without waiting in the ISR. */
                atomic_inc(&dropped); /* Count an overflow using an atomic update. */
            } /* Close the current scope or structure definition. */
        } /* Close the current scope or structure definition. */
    } while (n == sizeof(bytes)); /* Repeat the bounded work or application service loop. */
} /* Close the current scope or structure definition. */

int main(void) /* Declare the local value, buffer or state used below. */
{ /* Begin the function or control-flow body. */
    if (!device_is_ready(uart)) return 0; /* Check that device initialization succeeded. */
    int rc = uart_irq_callback_user_data_set(uart, rx_irq, NULL); /* Install the IRQ callback and verify driver support. */
    if (rc < 0) return 0; /* Handle the negative error before using the result. */
    uart_irq_rx_enable(uart); /* Enable RX interrupts after callback registration. */
    for (;;) { /* Repeat the bounded work or application service loop. */
        uint8_t ch; /* Declare the local value, buffer or state used below. */
        k_msgq_get(&rxq, &ch, K_FOREVER); /* Wait for and copy one queued item into local storage. */
        /* Teaching consumer: echo in thread context. */
        uart_poll_out(uart, ch); /* Send one byte through the blocking polling interface. */
    } /* Close the current scope or structure definition. */
} /* Close the current scope or structure definition. */

```

| Line | Meaning |

| --- | --- |

| 1 | Import zephyr/kernel.h declarations. |

| 2 | Import zephyr/drivers/uart.h declarations. |

| 3 | Import zephyr/sys/atomic.h declarations. |

| 4 | Allocate a persistent bounded queue with copied items. |

| 5 | Complete the current declaration or update the shown state. |

| 6 | Keep fixed configuration in persistent, read-only storage. |

| 7 | Obtain the linked device object selected by this node. |

| 8 | Declare a private helper or callback function. |

| 9 | Begin the function or control-flow body. |

| 10 | Explicitly mark callback arguments that are unused. |

| 11 | Refresh UART IRQ status before testing event conditions. |

| 12 | Declare the local value, buffer or state used below. |

| 13 | Declare the local value, buffer or state used below. |

| 14 | Repeat the bounded work or application service loop. |

| 15 | Drain up to the requested number of FIFO bytes. |

| 16 | Repeat the bounded work or application service loop. |

| 17 | Copy one item into the queue without waiting in the ISR. |

| 18 | Count an overflow using an atomic update. |

| 19 | Close the current scope or structure definition. |

| 20 | Close the current scope or structure definition. |

| 21 | Repeat the bounded work or application service loop. |

| 22 | Close the current scope or structure definition. |

| 23 | Declare the local value, buffer or state used below. |

| 24 | Begin the function or control-flow body. |

| 25 | Check that device initialization succeeded. |

| 26 | Install the IRQ callback and verify driver support. |

| 27 | Handle the negative error before using the result. |

| 28 | Enable RX interrupts after callback registration. |

| 29 | Repeat the bounded work or application service loop. |

| 30 | Declare the local value, buffer or state used below. |

| 31 | Wait for and copy one queued item into local storage. |

| 32 | Teaching consumer: echo in thread context. |

| 33 | Send one byte through the blocking polling interface. |

| 34 | Close the current scope or structure definition. |

| 35 | Close the current scope or structure definition. |

### Explanation

This is a complete receive core to combine with the setup on this page. It uses app-uart and requires CONFIG_SERIAL=y and CONFIG_UART_INTERRUPT_DRIVEN=y. Diagnostics should use a separate channel so they do not interfere with the data stream.

This is a bounded teaching receiver, not a lossless protocol stack. Observe dropped with a debugger or separate telemetry. A production parser must discard/resynchronize affected frames after overflow. The echo consumer can itself block, so sustained input near the line rate needs a carefully measured buffering strategy.



## 48. Interrupt driven UART transmit flow

Consume only the number of bytes the UART FIFO accepted.

### Source listing 1 (c)

```c

/* Algorithm fragment; queue ownership and locking are omitted. */
if (uart_irq_tx_ready(dev)) { /* Check whether the TX FIFO can accept data. */
    size_t available = tx_queue_contiguous_bytes(); /* Declare the local value, buffer or state used below. */
    if (available == 0) { /* Check this condition before taking the following path. */
        uart_irq_tx_disable(dev); /* Disable TX interrupts when no queued data remains. */
    } else { /* Handle the alternative or successful path. */
        int sent = uart_fifo_fill(dev, tx_queue_pointer(), available); /* Write only what fits and use the accepted byte count. */
        if (sent > 0) tx_queue_consume((size_t)sent); /* Check this condition before taking the following path. */
    } /* Close the current scope or structure definition. */
} /* Close the current scope or structure definition. */

```

| Line | Meaning |

| --- | --- |

| 1 | Algorithm fragment; queue ownership and locking are omitted. |

| 2 | Check whether the TX FIFO can accept data. |

| 3 | Declare the local value, buffer or state used below. |

| 4 | Check this condition before taking the following path. |

| 5 | Disable TX interrupts when no queued data remains. |

| 6 | Handle the alternative or successful path. |

| 7 | Write only what fits and use the accepted byte count. |

| 8 | Check this condition before taking the following path. |

| 9 | Close the current scope or structure definition. |

| 10 | Close the current scope or structure definition. |

### Explanation

Transmit interrupts indicate that the hardware can accept more data. The callback should fill the FIFO from queued bytes, advance by the number actually accepted and disable the TX interrupt when no data remains. Leaving TX interrupts enabled with an empty queue can cause an interrupt storm.

The tx_queue_* names are pseudocode, not Zephyr APIs. They make the ownership contract explicit: obtain a stable contiguous region, let the UART accept some bytes, and consume exactly that count. Do not remove the entire region when the FIFO accepted only part of it.

A race exists between a producer adding bytes and the ISR deciding to disable TX interrupts. Protect the queue state and the enable/disable transition with a suitable short critical section or a proven single-producer/single-consumer design. Never hold a spinlock while performing blocking operations.

“FIFO accepted” and “wire transmission complete” are different milestones. The final byte may still be in the shift register after the software queue becomes empty. This matters for half-duplex direction control and power transitions. Use the appropriate completion mechanism rather than guessing a delay.

Exercise

Transmit a buffer larger than the FIFO, instrument accepted byte counts and prove that all bytes are consumed exactly once. Then enqueue a second message precisely as the first finishes. This boundary test is more revealing than sending one short string at startup.



## 49. Asynchronous UART events and buffers

The async event defines which region is valid and when a buffer changes ownership.

### Additional teaching fragment (c)

```c

/* Callback fragment: inspect only the valid RX region. */
if (evt->type == UART_RX_RDY) { /* Check this condition before taking the following path. */
    const uint8_t *p = evt->data.rx.buf + evt->data.rx.offset; /* Complete the current declaration or update the shown state. */
    size_t count = evt->data.rx.len; /* Declare the local value, buffer or state used below. */
    /* Copy count bytes from p into an owned bounded queue. */
    /* Keep the driver buffer untouched until release. */
} /* Close the current scope or structure definition. */

```

| Line | Meaning |

| --- | --- |

| 1 | Callback fragment: inspect only the valid RX region. |

| 2 | Check this condition before taking the following path. |

| 3 | Complete the current declaration or update the shown state. |

| 4 | Declare the local value, buffer or state used below. |

| 5 | Copy count bytes from p into an owned bounded queue. |

| 6 | Keep the driver buffer untouched until release. |

| 7 | Close the current scope or structure definition. |

### Explanation

The asynchronous API starts transfers and reports progress through callbacks. The application must keep buffers valid until the driver releases them. A successful uart_tx() means the transfer was accepted, not that the peer has received or processed the message [R12].

Transmit states should distinguish idle, active, completed and aborted. Receive states should track which buffers are owned by the driver and which are available to the application. A small explicit state machine is safer than several loosely related boolean flags.

UART_RX_RDY can occur more than once for the same buffer. Always use evt->data.rx.offset and evt->data.rx.len rather than assuming the entire buffer is new. A parser that reprocesses the whole buffer on every event duplicates data.

Double buffering reduces gaps but requires ownership bookkeeping. Do not hand a buffer back to the driver while a worker still reads it. Either copy completed regions into an application queue or use reference-counted/pool ownership with explicit release.

Exercise

Draw the lifetime of two RX buffers as the driver requests a replacement and releases the old one. Mark when a worker may read each region and when the same memory may be reused. If two owners can write the same buffer simultaneously, the design is incomplete.



## 50. A safe asynchronous transmit fragment

An accepted uart_tx request keeps the buffer owned until completion or abort.

### Source listing 1 (c)

```c

K_SEM_DEFINE(tx_finished, 0, 1); /* Create a persistent semaphore with initial count zero. */
static int tx_result; /* Complete the current declaration or update the shown state. */
static const uint8_t message[] = "TechDhaba\r\n"; /* Keep fixed configuration in persistent, read-only storage. */

static void async_cb(const struct device *dev, /* Declare a private helper or callback function. */
                     struct uart_event *evt, void *user) /* Complete the current declaration or update the shown state. */
{ /* Begin the function or control-flow body. */
    ARG_UNUSED(dev); ARG_UNUSED(user); /* Explicitly mark callback arguments that are unused. */
    if (evt->type == UART_TX_DONE) { /* Check this condition before taking the following path. */
        tx_result = 0; /* Complete the current declaration or update the shown state. */
        k_sem_give(&tx_finished); /* Signal a waiting thread without blocking this callback. */
    } else if (evt->type == UART_TX_ABORTED) { /* Check this condition before taking the following path. */
        tx_result = -EIO; /* Complete the current declaration or update the shown state. */
        k_sem_give(&tx_finished); /* Signal a waiting thread without blocking this callback. */
    } /* Close the current scope or structure definition. */
} /* Close the current scope or structure definition. */

/* One owner thread, after readiness and callback registration. */
int ret = uart_tx(uart, message, sizeof(message) - 1, 1000000); /* Submit an asynchronous transfer with a persistent buffer. */
if (ret < 0) return ret; /* Handle the negative error before using the result. */
k_sem_take(&tx_finished, K_FOREVER); /* Wait for the event under the stated timeout policy. */
return tx_result; /* Return the result to the caller without hiding errors. */

```

| Line | Meaning |

| --- | --- |

| 1 | Create a persistent semaphore with initial count zero. |

| 2 | Complete the current declaration or update the shown state. |

| 3 | Keep fixed configuration in persistent, read-only storage. |

| 4 | Declare a private helper or callback function. |

| 5 | Complete the current declaration or update the shown state. |

| 6 | Begin the function or control-flow body. |

| 7 | Explicitly mark callback arguments that are unused. |

| 8 | Check this condition before taking the following path. |

| 9 | Complete the current declaration or update the shown state. |

| 10 | Signal a waiting thread without blocking this callback. |

| 11 | Check this condition before taking the following path. |

| 12 | Complete the current declaration or update the shown state. |

| 13 | Signal a waiting thread without blocking this callback. |

| 14 | Close the current scope or structure definition. |

| 15 | Close the current scope or structure definition. |

| 16 | One owner thread, after readiness and callback registration. |

| 17 | Submit an asynchronous transfer with a persistent buffer. |

| 18 | Handle the negative error before using the result. |

| 19 | Wait for the event under the stated timeout policy. |

| 20 | Return the result to the caller without hiding errors. |

### Explanation

This fragment demonstrates persistent TX storage and completion signaling. It requires an async-capable UART, CONFIG_UART_ASYNC_API=y and exclusive callback ownership. It is a fragment to integrate into an application, not a complete RX/TX protocol.

Include zephyr/kernel.h, zephyr/drivers/uart.h and errno.h. Register async_cb using uart_callback_set() and check its result before this fragment. The timeout argument is expressed in microseconds by the UART API; it is not K_MSEC(). Driver support and the conditions under which a TX timeout applies must be checked.

The static const buffer survives until completion. A stack buffer in a function that returns immediately after uart_tx() would be unsafe. A production implementation should also handle application-level deadlines and abort behavior without freeing memory before the completion/release contract is satisfied.

This example assumes exactly one outstanding transmission and one owner thread. If multiple producers need UART access, serialize messages through a dedicated transport thread. Resetting a semaphore while an older transfer can still complete is not a safe substitute for transaction identity.



## 51. UART laboratory on FRDM RW612

Validate echo and sustained input before adding protocol parsing.

### Additional teaching fragment (sh)

```sh

# Line 1: Build in an isolated directory using the selected board.
# Line 2: Flash the image from this build directory.
west build -p always -d build/uart -b frdm_rw612/rw612 ./uart_poll
west flash -d build/uart

```

Shell note: the table below explains each physical line. Copy the original command without inserting comments between backslash continuations.

```sh

west build -p always -d build/uart -b frdm_rw612/rw612 ./uart_poll
west flash -d build/uart

```

| Line | Meaning |

| --- | --- |

| 1 | Build in an isolated directory using the selected board. |

| 2 | Flash the image from this build directory. |

### Explanation

Start by locating the console UART in the generated chosen node. Determine whether the board’s debug connector exposes that UART and whether logging, printk or the shell currently uses it. A dedicated external UART is preferable for binary protocol experiments when available and correctly routed.

For a console-UART teaching exercise, intentionally remove conflicting consumers or route diagnostics elsewhere. Disabling the shell is not always sufficient if another backend still owns RX callbacks. Inspect the final .config and driver users rather than guessing from prj.conf alone.

Test sequence

1. Confirm Hello World on the documented debug connection.

2. Record the UART node and pinctrl configuration.

3. Create app-uart pointing to the verified UART.

4. Run the polling echo with terminal local echo disabled.

5. Run the interrupt receiver and monitor dropped bytes.

6. Attempt async operation only after confirming driver support.

Use a loopback jumper only on the correct UART signal pins and voltage domain. Do not short arbitrary expansion pins. For a peer device, cross TX/RX and share ground. If the debug interface already connects to the console UART, understand that routing before adding another transmitter.

Acceptance criteria

The exact transmitted byte sequence is received without inserted logging text. Long bursts produce either correct data or a visible overflow/error count. The application handles unsupported APIs without hanging. Restarting reception does not reuse a buffer that is still owned by the driver.

Design review

Explain why printing diagnostics on the same UART can corrupt a binary protocol even when every API call returns success. The transport needs one coherent owner and framing policy. Separate console convenience from application communication requirements before moving to a product design.



## 52. I2C controller target and electrical behavior

Open-drain SDA and SCL need suitable pull-ups and compatible voltage levels.

### Additional teaching fragment (c)

```c

/* Use a 7-bit address directly, without shifting. */
uint8_t pointer = 0x00; /* Declare the local value, buffer or state used below. */
uint8_t bytes[2]; /* Declare the local value, buffer or state used below. */
int ret = i2c_write_read_dt(&target, &pointer, 1, bytes, 2); /* Write the register pointer, then read in one transaction. */

```

| Line | Meaning |

| --- | --- |

| 1 | Use a 7-bit address directly, without shifting. |

| 2 | Declare the local value, buffer or state used below. |

| 3 | Declare the local value, buffer or state used below. |

| 4 | Write the register pointer, then read in one transaction. |

### Explanation

I2C uses a clock signal and a bidirectional data signal. The controller initiates transactions, while a target responds to its address. A Zephyr application typically uses a controller driver to communicate with an external sensor or memory device [R13].

SDA and SCL commonly use open-drain signaling with pull-up resistors. A high level is produced by the pull-up, while participating devices pull the line low. Missing pull-ups, excessive capacitance or incompatible voltage levels can cause failures even when the software configuration is correct.

An ordinary seven-bit target address is passed unshifted to Zephyr’s I2C APIs. If a datasheet presents separate write/read address bytes such as 0x90 and 0x91, the corresponding seven-bit address is 0x48. Do not put the read/write bit into the address argument.

A typical register read has a write phase that selects the register and a read phase that retrieves bytes. Many devices expect a repeated START between those phases rather than a STOP followed by an unrelated read. Use the API that expresses the target’s protocol.

Timing reasoning

At 100 kHz, each eight-bit byte plus ACK/NACK consumes approximately nine clock periods, before START/STOP and other overhead. A two-byte register read includes address and pointer phases as well as payload. Application latency can also include scheduling, driver synchronization and target clock stretching.

Exercise

A sensor address is configured as 0x90 and every transaction fails. Explain why checking the address representation is a better first step than increasing the retry count. Then identify the waveform evidence that distinguishes an address NACK from a later data-phase NACK.

Hardware rule

Use the target datasheet and breakout schematic to determine voltage, pull-ups and address strapping. A breakout board may already contain pull-ups; adding more in parallel changes the effective resistance.



## 53. Represent an I2C target with i2c_dt_spec

An I2C target specification combines a controller pointer and unshifted address.

### Source listing 1 (c)

```c

#include <zephyr/device.h> /* Import zephyr/device.h declarations. */
#include <zephyr/drivers/i2c.h> /* Import zephyr/drivers/i2c.h declarations. */
#include <errno.h> /* Import errno.h declarations. */

#define TARGET_NODE DT_ALIAS(ambient_temp) /* Select the application role using a normalized alias token. */
static const struct i2c_dt_spec target = /* Keep fixed configuration in persistent, read-only storage. */
    I2C_DT_SPEC_GET(TARGET_NODE); /* Extract the I2C bus pointer and target address. */

static int check_bus(void) /* Declare a private helper or callback function. */
{ /* Begin the function or control-flow body. */
    return i2c_is_ready_dt(&target) ? 0 : -ENODEV; /* Check controller readiness, not sensor acknowledgement. */
} /* Close the current scope or structure definition. */

```

| Line | Meaning |

| --- | --- |

| 1 | Import zephyr/device.h declarations. |

| 2 | Import zephyr/drivers/i2c.h declarations. |

| 3 | Import errno.h declarations. |

| 4 | Select the application role using a normalized alias token. |

| 5 | Keep fixed configuration in persistent, read-only storage. |

| 6 | Extract the I2C bus pointer and target address. |

| 7 | Declare a private helper or callback function. |

| 8 | Begin the function or control-flow body. |

| 9 | Check controller readiness, not sensor acknowledgement. |

| 10 | Close the current scope or structure definition. |

### Explanation

An i2c_dt_spec packages the bus controller pointer and target address. It is useful when application code intentionally performs raw transactions or when a peripheral driver needs its bus connection. It does not itself create a sensor device.

The node must be an appropriate I2C child with a valid address and binding. I2C_DT_SPEC_GET() resolves the parent controller and address at build time. The selected controller still needs a linked and ready device object.

Important distinction

I2C_DT_SPEC_GET(sensor_node) gives communication coordinates. DEVICE_DT_GET(sensor_node) gives the sensor driver object, if one exists. The first supports raw bus operations; the second supports sensor APIs. These are different levels of abstraction, even though they begin with the same node.

Do not access a target simultaneously through raw application I2C calls and an active sensor driver without a shared ownership policy. The raw access can change a register pointer or configuration while the driver assumes it remains stable. A mutex internal to the sensor driver cannot protect against an unrelated application bypassing it.

Exercise

For a sensor with a working in-tree driver, write the two possible access paths in prose. Explain why production application code should normally prefer the sensor API and reserve raw I2C access for controlled diagnostics or devices without a suitable driver.

Checkpoint

A ready bus is only evidence about the controller. Verify target communication with an appropriate, documented transaction; do not treat i2c_is_ready_dt() as a target-presence probe.



## 54. Choose an I2C helper for the transaction

Choose the helper that matches the device register transaction.

### Source listing 1 (c)

```c

/* Fragment: read two bytes from an 8-bit register address. */
uint8_t reg = 0x00; /* Declare the local value, buffer or state used below. */
uint8_t bytes[2]; /* Declare the local value, buffer or state used below. */
int ret = i2c_write_read_dt(&target, &reg, sizeof(reg), /* Write the register pointer, then read in one transaction. */
                           bytes, sizeof(bytes)); /* Use the actual object size to avoid a mismatched byte count. */
if (ret < 0) return ret; /* Handle the negative error before using the result. */

```

| Line | Meaning |

| --- | --- |

| 1 | Fragment: read two bytes from an 8-bit register address. |

| 2 | Declare the local value, buffer or state used below. |

| 3 | Declare the local value, buffer or state used below. |

| 4 | Write the register pointer, then read in one transaction. |

| 5 | Use the actual object size to avoid a mismatched byte count. |

| 6 | Handle the negative error before using the result. |

### Source listing 2 (c)

```c

/* Fragment: write a register pointer followed by a value. */
uint8_t command[] = { 0x02, 0x7f }; /* Declare the local value, buffer or state used below. */
int ret = i2c_write_dt(&target, command, sizeof(command)); /* Send the command bytes to the configured target. */
if (ret < 0) return ret; /* Handle the negative error before using the result. */

```

| Line | Meaning |

| --- | --- |

| 1 | Fragment: write a register pointer followed by a value. |

| 2 | Declare the local value, buffer or state used below. |

| 3 | Send the command bytes to the configured target. |

| 4 | Handle the negative error before using the result. |

### Explanation

Use the helper that matches the target protocol. i2c_write_dt() sends a byte sequence, i2c_read_dt() receives bytes, and i2c_write_read_dt() combines a write phase with a read phase. Register helpers are convenient when the device uses the assumed register-address format.

The second fragment is a generic protocol illustration, not a command to send to the TMP102. Never write arbitrary register values from an example to an unfamiliar device. Register side effects are defined by the target datasheet.

An eight-bit register helper is not appropriate for every device. Some memories use 16-bit addresses, some devices have command opcodes rather than a register map, and some require delays between phases. Build the exact byte sequence and transaction boundaries the hardware expects.

For synchronous calls, local stack buffers remain valid until the function returns. For asynchronous I2C variants, buffer lifetime and completion ownership must be handled explicitly, just as with asynchronous UART. This manual’s sensor driver uses synchronous transfers from thread context.

Exercise

A device expects a two-byte register address, most significant byte first. Construct the pointer buffer for register 0x1234 and explain why i2c_reg_read_byte_dt() with 0x34 would access the wrong location.



## 55. Build an explicit repeated start transfer

A combined register read uses a write phase and a repeated-start read phase.

### Source listing 1 (c)

```c

/* Fragment equivalent to a common register read. */
uint8_t pointer = 0x00; /* Declare the local value, buffer or state used below. */
uint8_t raw[2]; /* Declare the local value, buffer or state used below. */
struct i2c_msg msgs[2] = { /* Define the fields used by this structure or instance. */
    { /* Begin the function or control-flow body. */
        .buf = &pointer, /* Bind the named field to this value or implementation. */
        .len = 1, /* Bind the named field to this value or implementation. */
        .flags = I2C_MSG_WRITE, /* Select transfer direction and transaction boundary flags. */
    }, /* Complete the current declaration or update the shown state. */
    { /* Begin the function or control-flow body. */
        .buf = raw, /* Bind the named field to this value or implementation. */
        .len = sizeof(raw), /* Use the actual object size to avoid a mismatched byte count. */
        .flags = I2C_MSG_READ | I2C_MSG_RESTART | I2C_MSG_STOP, /* Select transfer direction and transaction boundary flags. */
    }, /* Complete the current declaration or update the shown state. */
}; /* Close the current scope or structure definition. */
int ret = i2c_transfer_dt(&target, msgs, ARRAY_SIZE(msgs)); /* Execute the explicit message sequence on this target. */
if (ret < 0) return ret; /* Handle the negative error before using the result. */

```

| Line | Meaning |

| --- | --- |

| 1 | Fragment equivalent to a common register read. |

| 2 | Declare the local value, buffer or state used below. |

| 3 | Declare the local value, buffer or state used below. |

| 4 | Define the fields used by this structure or instance. |

| 5 | Begin the function or control-flow body. |

| 6 | Bind the named field to this value or implementation. |

| 7 | Bind the named field to this value or implementation. |

| 8 | Select transfer direction and transaction boundary flags. |

| 9 | Complete the current declaration or update the shown state. |

| 10 | Begin the function or control-flow body. |

| 11 | Bind the named field to this value or implementation. |

| 12 | Use the actual object size to avoid a mismatched byte count. |

| 13 | Select transfer direction and transaction boundary flags. |

| 14 | Complete the current declaration or update the shown state. |

| 15 | Close the current scope or structure definition. |

| 16 | Execute the explicit message sequence on this target. |

| 17 | Handle the negative error before using the result. |

### Explanation

An i2c_msg array describes multiple messages within a transfer. This gives direct control over read/write direction, repeated START and STOP placement. Use it when helper semantics are insufficient or when studying the bus sequence.

Include zephyr/sys/util.h for ARRAY_SIZE when it is not otherwise available. The first message selects the register without requesting a STOP. The second requests a repeated START, reads the payload and finishes with STOP. Controller support and message-fragment rules should be verified for unusual sequences.

A logic analyzer should show the target address with write direction, the register pointer, a repeated START, the target address with read direction, data bytes and the final termination. The final read byte is normally followed by the controller’s NACK before STOP; that NACK is expected, not a failure.

Do not split a required combined transaction into two independent API calls merely because the code looks simpler. Another thread can use the bus between calls, and the target may treat STOP as a protocol boundary.

Exercise

Compare the waveform from i2c_write_read_dt() with this explicit message array. Explain which aspects are protocol requirements and which are controller implementation details. Preserve the transaction contract when refactoring helpers.



## 56. Decode register data without hidden assumptions

Decode byte order, signed field width and physical units explicitly.

### Source listing 1 (c)

```c

/* TMP102 normal-mode teaching conversion, two bytes MSB first. */
uint16_t word = ((uint16_t)raw[0] << 8) | raw[1]; /* Combine the MSB and LSB without alignment assumptions. */
int32_t code = word >> 4; /* Extract the 12-bit normal-mode measurement field. */
if (code & 0x800) { /* Check this condition before taking the following path. */
    code -= 4096;          /* Explicit 12-bit sign extension. */ /* Sign-extend the 12-bit two’s-complement value. */
} /* Close the current scope or structure definition. */
int32_t micro_c = code * 62500; /* Convert 0.0625 degrees per count to microdegrees. */

```

| Line | Meaning |

| --- | --- |

| 1 | TMP102 normal-mode teaching conversion, two bytes MSB first. |

| 2 | Combine the MSB and LSB without alignment assumptions. |

| 3 | Extract the 12-bit normal-mode measurement field. |

| 4 | Check this condition before taking the following path. |

| 5 | Sign-extend the 12-bit two’s-complement value. |

| 6 | Close the current scope or structure definition. |

| 7 | Convert 0.0625 degrees per count to microdegrees. |

### Explanation

Bus bytes are not automatically native C integers. Determine byte order, field position, signedness and scale from the datasheet. Avoid casting a uint8_t buffer to uint16_t * because that can introduce alignment and endianness errors.

In the supported normal-mode TMP102 format, the temperature field is signed and each count represents 0.0625 degrees Celsius [R15]. The code uses integer microdegrees so fractional readings do not require floating-point arithmetic.

Worked examples

0x1900 gives code 0x190, or 400 counts, which equals 25 degrees Celsius. 0xFFF0 gives a signed code of -1 and therefore -0.0625 degrees Celsius. The explicit sign extension avoids relying on implementation-defined behavior when right-shifting a negative signed integer.

A register layout can change with mode bits. Extended mode changes the temperature encoding, so the teaching driver rejects that configuration instead of silently applying the wrong conversion. A production driver can support both modes with separate decoding paths.

Read-modify-write caution

Some status bits are write-one-to-clear, self-clearing or reserved. Reading a register, changing one bit and writing the whole value back is not universally safe. Consult the register semantics before using a generic update helper.

Exercise

Calculate the expected microdegree result for raw bytes 0xE7, 0x00. Then test the conversion function with positive, negative and near-zero values before connecting hardware. Pure arithmetic tests catch errors that a room-temperature-only test misses.



## 57. I2C concurrency and transaction ownership

Serialize the complete sensor operation when several bus calls form one transaction.

### Source listing 1 (c)

```c

/* Fragment inside a thread-context peripheral operation. */
k_mutex_lock(&data->lock, K_FOREVER); /* Acquire the per-instance lock before shared access. */
int ret = issue_command(cfg); /* Declare the local value, buffer or state used below. */
if (ret == 0) { /* Continue only when the previous operation succeeded. */
    ret = read_result(cfg, data); /* Pass these arguments to the operation shown here. */
} /* Close the current scope or structure definition. */
k_mutex_unlock(&data->lock); /* Release the lock on every operation exit path. */
return ret; /* Return the result to the caller without hiding errors. */

```

| Line | Meaning |

| --- | --- |

| 1 | Fragment inside a thread-context peripheral operation. |

| 2 | Acquire the per-instance lock before shared access. |

| 3 | Declare the local value, buffer or state used below. |

| 4 | Continue only when the previous operation succeeded. |

| 5 | Pass these arguments to the operation shown here. |

| 6 | Close the current scope or structure definition. |

| 7 | Release the lock on every operation exit path. |

| 8 | Return the result to the caller without hiding errors. |

### Explanation

A controller driver commonly serializes individual transfers, but a sequence of several transfers can still be interleaved with another client. If a device operation requires write-command, wait and read-result as one logical transaction, the peripheral driver or application must protect that higher-level sequence.

A mutex around the sensor’s operation protects that sensor’s state and protocol. It does not necessarily reserve the entire shared bus against all other devices, nor should it block unrelated devices during a long conversion unless the protocol requires exclusivity.

issue_command() and read_result() are conceptual helper names. If a conversion takes tens of milliseconds, consider a state machine that releases unnecessary resources while waiting. Keep the target’s command state protected according to its protocol, but do not hold a spinlock or disable interrupts across the delay.

Fetch/get ownership is another layer. A driver mutex can protect a cached reading while each API runs, yet two callers can still interleave fetch and get. A dedicated sensor acquisition thread that publishes timestamped samples often produces a clearer application design.

Error policy

Do not retry a partially completed write without understanding idempotence. Repeating “set configuration to X” may be safe; repeating “increment counter” may not be. Bus-level failure does not always tell the application whether a side effect already occurred.

Exercise

Design an acquisition thread for two sensors on one I2C bus. Specify which mutex protects each sensor cache, whether the controller already serializes transfers, and how samples are handed to a UART reporting thread without holding a sensor lock during transmission.



## 58. I2C errors recovery and useful measurements

A bus error requires a recorded status and bounded recovery policy.

### Source listing 1 (c)

```c

/* Fragment: recovery is a separate diagnostic decision. */
int recovery = i2c_recover_bus(target.bus); /* Attempt supported bus recovery and preserve its status. */
if (recovery < 0) { /* Check this condition before taking the following path. */
    /* Record unsupported or failed recovery; do not loop forever. */
} /* Close the current scope or structure definition. */

```

| Line | Meaning |

| --- | --- |

| 1 | Fragment: recovery is a separate diagnostic decision. |

| 2 | Attempt supported bus recovery and preserve its status. |

| 3 | Check this condition before taking the following path. |

| 4 | Record unsupported or failed recovery; do not loop forever. |

| 5 | Close the current scope or structure definition. |

### Explanation

A failed transfer can result from an absent target, incorrect address, bad pull-ups, a stuck line, unsupported transfer shape or a controller timeout. Error codes vary by driver, so preserve the exact value and correlate it with the bus waveform. Do not assume every -EIO means the same electrical event.

Recovery should be bounded. Count failures, record the failing operation and apply a documented retry/backoff policy. If supported, i2c_recover_bus() can attempt controller-level recovery, but support and behavior are driver-specific. It is not a substitute for fixing a short circuit or incompatible voltage.

Never treat recovery success as proof that the next target operation will succeed. Retry only an operation that is safe to repeat, and report continued failure to the application. A production system may need to power-cycle a target through an explicitly owned regulator, but that affects all devices on the same supply.

Measurement checklist

Check idle SDA/SCL levels, START generation, address ACK, pointer bytes, repeated START, read bytes, STOP and clock rate. Observe rise time as well as logic levels; a digital analyzer can hide marginal analog edges.

Avoid indiscriminate bus scanning on unknown production hardware. A generic probe may not be harmless for every target protocol. Prefer a documented register read on the expected address during controlled bring-up.

Exercise

Unplug the teaching sensor after a successful reading. Verify that the application reports a transfer error and does not publish the previous cached temperature as a new measurement. Reconnect it and document whether recovery is automatic or requires a controlled restart.



## 59. Sensor API versus raw I2C access

The sensor API hides register addresses and conversion details from the application.

### Source listing 1 (c)

```c

#include <zephyr/drivers/sensor.h> /* Import zephyr/drivers/sensor.h declarations. */

/* Fragment after selecting and checking a sensor device. */
struct sensor_value temperature; /* Complete the current declaration or update the shown state. */
int ret = sensor_sample_fetch(sensor); /* Fetch a fresh sample into the driver’s private cache. */
if (ret == 0) { /* Continue only when the previous operation succeeded. */
    ret = sensor_channel_get(sensor, SENSOR_CHAN_AMBIENT_TEMP, /* Copy the requested cached channel into sensor_value. */
                             &temperature); /* Complete the current declaration or update the shown state. */
} /* Close the current scope or structure definition. */
if (ret < 0) { /* Handle the negative error before using the result. */
    /* Do not publish temperature as a newly acquired sample. */
} /* Close the current scope or structure definition. */

```

| Line | Meaning |

| --- | --- |

| 1 | Import zephyr/drivers/sensor.h declarations. |

| 2 | Fragment after selecting and checking a sensor device. |

| 3 | Complete the current declaration or update the shown state. |

| 4 | Fetch a fresh sample into the driver’s private cache. |

| 5 | Continue only when the previous operation succeeded. |

| 6 | Copy the requested cached channel into sensor_value. |

| 7 | Complete the current declaration or update the shown state. |

| 8 | Close the current scope or structure definition. |

| 9 | Handle the negative error before using the result. |

| 10 | Do not publish temperature as a newly acquired sample. |

| 11 | Close the current scope or structure definition. |

### Explanation

The sensor API expresses meaning: fetch a sample and retrieve a physical channel. Raw I2C expresses transport: move bytes to and from an address. A sensor driver bridges the two by interpreting registers, conversion rules and device state [R14].

sensor_sample_fetch() obtains data and updates the driver’s cache. sensor_channel_get() converts or returns cached channel data; it should not be assumed to perform a fresh bus transaction. That distinction matters for timestamps and multiple-channel consistency.

sensor_value represents an integer part and a fractional part in millionths. For negative values, handle the representation carefully when printing. A naive “val1.val2” format can misrepresent -0.0625 because the integer part may be zero while the fractional part is negative. The complete application converts to signed microdegrees before formatting.

An existing upstream driver is normally preferable for production hardware when it meets requirements. The educational driver in this manual is intentionally limited so you can understand every layer. It does not replace upstream support for all TMP102 modes, power management or alert behavior.

Exercise

Explain how the same application could read a different temperature sensor on SPI without changing its high-level fetch/get logic. Identify which parts would change: the Devicetree node and binding, the selected driver and the driver’s transport implementation.



## 60. I2C laboratory before writing a driver

Prove bus communication and raw values before adding a new driver.

### Additional teaching fragment (c)

```c

uint8_t pointer = 0x01; /* Declare the local value, buffer or state used below. */
uint8_t config_bytes[2]; /* Declare the local value, buffer or state used below. */
int ret = i2c_write_read_dt(&target, &pointer, 1, config_bytes, 2); /* Write the register pointer, then read in one transaction. */
if (ret < 0) { /* Handle the negative error before using the result. */
    return ret; /* Return the result to the caller without hiding errors. */
} /* Close the current scope or structure definition. */

```

| Line | Meaning |

| --- | --- |

| 1 | Declare the local value, buffer or state used below. |

| 2 | Declare the local value, buffer or state used below. |

| 3 | Write the register pointer, then read in one transaction. |

| 4 | Handle the negative error before using the result. |

| 5 | Return the result to the caller without hiding errors. |

| 6 | Close the current scope or structure definition. |

### Explanation

Use an external TMP102 breakout with documented voltage compatibility and known address strapping. Confirm the actual address from the breakout design. The examples use 0x48 only when the hardware is strapped for that address. Do not assume all boards or breakouts use the same setting.

Bring-up sequence

1. Verify the FRDM-RW612 connector routing and controller pinctrl.

2. Verify sensor supply, common ground and pull-ups.

3. Add the sensor node beneath the correct enabled I2C controller.

4. Inspect the final DTS for controller, address and alias.

5. Perform a documented configuration-register read.

6. Read the temperature register and decode the bytes.

7. Compare with a plausible ambient condition and raw waveform.

A successful temperature-looking number is not proof of sensor identity. The TMP102 teaching driver has no unique identity check. Another device at the same address might acknowledge and return bytes. Hardware inventory, wiring and register behavior together establish confidence.

Record raw bytes as well as converted values during bring-up. If a reading is implausible, raw data helps distinguish byte order, sign extension, wrong register and mode mismatch. Avoid immediately applying an arbitrary scale factor to make the result look reasonable.

Acceptance criteria

Normal-mode positive and negative conversion test vectors pass. A missing sensor causes a visible error. Extended or shutdown mode is rejected by the teaching driver’s startup checks. The application does not mix raw I2C writes with sensor-driver access.

Transition to driver development

Once transport is understood, move register interpretation into a driver. The application should become simpler: select the sensor, check readiness, fetch, get and publish. The next pages show how that abstraction is constructed and how to trace it back to hardware.



## 61. The full application to hardware flow

Separate build-time objects, boot-time initialization and runtime API dispatch.

### Additional teaching fragment (c)

```c

/* Application enters the sensor subsystem. */
int ret = sensor_sample_fetch(sensor); /* Fetch a fresh sample into the driver’s private cache. */
/* The sensor driver calls the I2C controller API. */
/* The controller generates START, address, data and STOP. */

```

| Line | Meaning |

| --- | --- |

| 1 | Application enters the sensor subsystem. |

| 2 | Fetch a fresh sample into the driver’s private cache. |

| 3 | The sensor driver calls the I2C controller API. |

| 4 | The controller generates START, address, data and STOP. |

### Explanation

There are three timelines: build time creates configuration and objects, boot time initializes them, and runtime executes operations. Mixing these timelines is a common source of confusion. An overlay does not run when sensor_sample_fetch() is called.

Build time

The board DTS, includes and overlays form the final hardware description. Binding validation and generation produce C macros. Kconfig selects software. CMake compiles the chosen driver sources. Device macros instantiate configuration, data, API references and initialization entries. The linker resolves application references to those objects.

Boot time

The system executes initialization in the selected levels and priorities. The bus controller configures its hardware resources. The sensor driver verifies its dependencies and supported target configuration. Successful initialization makes the sensor available for application use; a failed init is visible through readiness checks.

Runtime

The application calls sensor_sample_fetch(sensor). The sensor subsystem dispatches to the sensor driver’s sample_fetch method. That method uses its i2c_dt_spec to call a synchronous I2C transfer. The I2C subsystem dispatches to the controller driver. The controller programs registers or a vendor HAL, and hardware generates the bus waveform. Completion returns through the layers, and the sensor driver updates its cache.

A later sensor_channel_get() returns the cached physical value. The application then decides whether to log, update an LED or transmit a message. Application policy stays outside the sensor driver.

Trace exercise

For each layer, name one observable: final DTS, compiled driver source, init return code, API callback address, I2C return code, logic-analyzer transaction and cached sample. A full explanation should connect these observations rather than merely list API names.

Important boundary

The controller driver, not the sensor driver, normally owns the SoC I2C registers. The sensor driver owns the target’s register protocol. This keeps board portability and device portability separate.



## 62. Trace initialization and one read in a debugger

Break in init, application, driver and bus helper to prove each boundary.

### Additional teaching fragment (gdb)

```gdb

# Set a source-level breakpoint.
break td_init
# Set a source-level breakpoint.
break main
# Set a source-level breakpoint.
break td_fetch
# Set a source-level breakpoint.
break td_read16
# Resume until a breakpoint or exception.
continue
# Show the current function call chain.
backtrace

```

| Line | Meaning |

| --- | --- |

| 1 | Set a source-level breakpoint. |

| 2 | Set a source-level breakpoint. |

| 3 | Set a source-level breakpoint. |

| 4 | Set a source-level breakpoint. |

| 5 | Resume until a breakpoint or exception. |

| 6 | Show the current function call chain. |

### Explanation

Begin with a build that includes debug information and a known working console. Set breakpoints in the custom sensor init, its fetch function and the selected I2C controller transfer function. The exact controller function name depends on your checkout and driver selection.

At initialization, inspect dev->config and confirm the bus pointer and address. Inspect the controller’s readiness result. Step through the configuration-register read and record the returned bytes. If init returns an error, main() should observe the sensor as not ready.

At runtime, break before sensor_sample_fetch(). Follow dispatch into td_fetch(). Confirm that the driver locks its data, invalidates the cache, reads the register, converts the raw value and marks the cache valid only on success. Then follow sensor_channel_get() into td_get().

Optimization can inline wrapper functions and remove simple local variables. If stepping seems to skip a layer, inspect the call target and disassembly rather than concluding that the abstraction does not exist. Use an appropriate debug build, but remember that disabling optimization can change timing.

Failure experiment

Disconnect the target and step through a failed fetch. Verify that the mutex is released on the error path and that td_get() would return an invalid-cache error. Reconnect and confirm that a successful fetch restores validity. This tests a real invariant rather than only the happy path.

Evidence record

For one successful transaction, save the sensor address, raw register bytes, decoded microdegrees, transfer return value and matching logic-analyzer capture. These artifacts allow you to explain the complete application-to-wire path to another engineer.

Review question

Why should the application not inspect td_data directly to print a reading? Doing so bypasses locking, cache validity and the public sensor contract, making later driver changes unsafe.



## 63. Define the educational driver contract

A driver contract defines channels, modes, cache validity and failure behavior.

### Additional teaching fragment (c)

```c

if (chan != SENSOR_CHAN_ALL && chan != SENSOR_CHAN_AMBIENT_TEMP) { /* Check this condition before taking the following path. */
    return -ENOTSUP; /* Reject an unsupported channel or operating mode. */
} /* Close the current scope or structure definition. */
data->valid = false; /* Invalidate the cache so stale data cannot appear fresh. */
/* Set valid only after the transfer and conversion succeed. */

```

| Line | Meaning |

| --- | --- |

| 1 | Check this condition before taking the following path. |

| 2 | Reject an unsupported channel or operating mode. |

| 3 | Close the current scope or structure definition. |

| 4 | Invalidate the cache so stale data cannot appear fresh. |

| 5 | Set valid only after the transfer and conversion succeed. |

### Explanation

The worked driver supports an external TI TMP102 in normal 12-bit continuous-conversion mode. It exposes SENSOR_CHAN_AMBIENT_TEMP through the standard sensor fetch/get API. It uses synchronous I2C transactions and stores one cached temperature per device instance.

The driver intentionally rejects extended mode and shutdown mode at initialization. It does not modify target configuration, support one-shot conversions, configure alert thresholds, implement triggers or provide power-management callbacks. These limits make the code small enough to inspect while avoiding silent misinterpretation of unsupported modes.

The configuration-register checks use the TMP102’s big-endian 16-bit register representation: the extended-mode bit is bit 4 and shutdown is bit 8. Temperature data comes from register 0x00; configuration comes from 0x01 [R15]. Normal-mode decoding is shown on page 57.

The private compatible “techdhaba,tmp102-training” prevents accidental overlap with the upstream ti,tmp102 driver. It describes this local teaching implementation, not a newly invented physical chip. For production, evaluate the upstream TMP102 driver first.

Concurrency contract

Each API method locks the per-instance data. A failed fetch invalidates the cached value. channel_get before a successful fetch returns -EAGAIN. Only ambient temperature and the fetch-all request are supported. Unsupported channels return -ENOTSUP. Application code must serialize fetch/get pairs when sample association matters.

Hardware assumptions

The sensor is powered before initialization, its address is correct, the bus is ready and no other owner changes its mode registers. Because init is not retried automatically after a failure, connecting an initially absent sensor may require a restart or an explicitly designed recovery mechanism.

Completion goal

You will have a complete application project with CMake, Kconfig, prj.conf, binding, overlay template, driver source and application source. Board-specific bus/pin selection remains an explicit adaptation step rather than an invented assignment.



## 64. Create the driver project files

A complete driver needs build integration as well as C source.

### Source listing 1 (cmake)

```cmake

# Require a sufficiently recent CMake version.
cmake_minimum_required(VERSION 3.28.0)
# Expose this application’s local DTS bindings.
set(DTS_ROOT ${CMAKE_CURRENT_SOURCE_DIR})
# Load the Zephyr build environment.
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
# Name this standalone application project.
project(td_tmp102_app)
# Add the indicated source file to the application build.
target_sources(app PRIVATE src/main.c)
# Add driver source only when its Kconfig option is enabled.
target_sources_ifdef(CONFIG_TD_TMP102 app PRIVATE
# Add the indicated source file to the application build.
                    drivers/td_tmp102.c)

```

| Line | Meaning |

| --- | --- |

| 1 | Require a sufficiently recent CMake version. |

| 2 | Expose this application’s local DTS bindings. |

| 3 | Load the Zephyr build environment. |

| 4 | Name this standalone application project. |

| 5 | Add the indicated source file to the application build. |

| 6 | Add driver source only when its Kconfig option is enabled. |

| 7 | Add the indicated source file to the application build. |

### Source listing 2 (kconfig)

```kconfig

# Describe the training driver configuration option.
mainmenu "TechDhaba TMP102 training"
# Load Zephyr’s configuration tree.
source "Kconfig.zephyr"

# Declare the custom driver option.
config TD_TMP102
# Expose this option as an on/off selection.
    bool "TMP102 normal mode training driver"
# Require both the I2C and sensor subsystems.
    depends on I2C && SENSOR
# Describe the training driver configuration option.
    help
# Describe the training driver configuration option.
      Educational normal mode TMP102 sensor implementation.

```

| Line | Meaning |

| --- | --- |

| 1 | Describe the training driver configuration option. |

| 2 | Load Zephyr’s configuration tree. |

| 3 | Declare the custom driver option. |

| 4 | Expose this option as an on/off selection. |

| 5 | Require both the I2C and sensor subsystems. |

| 6 | Describe the training driver configuration option. |

| 7 | Describe the training driver configuration option. |

### Explanation

Create a new directory named td_tmp102_app outside the Zephyr repository. The following table defines the complete project. Driver source appears in three consecutive parts on pages 67–69; append them in that order to the same file.

Complete CMakeLists.txt

Complete Kconfig

DTS_ROOT is set before find_package so the application’s binding directory is discoverable during configuration. The custom source is compiled only when CONFIG_TD_TMP102 is enabled. Defining a Kconfig option without adding the source to CMake would not create a driver.

This application-local layout is sufficient for the lesson. A reusable driver shared across many applications should be packaged as a Zephyr module with appropriate module metadata, driver CMake/Kconfig integration and tests. Do not copy the same driver independently into every product application.



## 65. Configure the binding and external sensor

The compatible string must agree across the binding, node and driver macro.

### Source listing 1 (conf)

```conf

# Enable the I2C subsystem.
CONFIG_I2C=y
# Enable the sensor API.
CONFIG_SENSOR=y
# Compile the local TMP102 training driver.
CONFIG_TD_TMP102=y
# Enable printk diagnostics.
CONFIG_PRINTK=y
# Reserve 2048 bytes for the main thread stack.
CONFIG_MAIN_STACK_SIZE=2048

```

| Line | Meaning |

| --- | --- |

| 1 | Enable the I2C subsystem. |

| 2 | Enable the sensor API. |

| 3 | Compile the local TMP102 training driver. |

| 4 | Enable printk diagnostics. |

| 5 | Reserve 2048 bytes for the main thread stack. |

### Source listing 2 (yaml)

```yaml

# Describe the hardware contract in readable words.
description: TMP102 normal mode training implementation
# Match this binding to the exact DTS compatible string.
compatible: "techdhaba,tmp102-training"
# Inherit standard I2C target properties.
include: i2c-device.yaml

```

| Line | Meaning |

| --- | --- |

| 1 | Describe the hardware contract in readable words. |

| 2 | Match this binding to the exact DTS compatible string. |

| 3 | Inherit standard I2C target properties. |

### Source listing 3 (dts)

```dts

/* Replace verified_i2c_node with the actual board bus label. */
&verified_i2c_node { /* Modify an existing node using its actual source label. */
    status = "okay"; /* Enable this node in the generated hardware description. */
    clock-frequency = <100000>; /* Request a 100 kHz I2C bus frequency. */
    td_temp: temperature@48 { /* Open the named node or property scope. */
        compatible = "techdhaba,tmp102-training"; /* Select the driver family and matching binding. */
        reg = <0x48>; /* Describe the child address in its parent bus space. */
        status = "okay"; /* Enable this node in the generated hardware description. */
    }; /* Close this Devicetree scope. */
}; /* Close this Devicetree scope. */

/ { /* Open the named node or property scope. */
    aliases { ambient-temp = &td_temp; }; /* Define application-facing hardware role names. */
}; /* Close this Devicetree scope. */

```

| Line | Meaning |

| --- | --- |

| 1 | Replace verified_i2c_node with the actual board bus label. |

| 2 | Modify an existing node using its actual source label. |

| 3 | Enable this node in the generated hardware description. |

| 4 | Request a 100 kHz I2C bus frequency. |

| 5 | Open the named node or property scope. |

| 6 | Select the driver family and matching binding. |

| 7 | Describe the child address in its parent bus space. |

| 8 | Enable this node in the generated hardware description. |

| 9 | Close this Devicetree scope. |

| 10 | Close this Devicetree scope. |

| 11 | Open the named node or property scope. |

| 12 | Define application-facing hardware role names. |

| 13 | Close this Devicetree scope. |

### Explanation

Complete prj.conf

Complete dts/bindings/sensor/techdhaba,tmp102-training.yaml

app.overlay adaptation template

The overlay becomes usable only after selecting an actual controller whose pinctrl and connector routing are verified. If that controller lacks an appropriate enabled pinctrl state, add one using the RW612 binding and board schematic. This manual does not invent a header pin assignment.

Use 0x48 only when the sensor’s address strap matches. Change both the unit address and reg when using another supported address. Do not leave an existing upstream ti,tmp102 node at the same physical bus address; choose one driver owner for the target.

The local vendor prefix may produce a vendor-prefix warning depending on your Zephyr validation settings. For a reusable module, supply appropriate local vendor-prefix metadata or follow upstream registration rules. The compatible must match DT_DRV_COMPAT in the C source after normalization.

Before compiling, inspect the final DTS and .config. Confirm that the custom binding was found, the sensor node is enabled and CONFIG_TD_TMP102 resolved to y.



## 66. Driver source part one and private state

The register helper assembles bytes only after a successful transfer.

### Source listing 1 (c)

```c

#define DT_DRV_COMPAT techdhaba_tmp102_training /* Normalize the compatible string for instance macros. */
#include <zephyr/device.h> /* Import zephyr/device.h declarations. */
#include <zephyr/drivers/i2c.h> /* Import zephyr/drivers/i2c.h declarations. */
#include <zephyr/drivers/sensor.h> /* Import zephyr/drivers/sensor.h declarations. */
#include <zephyr/kernel.h> /* Import zephyr/kernel.h declarations. */
#include <zephyr/sys/byteorder.h> /* Import zephyr/sys/byteorder.h declarations. */
#include <zephyr/sys/util.h> /* Import zephyr/sys/util.h declarations. */
#include <errno.h> /* Import errno.h declarations. */
#include <stdbool.h> /* Import stdbool.h declarations. */
#include <stdint.h> /* Import stdint.h declarations. */

#define TD_REG_TEMP 0x00 /* Define this compile-time name or instance-generation macro. */
#define TD_REG_CONFIG 0x01 /* Define this compile-time name or instance-generation macro. */
#define TD_CFG_EXTENDED BIT(4) /* Define this compile-time name or instance-generation macro. */
#define TD_CFG_SHUTDOWN BIT(8) /* Define this compile-time name or instance-generation macro. */

struct td_config { /* Define the fields used by this structure or instance. */
    struct i2c_dt_spec bus; /* Complete the current declaration or update the shown state. */
}; /* Close the current scope or structure definition. */
struct td_data { /* Define the fields used by this structure or instance. */
    struct k_mutex lock; /* Complete the current declaration or update the shown state. */
    int32_t micro_c; /* Declare the local value, buffer or state used below. */
    bool valid; /* Declare the local value, buffer or state used below. */
}; /* Close the current scope or structure definition. */

static int td_read16(const struct td_config *cfg, /* Declare a private helper or callback function. */
                     uint8_t reg, uint16_t *value) /* Declare the local value, buffer or state used below. */
{ /* Begin the function or control-flow body. */
    uint8_t bytes[2]; /* Declare the local value, buffer or state used below. */
    int ret = i2c_write_read_dt(&cfg->bus, &reg, sizeof(reg), /* Write the register pointer, then read in one transaction. */
                               bytes, sizeof(bytes)); /* Use the actual object size to avoid a mismatched byte count. */
    if (ret < 0) return ret; /* Handle the negative error before using the result. */
    *value = sys_get_be16(bytes);
    return 0; /* Return the result to the caller without hiding errors. */
} /* Close the current scope or structure definition. */

```

| Line | Meaning |

| --- | --- |

| 1 | Normalize the compatible string for instance macros. |

| 2 | Import zephyr/device.h declarations. |

| 3 | Import zephyr/drivers/i2c.h declarations. |

| 4 | Import zephyr/drivers/sensor.h declarations. |

| 5 | Import zephyr/kernel.h declarations. |

| 6 | Import zephyr/sys/byteorder.h declarations. |

| 7 | Import zephyr/sys/util.h declarations. |

| 8 | Import errno.h declarations. |

| 9 | Import stdbool.h declarations. |

| 10 | Import stdint.h declarations. |

| 11 | Define this compile-time name or instance-generation macro. |

| 12 | Define this compile-time name or instance-generation macro. |

| 13 | Define this compile-time name or instance-generation macro. |

| 14 | Define this compile-time name or instance-generation macro. |

| 15 | Define the fields used by this structure or instance. |

| 16 | Complete the current declaration or update the shown state. |

| 17 | Close the current scope or structure definition. |

| 18 | Define the fields used by this structure or instance. |

| 19 | Complete the current declaration or update the shown state. |

| 20 | Declare the local value, buffer or state used below. |

| 21 | Declare the local value, buffer or state used below. |

| 22 | Close the current scope or structure definition. |

| 23 | Declare a private helper or callback function. |

| 24 | Declare the local value, buffer or state used below. |

| 25 | Begin the function or control-flow body. |

| 26 | Declare the local value, buffer or state used below. |

| 27 | Write the register pointer, then read in one transaction. |

| 28 | Use the actual object size to avoid a mismatched byte count. |

| 29 | Handle the negative error before using the result. |

| 30 | Decode the two bytes in most-significant-byte order. |

| 31 | Return the result to the caller without hiding errors. |

| 32 | Close the current scope or structure definition. |

### Explanation

Create drivers/td_tmp102.c with this first part. Append parts two and three from the following pages. All includes, constants and types needed by the complete driver are present here.

The register helper is synchronous, so its stack buffers remain valid until the transfer finishes. sys_get_be16() explicitly decodes most-significant-byte-first data without alignment assumptions. The output value is written only after a successful transfer.

The config object holds fixed bus coordinates. The data object holds a mutex and cached reading. valid prevents an uninitialized zero value from masquerading as a real measurement. Keeping these responsibilities separate makes multiple instances straightforward.



## 67. Driver source part two and sample fetch

Fetch invalidates old data, reads the target, decodes and updates the cache.

### Source listing 1 (c)

```c

static int td_fetch(const struct device *dev, /* Declare a private helper or callback function. */
                    enum sensor_channel chan) /* Complete the current declaration or update the shown state. */
{ /* Begin the function or control-flow body. */
    const struct td_config *cfg = dev->config; /* Access this instance’s immutable driver configuration. */
    struct td_data *data = dev->data; /* Access this instance’s private mutable state. */
    if (chan != SENSOR_CHAN_ALL && /* Check this condition before taking the following path. */
        chan != SENSOR_CHAN_AMBIENT_TEMP) { /* Complete the current declaration or update the shown state. */
        return -ENOTSUP; /* Reject an unsupported channel or operating mode. */
    } /* Close the current scope or structure definition. */
    k_mutex_lock(&data->lock, K_FOREVER); /* Acquire the per-instance lock before shared access. */
    data->valid = false; /* Invalidate the cache so stale data cannot appear fresh. */
    uint16_t word; /* Declare the local value, buffer or state used below. */
    int ret = td_read16(cfg, TD_REG_TEMP, &word); /* Declare the local value, buffer or state used below. */
    if (ret == 0) { /* Continue only when the previous operation succeeded. */
        int32_t code = word >> 4; /* Extract the 12-bit normal-mode measurement field. */
        if (code & 0x800) code -= 4096; /* Sign-extend the 12-bit two’s-complement value. */
        data->micro_c = code * 62500; /* Convert 0.0625 degrees per count to microdegrees. */
        data->valid = true; /* Publish a valid cache only after successful conversion. */
    } /* Close the current scope or structure definition. */
    k_mutex_unlock(&data->lock); /* Release the lock on every operation exit path. */
    return ret; /* Return the result to the caller without hiding errors. */
} /* Close the current scope or structure definition. */

```

| Line | Meaning |

| --- | --- |

| 1 | Declare a private helper or callback function. |

| 2 | Complete the current declaration or update the shown state. |

| 3 | Begin the function or control-flow body. |

| 4 | Access this instance’s immutable driver configuration. |

| 5 | Access this instance’s private mutable state. |

| 6 | Check this condition before taking the following path. |

| 7 | Complete the current declaration or update the shown state. |

| 8 | Reject an unsupported channel or operating mode. |

| 9 | Close the current scope or structure definition. |

| 10 | Acquire the per-instance lock before shared access. |

| 11 | Invalidate the cache so stale data cannot appear fresh. |

| 12 | Declare the local value, buffer or state used below. |

| 13 | Declare the local value, buffer or state used below. |

| 14 | Continue only when the previous operation succeeded. |

| 15 | Extract the 12-bit normal-mode measurement field. |

| 16 | Sign-extend the 12-bit two’s-complement value. |

| 17 | Convert 0.0625 degrees per count to microdegrees. |

| 18 | Publish a valid cache only after successful conversion. |

| 19 | Close the current scope or structure definition. |

| 20 | Release the lock on every operation exit path. |

| 21 | Return the result to the caller without hiding errors. |

| 22 | Close the current scope or structure definition. |

### Explanation

Append this function to drivers/td_tmp102.c. It accepts the ambient-temperature channel or the fetch-all request. It invalidates the cache before attempting the transfer and marks it valid only after successful conversion.

The mutex is released on both successful and failed transfers. This is a critical property: returning early from inside the locked region would deadlock later calls. The helper preserves the I2C error code so the application can distinguish failure from a valid reading.

The arithmetic uses a positive intermediate extracted from the unsigned register word, then explicitly converts a 12-bit negative value by subtracting 4096. This avoids an implementation-defined signed right shift. The multiplication remains within int32_t for the supported field range.

The function performs no logging while holding the lock. A product may add rate-limited diagnostics, but the driver should not flood a shared UART or hide errors through endless retries. The application owns the decision about how often to retry and whether to publish a fault state.

Contract reminder

This decoder assumes normal mode remains configured after initialization. Another component must not change the TMP102 mode behind the driver’s back. Supporting dynamic mode changes requires synchronized configuration and a matching decode path.



## 68. Driver source part three and initialization

Get returns cached data. Init checks the bus and supported device mode.

### Source listing 1 (c)

```c

static int td_get(const struct device *dev, /* Declare a private helper or callback function. */
                  enum sensor_channel chan, struct sensor_value *val) /* Complete the current declaration or update the shown state. */
{ /* Begin the function or control-flow body. */
    struct td_data *data = dev->data; /* Access this instance’s private mutable state. */
    if (chan != SENSOR_CHAN_AMBIENT_TEMP) return -ENOTSUP; /* Check this condition before taking the following path. */
    k_mutex_lock(&data->lock, K_FOREVER); /* Acquire the per-instance lock before shared access. */
    int ret = 0; /* Declare the local value, buffer or state used below. */
    if (!data->valid) { /* Reject a read when no successful sample is cached. */
        ret = -EAGAIN; /* Complete the current declaration or update the shown state. */
    } else { /* Handle the alternative or successful path. */
        val->val1 = data->micro_c / 1000000; /* Store the whole-degree component, truncating toward zero. */
        val->val2 = data->micro_c % 1000000; /* Store the signed fractional component in microdegrees. */
    } /* Close the current scope or structure definition. */
    k_mutex_unlock(&data->lock); /* Release the lock on every operation exit path. */
    return ret; /* Return the result to the caller without hiding errors. */
} /* Close the current scope or structure definition. */

static int td_init(const struct device *dev) /* Declare a private helper or callback function. */
{ /* Begin the function or control-flow body. */
    const struct td_config *cfg = dev->config; /* Access this instance’s immutable driver configuration. */
    struct td_data *data = dev->data; /* Access this instance’s private mutable state. */
    k_mutex_init(&data->lock); /* Initialize this instance’s mutex before use. */
    data->valid = false; /* Invalidate the cache so stale data cannot appear fresh. */
    if (!i2c_is_ready_dt(&cfg->bus)) return -ENODEV; /* Check controller readiness, not sensor acknowledgement. */
    uint16_t config; /* Declare the local value, buffer or state used below. */
    int ret = td_read16(cfg, TD_REG_CONFIG, &config); /* Declare the local value, buffer or state used below. */
    if (ret < 0) return ret; /* Handle the negative error before using the result. */
    if (config & (TD_CFG_EXTENDED | TD_CFG_SHUTDOWN)) { /* Check this condition before taking the following path. */
        return -ENOTSUP; /* Reject an unsupported channel or operating mode. */
    } /* Close the current scope or structure definition. */
    return 0; /* Return the result to the caller without hiding errors. */
} /* Close the current scope or structure definition. */

```

| Line | Meaning |

| --- | --- |

| 1 | Declare a private helper or callback function. |

| 2 | Complete the current declaration or update the shown state. |

| 3 | Begin the function or control-flow body. |

| 4 | Access this instance’s private mutable state. |

| 5 | Check this condition before taking the following path. |

| 6 | Acquire the per-instance lock before shared access. |

| 7 | Declare the local value, buffer or state used below. |

| 8 | Reject a read when no successful sample is cached. |

| 9 | Complete the current declaration or update the shown state. |

| 10 | Handle the alternative or successful path. |

| 11 | Store the whole-degree component, truncating toward zero. |

| 12 | Store the signed fractional component in microdegrees. |

| 13 | Close the current scope or structure definition. |

| 14 | Release the lock on every operation exit path. |

| 15 | Return the result to the caller without hiding errors. |

| 16 | Close the current scope or structure definition. |

| 17 | Declare a private helper or callback function. |

| 18 | Begin the function or control-flow body. |

| 19 | Access this instance’s immutable driver configuration. |

| 20 | Access this instance’s private mutable state. |

| 21 | Initialize this instance’s mutex before use. |

| 22 | Invalidate the cache so stale data cannot appear fresh. |

| 23 | Check controller readiness, not sensor acknowledgement. |

| 24 | Declare the local value, buffer or state used below. |

| 25 | Declare the local value, buffer or state used below. |

| 26 | Handle the negative error before using the result. |

| 27 | Check this condition before taking the following path. |

| 28 | Reject an unsupported channel or operating mode. |

| 29 | Close the current scope or structure definition. |

| 30 | Return the result to the caller without hiding errors. |

| 31 | Close the current scope or structure definition. |

### Explanation

Append these functions after td_fetch(). The getter returns the cached value under the same lock. Initialization verifies the bus and rejects modes that the educational decoder does not implement.

C integer division truncates toward zero, so a negative fractional reading can have val1 equal to zero and val2 negative. This is why the application later formats a signed total rather than printing the two fields naively.

Initialization reads configuration but does not prove a unique chip identity. It also does not force a new conversion. The application waits before its first sample; a production design should derive startup timing from the selected sensor mode and datasheet.



## 69. Register the sensor API and device instances

The API table is shared. Config, lock and sample cache belong to each instance.

### Source listing 1 (c)

```c

static DEVICE_API(sensor, td_api) = { /* Place the shared operation table in the sensor API class. */
    .sample_fetch = td_fetch, /* Bind the named field to this value or implementation. */
    .channel_get = td_get, /* Bind the named field to this value or implementation. */
}; /* Close the current scope or structure definition. */

#define TD_DEFINE(inst) /* Define this compile-time name or instance-generation macro. */ \
    static struct td_data td_data_##inst; /* Continue the multi-line driver instantiation macro. */ \
    static const struct td_config td_cfg_##inst = { /* Keep fixed configuration in persistent, read-only storage. */ \
        .bus = I2C_DT_SPEC_INST_GET(inst), /* Build the bus specification for this driver instance. */ \
    }; /* Close the current scope or structure definition. */ \
    DEVICE_DT_INST_DEFINE(inst, td_init, NULL, /* Register the object, init callback, state and API. */ \
        &td_data_##inst, &td_cfg_##inst, /* Continue the multi-line driver instantiation macro. */ \
        POST_KERNEL, CONFIG_SENSOR_INIT_PRIORITY, &td_api); /* Complete the current declaration or update the shown state. */

DT_INST_FOREACH_STATUS_OKAY(TD_DEFINE) /* Generate a device instance for each enabled matching node. */

```

| Line | Meaning |

| --- | --- |

| 1 | Place the shared operation table in the sensor API class. |

| 2 | Bind the named field to this value or implementation. |

| 3 | Bind the named field to this value or implementation. |

| 4 | Close the current scope or structure definition. |

| 5 | Define this compile-time name or instance-generation macro. |

| 6 | Continue the multi-line driver instantiation macro. |

| 7 | Keep fixed configuration in persistent, read-only storage. |

| 8 | Build the bus specification for this driver instance. |

| 9 | Close the current scope or structure definition. |

| 10 | Register the object, init callback, state and API. |

| 11 | Continue the multi-line driver instantiation macro. |

| 12 | Complete the current declaration or update the shown state. |

| 13 | Generate a device instance for each enabled matching node. |

### Explanation

Append this final block to drivers/td_tmp102.c after the three source parts. It connects the implementation functions to Zephyr’s sensor subsystem and generates one instance for each enabled matching node.

The API table is shared because the implementation is the same for every instance. The configuration and mutable data are per-instance because address, bus and cached state can differ. DEVICE_DT_INST_DEFINE also registers the initialization callback at POST_KERNEL.

CONFIG_SENSOR_INIT_PRIORITY must place the sensor after its bus dependencies in the actual build. Inspect the controller priority and initialization result rather than assuming the dependency graph repairs an incorrect ordering. The driver’s bus-readiness check prevents it from blindly using an unavailable controller.

Modern Zephyr expects DEVICE_API for upstream subsystem API tables. If your older checkout lacks this macro, use that version’s documented driver pattern or upgrade the example deliberately. Do not remove it blindly from a current tree where subsystem API-class validation depends on it.

Expansion exercise

Add a second external TMP102 at a different valid address with the same compatible. Predict which objects are duplicated and which remain shared. Then choose one through ambient-temp. The application should not depend on whether the selected device was assigned instance index zero or one.

Final assembly check

The driver file now contains includes and types, td_read16, td_fetch, td_get, td_init, td_api and TD_DEFINE in that order. There are no placeholder helper functions in the complete driver source.



## 70. Complete sensor application

A sensor application should depend on the sensor contract rather than private I2C registers.

### Source listing 1 (c)

```c

#include <zephyr/kernel.h> /* Import zephyr/kernel.h declarations. */
#include <zephyr/device.h> /* Import zephyr/device.h declarations. */
#include <zephyr/drivers/sensor.h> /* Import zephyr/drivers/sensor.h declarations. */
#include <zephyr/sys/printk.h> /* Import zephyr/sys/printk.h declarations. */
#include <zephyr/sys/util.h> /* Import zephyr/sys/util.h declarations. */
#include <stdint.h> /* Import stdint.h declarations. */

#define TEMP_NODE DT_ALIAS(ambient_temp) /* Select the application role using a normalized alias token. */
BUILD_ASSERT(DT_NODE_HAS_STATUS(TEMP_NODE, okay), /* Reject an invalid hardware assumption at build time. */
             "Enable ambient-temp in the overlay"); /* Complete the current declaration or update the shown state. */
static const struct device *const sensor = DEVICE_DT_GET(TEMP_NODE); /* Obtain the linked device object selected by this node. */

int main(void) /* Declare the local value, buffer or state used below. */
{ /* Begin the function or control-flow body. */
    if (!device_is_ready(sensor)) { /* Check that device initialization succeeded. */
        printk("Sensor init failed; inspect bus and mode\n"); /* Print the diagnostic or measurement in thread context. */
        return 0; /* Return the result to the caller without hiding errors. */
    } /* Close the current scope or structure definition. */
    k_msleep(1000); /* Conservative teaching startup interval. */ /* Sleep in thread context and let other threads run. */
    for (;;) { /* Repeat the bounded work or application service loop. */
        struct sensor_value value; /* Complete the current declaration or update the shown state. */
        int ret = sensor_sample_fetch(sensor); /* Fetch a fresh sample into the driver’s private cache. */
        if (ret == 0) { /* Continue only when the previous operation succeeded. */
            ret = sensor_channel_get(sensor, /* Copy the requested cached channel into sensor_value. */
                SENSOR_CHAN_AMBIENT_TEMP, &value); /* Complete the current declaration or update the shown state. */
        } /* Close the current scope or structure definition. */
        if (ret < 0) { /* Handle the negative error before using the result. */
            printk("Temperature read failed: %d\n", ret); /* Print the diagnostic or measurement in thread context. */
        } else { /* Handle the alternative or successful path. */
            int64_t u = (int64_t)value.val1 * 1000000 + value.val2; /* Declare the local value, buffer or state used below. */
            const char *sign = u < 0 ? "-" : ""; /* Declare the local value, buffer or state used below. */
            uint64_t magnitude = u < 0 ? (uint64_t)(-u) : (uint64_t)u; /* Declare the local value, buffer or state used below. */
            printk("Temperature %s%u.%06u C\n", sign, /* Print the diagnostic or measurement in thread context. */
                (unsigned int)(magnitude / 1000000), /* Pass these arguments to the operation shown here. */
                (unsigned int)(magnitude % 1000000)); /* Pass these arguments to the operation shown here. */
        } /* Close the current scope or structure definition. */
        k_msleep(1000); /* Sleep in thread context and let other threads run. */
    } /* Close the current scope or structure definition. */
} /* Close the current scope or structure definition. */

```

| Line | Meaning |

| --- | --- |

| 1 | Import zephyr/kernel.h declarations. |

| 2 | Import zephyr/device.h declarations. |

| 3 | Import zephyr/drivers/sensor.h declarations. |

| 4 | Import zephyr/sys/printk.h declarations. |

| 5 | Import zephyr/sys/util.h declarations. |

| 6 | Import stdint.h declarations. |

| 7 | Select the application role using a normalized alias token. |

| 8 | Reject an invalid hardware assumption at build time. |

| 9 | Complete the current declaration or update the shown state. |

| 10 | Obtain the linked device object selected by this node. |

| 11 | Declare the local value, buffer or state used below. |

| 12 | Begin the function or control-flow body. |

| 13 | Check that device initialization succeeded. |

| 14 | Print the diagnostic or measurement in thread context. |

| 15 | Return the result to the caller without hiding errors. |

| 16 | Close the current scope or structure definition. |

| 17 | Sleep in thread context and let other threads run. |

| 18 | Repeat the bounded work or application service loop. |

| 19 | Complete the current declaration or update the shown state. |

| 20 | Fetch a fresh sample into the driver’s private cache. |

| 21 | Continue only when the previous operation succeeded. |

| 22 | Copy the requested cached channel into sensor_value. |

| 23 | Complete the current declaration or update the shown state. |

| 24 | Close the current scope or structure definition. |

| 25 | Handle the negative error before using the result. |

| 26 | Print the diagnostic or measurement in thread context. |

| 27 | Handle the alternative or successful path. |

| 28 | Declare the local value, buffer or state used below. |

| 29 | Declare the local value, buffer or state used below. |

| 30 | Declare the local value, buffer or state used below. |

| 31 | Print the diagnostic or measurement in thread context. |

| 32 | Pass these arguments to the operation shown here. |

| 33 | Pass these arguments to the operation shown here. |

| 34 | Close the current scope or structure definition. |

| 35 | Sleep in thread context and let other threads run. |

| 36 | Close the current scope or structure definition. |

| 37 | Close the current scope or structure definition. |

### Explanation

Create src/main.c with this complete file. It selects the sensor object, checks readiness, waits for startup conversion time and reads once per second. The signed microdegree formatting handles negative fractional values correctly.

The application contains no I2C address, register number or conversion formula. Those responsibilities belong to the hardware description and driver. The single owner loop also keeps each fetch/get pair associated without interleaving another application caller.



## 71. Build flash and verify the driver project

Link success proves the object exists. Bench measurements prove the external hardware works.

### Source listing 1 (sh)

```sh

# Line 1: Build in an isolated directory using the selected board.
# Line 2: Continue the command with its board, path or search arguments.
# Line 3: Pass this exact overlay list to CMake.
# Line 4: Flash the image from this build directory.
west build -p always -d build/td_tmp102 \
  -b frdm_rw612/rw612 /path/to/td_tmp102_app -- \
  -DDTC_OVERLAY_FILE=/path/to/td_tmp102_app/app.overlay
west flash -d build/td_tmp102

```

Shell note: the table below explains each physical line. Copy the original command without inserting comments between backslash continuations.

```sh

west build -p always -d build/td_tmp102 \
  -b frdm_rw612/rw612 /path/to/td_tmp102_app -- \
  -DDTC_OVERLAY_FILE=/path/to/td_tmp102_app/app.overlay
west flash -d build/td_tmp102

```

| Line | Meaning |

| --- | --- |

| 1 | Build in an isolated directory using the selected board. |

| 2 | Continue the command with its board, path or search arguments. |

| 3 | Pass this exact overlay list to CMake. |

| 4 | Flash the image from this build directory. |

### Explanation

After adapting app.overlay, build the application with a clean directory. Use your locally supported board target. Run the commands from an activated Zephyr development environment.

Before flashing, inspect the generated DTS for the custom compatible and the address. Confirm CONFIG_TD_TMP102=y in .config and confirm that drivers/td_tmp102.c was compiled. A successful application link proves that the selected sensor object exists, not that the external hardware works.

At boot, the driver reads configuration. If the sensor is absent, the bus is unavailable or the mode is unsupported, the application prints an initialization-failure message. Use a debugger breakpoint in td_init to inspect the specific return code; device_is_ready() gives a readiness result rather than the full diagnostic history.

For a working sensor, the first printed result should appear after the startup wait. A room-temperature value is plausible but is not an accuracy calibration. Compare raw bytes and a reference instrument when evaluating measurement quality.

Troubleshooting order

Check overlay selection, binding match, source inclusion, device initialization, address ACK and byte decoding in that order. If initialization fails because shutdown mode is set, restore a supported configuration through a controlled hardware/diagnostic procedure. Do not add an unexplained register write to the application simply to bypass the driver’s contract.

Validation status

These listings are complete source examples subject to the stated board adaptation. They were reviewed for structure, ownership and arithmetic, but no Zephyr target build or hardware execution was performed during document preparation. Record your own successful build revision and bench results before treating the project as validated training firmware.



## 72. Test the driver beyond room temperature

Negative values and failed reads reveal bugs that room-temperature demos miss.

### Additional teaching fragment (c)

```c

/* Host-test fragment: normal-mode temperature decoding. */
assert(decode(0x1900) == 25000000); /* Fail the host test if the decoded value is incorrect. */
assert(decode(0xFFF0) == -62500); /* Fail the host test if the decoded value is incorrect. */
assert(decode(0xE700) == -25000000); /* Fail the host test if the decoded value is incorrect. */

```

| Line | Meaning |

| --- | --- |

| 1 | Host-test fragment: normal-mode temperature decoding. |

| 2 | Fail the host test if the decoded value is incorrect. |

| 3 | Fail the host test if the decoded value is incorrect. |

| 4 | Fail the host test if the decoded value is incorrect. |

### Explanation

Separate pure conversion tests, driver behavior tests and hardware integration tests. A temperature sensor that prints a plausible room value can still mishandle negative values, stale cache or failed transfers.

For host-side arithmetic testing, extract the decode calculation into a pure function and feed the table values. For Zephyr-level tests, use ztest and a suitable I2C emulator or fake transfer boundary. The emulator should check address, register pointer, byte count and transaction shape, not merely return a constant temperature [R20].

Failure injection should include an error after a previously successful sample. Verify that channel_get does not expose the old sample as valid. Also test a failed initialization and confirm that application readiness checks prevent normal use.

Concurrency testing

Run two callers against one instance and verify memory integrity. Then demonstrate that per-method locking does not promise a specific fetch/get pairing. Use an application owner or outer lock if that stronger contract is required.

Hardware tests

Check cold boot, reset without power cycling, temporary disconnection and long-duration sampling. Record address straps, power rail and firmware revision. A conversion unit test validates arithmetic; it does not validate pinctrl, pull-ups, interrupt behavior or electrical timing.



## 73. Combine GPIO UART and the sensor coherently

One acquisition owner publishes explicit validity, timestamp and error state.

### Source listing 1 (c)

```c

/* Application data model fragment. */
struct temperature_report { /* Define the fields used by this structure or instance. */
    int64_t timestamp_ms; /* Declare the local value, buffer or state used below. */
    int32_t micro_c; /* Declare the local value, buffer or state used below. */
    int error; /* Declare the local value, buffer or state used below. */
    bool valid; /* Declare the local value, buffer or state used below. */
}; /* Close the current scope or structure definition. */
K_MSGQ_DEFINE(reports, sizeof(struct temperature_report), 8, 8); /* Allocate a persistent bounded queue with copied items. */

```

| Line | Meaning |

| --- | --- |

| 1 | Application data model fragment. |

| 2 | Define the fields used by this structure or instance. |

| 3 | Declare the local value, buffer or state used below. |

| 4 | Declare the local value, buffer or state used below. |

| 5 | Declare the local value, buffer or state used below. |

| 6 | Declare the local value, buffer or state used below. |

| 7 | Close the current scope or structure definition. |

| 8 | Allocate a persistent bounded queue with copied items. |

### Explanation

A useful training application reads temperature, indicates status on an LED and accepts commands over UART. Give each responsibility a clear owner. One acquisition thread owns sensor fetch/get, one transport thread owns UART framing, and one application state machine decides the LED state.

Publish a message containing temperature, timestamp, validity and an error code. A message queue makes the transfer explicit. The UART thread can format or serialize the message without holding the sensor driver’s mutex. A button callback should request an action through a queue or work item rather than directly performing a sensor read.

Choose what happens when the queue is full. For periodic telemetry, dropping an older sample may be preferable to blocking acquisition indefinitely. For alarms, preserving the event or latching an alarm state may be required. The choice belongs to the application’s requirements.

A concrete command flow

The UART parser validates a complete SAMPLE command and enqueues a request. The acquisition thread fetches the sensor, creates a report and enqueues it. The transport thread sends a framed response. The state machine updates the LED from the report’s validity and threshold state. No ISR waits for I2C or UART completion.

Acceptance criteria

Commands remain parseable while periodic reports are sent. Sensor failures produce explicit invalid reports. Button bounce does not create unbounded requests. UART overflow is observable. No component writes directly to another component’s private driver data.

Extension

Add sequence numbers to requests and reports so a response can be matched to its command. This becomes important when several requests are queued or a sensor operation fails and completes later than expected.



## 74. A practical debugging and review checklist

A diagnosis should name the failing layer and the evidence needed next.

### Additional teaching fragment (sh)

```sh

# Line 1: Search the named source or generated artifact for evidence.
# Line 2: Search the named source or generated artifact for evidence.
# Line 3: Search the named source or generated artifact for evidence.
rg -n 'techdhaba,tmp102-training' build/td_tmp102/zephyr/zephyr.dts
rg -n 'CONFIG_TD_TMP102=y' build/td_tmp102/zephyr/.config
rg -n 'td_tmp102.c' build/td_tmp102/compile_commands.json

```

Shell note: the table below explains each physical line. Copy the original command without inserting comments between backslash continuations.

```sh

rg -n 'techdhaba,tmp102-training' build/td_tmp102/zephyr/zephyr.dts
rg -n 'CONFIG_TD_TMP102=y' build/td_tmp102/zephyr/.config
rg -n 'td_tmp102.c' build/td_tmp102/compile_commands.json

```

| Line | Meaning |

| --- | --- |

| 1 | Search the named source or generated artifact for evidence. |

| 2 | Search the named source or generated artifact for evidence. |

| 3 | Search the named source or generated artifact for evidence. |

### Explanation

Start with the earliest failing layer and move downward only after its evidence is correct. This prevents random changes to overlays, code and wiring from obscuring the actual cause.

Review the complete project by explaining one successful read without skipping layers. Then explain one failure: absent sensor, wrong alias, missing driver or unsupported mode. A strong explanation identifies both the responsible layer and the next measurement needed.

Code review questions

Are callback objects and buffers long-lived enough? Are negative GPIO errors distinguished from active state? Are all lock exit paths balanced? Are I2C addresses unshifted? Are UART FIFO partial counts respected? Does async code wait for ownership release? Does a failed fetch invalidate or clearly label old data?

Completion exercise

Teach the flow to another engineer using your own generated DTS, driver source and captured bus transaction. If you can connect a named application API call to a specific hardware transaction and explain the return path, you understand the model well enough to begin reviewing real drivers.



## 75. Official references and continued study

Use the chapter sequence to connect the hardware description to observable behavior.

### Explanation

Reviewed 4 November 2026. The /latest URLs track development documentation; use the matching version and source revision for your firmware. Reference labels identify further reading, not a claim that every teaching example is an upstream sample.

[R1] Device driver model  https://docs.zephyrproject.org/latest/kernel/drivers/index.html

[R2] Devicetree howtos  https://docs.zephyrproject.org/latest/build/dts/howtos.html

[R3] DTS syntax and structure  https://docs.zephyrproject.org/latest/build/dts/intro-syntax-structure.html

[R4] Binding syntax  https://docs.zephyrproject.org/latest/build/dts/bindings-syntax.html

[R5] Devicetree C API  https://docs.zephyrproject.org/latest/build/dts/api/api.html

[R6] Devicetree troubleshooting  https://docs.zephyrproject.org/latest/build/dts/troubleshooting.html

[R7] Pin control  https://docs.zephyrproject.org/latest/hardware/pinctrl/index.html

[R8] FRDM RW612 board  https://docs.zephyrproject.org/latest/boards/nxp/frdm_rw612/doc/index.html

[R9] GPIO API  https://docs.zephyrproject.org/latest/doxygen/html/group__gpio__interface.html

[R10] UART overview  https://docs.zephyrproject.org/latest/hardware/peripherals/uart.html

[R11] UART interrupt API  https://docs.zephyrproject.org/latest/doxygen/html/group__uart__interrupt.html

[R12] UART async API  https://docs.zephyrproject.org/latest/doxygen/html/group__uart__async.html

[R13] I2C API  https://docs.zephyrproject.org/latest/doxygen/html/group__i2c__interface.html

[R14] Sensor fetch and get  https://docs.zephyrproject.org/latest/hardware/peripherals/sensor/fetch_and_get.html

[R15] Texas Instruments TMP102 datasheet  https://www.ti.com/lit/ds/symlink/tmp102.pdf

[R16] Zephyr getting started  https://docs.zephyrproject.org/latest/develop/getting_started/index.html

[R17] Runtime device PM  https://docs.zephyrproject.org/latest/services/pm/device_runtime.html

[R18] Initialization API  https://docs.zephyrproject.org/latest/doxygen/html/group__sys__init.html

[R19] Workqueues  https://docs.zephyrproject.org/latest/kernel/services/threads/workqueue.html

[R20] Testing with ztest  https://docs.zephyrproject.org/latest/develop/test/ztest.html

Next steps

Build the GPIO laboratory first, then UART, then the external sensor. Compare the educational driver with the upstream TMP102 implementation and identify additional supported modes, configuration options and lifecycle behavior before using it as a production reference.