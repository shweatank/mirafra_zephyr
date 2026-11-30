# TechDhaba Zephyr Day 5 Masterclass

**Interrupts, Timers and Device Driver Model**

Presenter: Prashant Soni  
API baseline: Zephyr 4.2  
Style: simple language, concepts before code

This lesson follows Day 5 of the supplied seven-day outline and builds on the Day 3 thread/workqueue and Day 4 IPC material. The API examples use Zephyr 4.2 references where available. The current official interrupt and timer conceptual pages supplement unavailable release-page URLs.

## How to use this material

Read the short learner explanation first, then use the teaching notes to discuss behavior and limits. Short slide code blocks are fragments unless explicitly identified as a complete lab. The appendix contains complete source files and build instructions.

## Scope and prerequisites

A configured Zephyr workspace, the correct board target, and the appropriate toolchain are required. Hardware labs need a board with suitable GPIO and UART support. No universal FRDM-RW612/STM32 pin assignment is assumed. IRQ priority, direct interrupts, zero-latency support, and DMA details depend on the architecture and driver.

## Important terminology

`IRQ_CONNECT()` supplies a static interrupt connection. `irq_connect_dynamic()` connects at runtime. A direct ISR and a zero-latency interrupt describe different properties. A kernel timer expiry runs in interrupt context. A workqueue handler runs in a thread.

## 01. Zephyr Day 5

**TECHDHABA**

Interrupts, timers and device drivers  
Explained step by step  
Prashant Soni

**Teaching notes**

Audience: embedded engineers who have completed Days 1 to 4. The day follows the supplied seven-day training outline. Examples target Zephyr 4.2 APIs. Interrupt internals and timers also cite the current official conceptual documentation where the 4.2 conceptual pages were unavailable. Hardware capabilities depend on the selected board and driver.

## 02. What you will learn

**DAY 5**

Respond to a hardware event.  
Move longer work into a thread.  
Use timers, GPIO and UART through drivers.

**Teaching notes**

By the end, learners should identify the context of every callback, select a safe notification method, explain the device object, and diagnose a UART configuration or buffer-lifetime failure. They should also explain who calls their code: the interrupt path, system clock handler, workqueue worker, driver, or application thread.

## 03. Our event-monitor example

**DAY 5**

A button produces an event.  
A timer produces a heartbeat.  
A worker handles events and reports results.

**Teaching notes**

Keep the example consistent throughout the class. A human press is irregular. A timer expiry is periodic. Both can notify normal thread code. The UART transports bytes to an external terminal. The synthetic driver lab isolates device-model concepts without pretending to access physical sensor registers.

## 04. A suggested teaching day

**DAY 5**

| Block | Minutes |
| --- | --- |
| Interrupts and offloading | 70 |
| Timers and first lab | 55 |
| Device model and driver lab | 75 |
| GPIO callback and debounce lab | 65 |
| UART modes and lab | 75 |
| Review and exercises | 20 |

**Teaching notes**

This is a six-hour teaching allocation, excluding breaks. Move UART async buffer handling into an extension session if learners need more time on GPIO or the device model. Use a 10-minute explanation, a short code walkthrough, and an observable experiment for each core block.

## 05. What Days 3 and 4 gave us

**RECAP**

| Earlier tool | How Day 5 uses it |
| --- | --- |
| Thread | Runs the longer operation |
| Workqueue | Handles a deferred job |
| Message queue | Carries copied event records |
| Atomic counter | Counts events or drops |

**Teaching notes**

The new idea is where an event originates. A thread can often wait. An interrupt handler must finish promptly. The queue and worker patterns learned previously let us connect the two contexts.

## 06. Who calls this function?

**CONTEXT**

| Function | Typical caller or context |
| --- | --- |
| main() | Zephyr main thread |
| Regular ISR | Interrupt dispatch path |
| k_timer expiry | System clock interrupt handler |
| k_work handler | Workqueue thread |
| UART callback | Driver-dependent, often ISR |

**Teaching notes**

A function name alone does not establish execution context. Read the API contract. Treat hardware GPIO callbacks and UART callbacks conservatively as interrupt context unless the relevant driver documents otherwise. Workqueue handlers execute in a thread.

Reference: https://docs.zephyrproject.org/latest/kernel/services/timing/timers.html

## 07. An interrupt is an urgent notification

**INTERRUPTS**

Hardware raises an interrupt request.  
The CPU runs an interrupt handler.  
Thread execution can continue afterward.

**Teaching notes**

An ISR is an interrupt service routine. A UART may signal received bytes. A GPIO controller may signal a pin edge. On interrupt exit, the kernel may select a different ready thread, so the interrupted thread need not resume immediately. Ordinary cooperative threads still allow interrupts unless interrupts are masked.

Reference: https://docs.zephyrproject.org/latest/kernel/services/interrupts.html

## 08. Polling and interrupts

**INTERRUPTS**

| Polling | Interrupts |
| --- | --- |
| Code checks for an event | Hardware signals the event |
| Repeated checks use CPU time | CPU responds when signalled |
| Useful for simple transfers | Useful for asynchronous events |

**Teaching notes**

Polling can be appropriate for a tiny boot-time transaction or a simple demonstration. An interrupt adds setup and concurrency concerns. Choose based on latency, CPU use, expected traffic, and driver support, not on an assumption that every interrupt design is faster.

Reference: https://docs.zephyrproject.org/latest/kernel/services/interrupts.html

## 09. The interrupt path

**INTERRUPTS**

| Step | What happens |
| --- | --- |
| 1 | Peripheral detects an event |
| 2 | Interrupt controller presents the IRQ |
| 3 | CPU enters the interrupt path |
| 4 | Driver services the source |
| 5 | Kernel may schedule a ready thread |

**Teaching notes**

On a Cortex-M MCU, the NVIC manages external interrupt enablement, pending state, and priority. The vector table starts the relevant interrupt path. Zephyr regular interrupts commonly use generated software dispatch metadata. Hardware acknowledgement rules belong to each peripheral manual. Avoid claiming that clearing the NVIC pending bit alone acknowledges every source.

Reference: https://docs.zephyrproject.org/latest/kernel/services/interrupts.html

## 10. IRQ priority and thread priority

**INTERRUPTS**

| IRQ priority | Thread priority |
| --- | --- |
| Orders hardware interrupts | Orders ready threads |
| Interpretation depends on architecture | Smaller Zephyr number is more urgent |
| Can allow interrupt nesting | Does not make a thread outrun an ISR |

**Teaching notes**

These are different priority domains. On Cortex-M, lower numerical hardware priority values represent higher urgency, but the implemented bit count and Zephyr reserved priority levels affect the usable range. Never copy a priority number without checking the board, architecture, and configuration.

Reference: https://docs.zephyrproject.org/latest/kernel/services/interrupts.html

## 11. A short ISR has a clear job

**INTERRUPTS**

Identify the event.  
Service or acknowledge its hardware source.  
Save a small record and notify a worker.

**Teaching notes**

Acknowledge in the order required by the hardware. For UART RX, draining the RX FIFO may itself service the condition. For a level-triggered GPIO interrupt, the asserted level may need to disappear. Do not blindly write a generic clear sequence to an unknown peripheral.

Reference: https://docs.zephyrproject.org/latest/kernel/services/interrupts.html

## 12. Calls inside a regular ISR

**INTERRUPTS**

| Usually suitable | Requires a different context |
| --- | --- |
| k_sem_give() | k_msleep() |
| k_msgq_put(..., K_NO_WAIT) | Waiting for queue space |
| k_work_submit() | k_mutex_lock() |
| Short atomic updates | Lengthy processing or printing |

**Teaching notes**

Check the individual API ISR contract. A no-wait parameter does not make every API ISR-safe. These examples concern ordinary kernel-aware ISRs. Zero-latency ISRs have stricter rules and must not use these kernel notification APIs.

Reference: https://docs.zephyrproject.org/latest/kernel/services/interrupts.html

## 13. A static interrupt connection

**INTERRUPTS**

The connection arguments resolve at build time.

```c
IRQ_CONNECT(MY_IRQ, MY_IRQ_PRIO,
            my_isr, DEVICE_GET(my_device), 0);
irq_enable(MY_IRQ);
```

**Teaching notes**

Illustrative driver-side fragment. MY_IRQ, MY_IRQ_PRIO, my_device, and my_isr represent actual SoC and driver definitions. IRQ_CONNECT may appear inside an init function, but it still describes a static connection. It does not automatically configure the peripheral, clear a stale peripheral event, or enable the peripheral interrupt source.

Reference: https://docs.zephyrproject.org/latest/kernel/services/interrupts.html

## 14. A dynamic interrupt connection

**INTERRUPTS**

The handler connection happens at runtime.

```c
irq_connect_dynamic(irq_number, irq_priority,
                    my_isr, context, 0);
irq_enable(irq_number);
```

**Teaching notes**

Illustrative fragment requiring supported architecture and CONFIG_DYNAMIC_INTERRUPTS=y. The return value is architecture-specific and is not a portable zero-success/negative-errno contract. Runtime connection is separate from dynamic allocation. Follow the architecture contract when replacing a handler while an IRQ could be active.

Reference: https://docs.zephyrproject.org/latest/kernel/services/interrupts.html

## 15. Static and dynamic are different

**INTERRUPTS**

| API | Connection type |
| --- | --- |
| IRQ_CONNECT() | Static, build-time metadata |
| irq_connect_dynamic() | Runtime connection |
| IRQ_DIRECT_CONNECT() | Direct interrupt connection |

**Teaching notes**

The original outline grouped IRQ_CONNECT with dynamic interrupts. This lesson uses the official distinction. Direct describes the interrupt entry path. Zero-latency describes interrupt priority and masking behavior. These are separate properties.

Reference: https://docs.zephyrproject.org/latest/kernel/services/interrupts.html

## 16. A direct ISR has a shorter entry path

**INTERRUPTS**

Exact support and entry rules depend on architecture.

```c
ISR_DIRECT_DECLARE(fast_isr)
{
    /* Service hardware using its documented sequence. */
    return 0;
}
IRQ_DIRECT_CONNECT(MY_IRQ, MY_PRIO, fast_isr, 0);
```

**Teaching notes**

Illustrative only. This is not a complete hardware driver. Direct ISR declarations and return conventions are architecture-specific. On supported architectures, a return value of 1 requests the interrupt footer scheduling check. A direct ISR is not automatically zero-latency. Follow architecture power-management and ISR restrictions.

Reference: https://docs.zephyrproject.org/latest/kernel/services/interrupts.html

## 17. Zero-latency interrupts have strict rules

**INTERRUPTS**

Supported architectures reserve urgent IRQ levels.  
Kernel interrupt masking may leave these IRQs enabled.  
Their handlers must avoid kernel APIs and shared kernel state.

**Teaching notes**

CONFIG_ZERO_LATENCY_IRQS and IRQ_ZERO_LATENCY are part of the supported architecture setup. These IRQs can interrupt code while kernel invariants are temporarily inconsistent. Do not give semaphores, submit work, allocate from the kernel heap, or touch kernel-managed data. They still have physical latency and can be delayed by hardware or more urgent exceptions.

Reference: https://docs.zephyrproject.org/latest/kernel/services/interrupts.html

## 18. Direct and zero-latency

**INTERRUPTS**

| Term | Main question |
| --- | --- |
| Direct ISR | Which entry path runs the handler? |
| Zero-latency IRQ | Which kernel masking affects this IRQ? |
| Ordinary ISR | May use documented ISR-safe kernel calls |

**Teaching notes**

A common supported zero-latency setup uses a direct connection plus IRQ_ZERO_LATENCY, subject to architecture requirements. A normal direct interrupt at a kernel-aware priority is a different case. Avoid turning the terms into synonyms.

Reference: https://docs.zephyrproject.org/latest/kernel/services/interrupts.html

## 19. A worker finishes the longer job

**OFFLOADING**

The ISR records the event quickly.  
A normal thread consumes the record.  
That thread can parse, report or wait as needed.

**Teaching notes**

The time until the worker runs depends on scheduling and queue load. Offloading reduces time in the ISR but does not promise zero application response delay. Count queue overflow so loss is visible. Data copied into a message queue can safely originate from a short-lived local record.

Reference: https://docs.zephyrproject.org/latest/kernel/services/interrupts.html

## 20. A semaphore signals an event

**OFFLOADING**

A binary semaphore remembers one pending signal.

```c
K_SEM_DEFINE(event_ready, 0, 1);

/* Ordinary ISR: */
k_sem_give(&event_ready);

/* Worker thread: */
k_sem_take(&event_ready, K_FOREVER);
```

**Teaching notes**

Several gives can merge when the limit is one. This is suitable for a flag such as recheck the device. Use a queue or an adequately sized counting mechanism when every event or payload matters. The worker should inspect and service the actual hardware state according to the driver design.

Reference: https://docs.zephyrproject.org/latest/kernel/services/interrupts.html

## 21. A message queue carries a small record

**OFFLOADING**

The queue copies the record before put returns.

```c
struct event { uint32_t sequence; };
K_MSGQ_DEFINE(events, sizeof(struct event), 8, 4);

/* Ordinary ISR, with e already populated: */
if (k_msgq_put(&events, &e, K_NO_WAIT) != 0) {
    atomic_inc(&dropped);
}
```

**Teaching notes**

e and dropped are declared by the complete lab. Queue depth eight is a teaching choice, not a universal capacity recommendation. Size depth using burst rate, processing delay, and acceptable loss. Keeping dropped as an atomic counter allows the reporting thread to read it safely.

Reference: https://docs.zephyrproject.org/latest/kernel/services/interrupts.html

## 22. One work item can combine requests

**OFFLOADING**

A work item requests a handler run.  
A separate counter or queue preserves event details.

```c
K_WORK_DEFINE(report_work, report_handler);

/* Ordinary ISR: */
int ret = k_work_submit(&report_work);
```

**Teaching notes**

Repeated submissions of the same already queued item can coalesce. A work item is not an unbounded list of events. If every record matters, put records into a queue and use an appropriate draining design. Keep system-workqueue handlers short so other shared jobs do not wait behind them.

Reference: https://docs.zephyrproject.org/4.2.0/kernel/services/threads/workqueue.html

## 23. A kernel timer watches the system clock

**TIMERS**

A duration sets the first expiry.  
A period sets later expiries.  
The expiry function runs in interrupt context.

**Teaching notes**

A k_timer is a software kernel object, not a dedicated hardware timer channel reserved for the application. Zephyr uses the system clock infrastructure to manage it. A hardware counter or PWM peripheral may be more appropriate for an accurately timed output waveform.

Reference: https://docs.zephyrproject.org/latest/kernel/services/timing/timers.html

## 24. A one-shot timer expires once

**TIMERS**

First expiry: about 500 ms later.  
Period zero: no automatic repeat.

```c
K_TIMER_DEFINE(deadline, deadline_expired, NULL);

/* In setup code: */
k_timer_start(&deadline, K_MSEC(500), K_NO_WAIT);
```

**Teaching notes**

deadline_expired must use the void handler(struct k_timer *) signature. The timeout is subject to kernel tick conversion, interrupt latency, and clock accuracy. An expiry becoming due and a worker acting on it are different timestamps.

Reference: https://docs.zephyrproject.org/latest/kernel/services/timing/timers.html

## 25. A periodic timer repeats

**TIMERS**

The first delay and the repeat period may differ.

```c
K_TIMER_DEFINE(heartbeat, heartbeat_expired, NULL);

k_timer_start(&heartbeat,
              K_MSEC(200),  /* First expiry. */
              K_MSEC(1000)); /* Later period. */
```

**Teaching notes**

The intended cadence is approximately 200 ms, then 1200 ms, then 2200 ms relative to the start. Periodic timers schedule against their intended expiry times, rather than simply adding the callback execution time to each period. Real delivery still has jitter and finite clock resolution.

Reference: https://docs.zephyrproject.org/latest/kernel/services/timing/timers.html

## 26. The expiry handler stays short

**TIMERS**

The worker does the printing or processing.

```c
static void heartbeat_expired(struct k_timer *timer)
{
    ARG_UNUSED(timer);
    k_sem_give(&heartbeat_ready);
}
```

**Teaching notes**

heartbeat_ready is a semaphore initialized before the timer starts. Do not sleep or take a mutex inside the expiry handler. A long expiry callback delays the interrupt path and can delay other timeouts. Use a queue if each expiry needs its own timestamp or sequence record.

Reference: https://docs.zephyrproject.org/latest/kernel/services/timing/timers.html

## 27. Timer expiry and delayed work

**TIMERS**

| k_timer expiry | k_work_delayable handler |
| --- | --- |
| Runs in system clock ISR | Runs in a workqueue thread |
| Must remain brief | Can use thread APIs carefully |
| Useful for brief notifications | Useful for deferred processing |

**Teaching notes**

A delayed work timeout makes a job eligible for queueing. The workqueue may already be busy, so actual handler start can be later. A sleeping work handler blocks its queue worker and delays other jobs. Separate queues can isolate latency-sensitive processing.

Reference: https://docs.zephyrproject.org/4.2.0/kernel/services/threads/workqueue.html

## 28. Stopping and restarting a timer

**TIMERS**

The application controls when the timer runs.

```c
k_timer_stop(&heartbeat);

/* A new start resets timer status and timeout. */
k_timer_start(&heartbeat, K_SECONDS(1), K_SECONDS(1));
```

**Teaching notes**

The optional stop callback runs in the context of the caller that stops an active timer, which can itself be a thread or an ISR. A natural one-shot expiry does not call that stop callback. Stopping is not a general synchronization barrier for arbitrary processing already offloaded to another context.

Reference: https://docs.zephyrproject.org/latest/kernel/services/timing/timers.html

## 29. A timestamp and a worker delay

**TIMERS**

| Measurement | What it includes |
| --- | --- |
| IRQ entry to ISR exit | Handler execution time |
| Event to worker start | IRQ handling plus scheduling delay |
| Event to report completion | Processing and output delay |

**Teaching notes**

Use a logic analyzer or oscilloscope and a spare GPIO to observe external event-to-handler timing. GPIO writes introduce measurement overhead. k_cycle_get_32 can measure short intervals, with unsigned subtraction for one counter wrap. Longer intervals, changing frequency, and cross-core clocks require additional care.

Reference: https://docs.zephyrproject.org/latest/kernel/services/interrupts.html

## 30. Timer events reach a worker

**LAB 1**

Start a timer every 250 ms.  
Copy one event record per expiry.  
Print records from the receiving thread.

**Teaching notes**

Open 01_timer_events in the lab package. The complete program uses a finite run, a sequence counter, a timestamp, and an atomic drop counter. It needs no GPIO or UART API configuration beyond a working console. Try native_sim if a compatible host setup is available. Timer callbacks demonstrate ISR context, not real external IRQ latency.

## 31. A queue overflow experiment

**LAB 1**

Make the timer faster.  
Make the consumer sleep after each event.  
Observe gaps and the drop counter.

**Teaching notes**

Use TIMER_MS=10 and WORKER_MS=100. With an eight-record queue, sustained producer traffic exceeds consumer capacity. Count lost records. Then compare increasing queue depth against reducing the input rate. A larger queue absorbs a burst but cannot fix a permanent throughput mismatch.

## 32. A device object represents one instance

**DEVICE MODEL**

One UART controller has one device object.  
The object links configuration, state and operations.  
The application calls a common API.

**Teaching notes**

A board may contain several UART and GPIO controller instances. The same driver source can serve several instances, each with its own immutable configuration and mutable runtime state. A devicetree node does not automatically guarantee that a device object was generated by a compiled driver.

Reference: https://docs.zephyrproject.org/4.2.0/kernel/drivers/index.html

## 33. The useful fields in struct device

**DEVICE MODEL**

| Field | Purpose |
| --- | --- |
| name | Instance name |
| config | Read-only instance settings |
| data | Mutable runtime state |
| api | Operations implemented by the driver |

**Teaching notes**

This is a teaching view, not the complete current ABI layout. Never manually recreate struct device. Use the real header and device definition macros. A base address belongs in config. A transfer-in-progress flag or a synchronization object belongs in data. Function pointers belong in the API structure.

Reference: https://docs.zephyrproject.org/4.2.0/kernel/drivers/index.html

## 34. The application calls a subsystem API

**DEVICE MODEL**

The driver supplies the controller-specific operation.

```c
const struct device *uart =
    DEVICE_DT_GET(DT_ALIAS(uartlab));

if (!device_is_ready(uart)) {
    return -ENODEV;
}
uart_poll_out(uart, 'A');
```

**Teaching notes**

uartlab is a custom devicetree alias supplied by the UART lab overlay. Include errno.h, zephyr/device.h, and zephyr/drivers/uart.h. The API wrapper dispatches through the device driver API. Application code does not need to know each vendor register layout.

Reference: https://docs.zephyrproject.org/4.2.0/kernel/drivers/index.html

## 35. What devicetree contributes

**DEVICE MODEL**

| Description | Example |
| --- | --- |
| Compatible string | Which binding describes this device |
| Register range | Where its registers live |
| Interrupt properties | Which IRQ and priority it uses |
| Pin control and status | Pins and enabled instance |

**Teaching notes**

The compatible string, driver implementation, Kconfig, CMake, and device-instantiation macros work together. Devicetree supplies hardware description and generated constants. It is not a runtime function that searches for a driver. An enabled node can still lack an instantiated device if its driver is not compiled.

Reference: https://docs.zephyrproject.org/4.2.0/kernel/drivers/index.html

## 36. Description, build and runtime

**DEVICE MODEL**

| Stage | What it contributes |
| --- | --- |
| Devicetree binding | Validates properties |
| Kconfig and CMake | Select and compile implementation |
| DEVICE_DT_INST_DEFINE | Defines an instance and boot init |
| Application API call | Uses the ready instance |

**Teaching notes**

Tie this back to Day 2. If an undefined __device_dts_ord symbol appears, inspect node status, compatible matching, Kconfig selection, source inclusion, and whether an instance macro actually generated the object. Changing a device_is_ready check cannot repair a missing link-time object.

Reference: https://docs.zephyrproject.org/4.2.0/kernel/drivers/index.html

## 37. Initialization follows ordered levels

**INITIALIZATION**

| Level | Typical role |
| --- | --- |
| PRE_KERNEL_1 | Early SoC resources |
| PRE_KERNEL_2 | Early dependent resources |
| POST_KERNEL | Drivers needing kernel services |
| APPLICATION | Later application initialization |

**Teaching notes**

The full level list also includes EARLY and, in relevant builds, SMP. PRE_KERNEL levels run before normal kernel services are available. POST_KERNEL and APPLICATION execute during main-thread startup, before application main. Dependencies must be ready before the client init routine uses them.

Reference: https://docs.zephyrproject.org/4.2.0/doxygen/html/group__sys__init.html

## 38. Initialization priority is another number

**INITIALIZATION**

It orders init routines inside one level.  
A smaller number initializes earlier.  
It does not change thread scheduling priority.

**Teaching notes**

For example, POST_KERNEL priority 50 runs before priority 80 in that level. A later initialization level does not jump ahead because of a smaller priority number. Use supported integer literal or Kconfig values, not an arbitrary expression. A bus-dependent sensor must respect the bus initialization order.

Reference: https://docs.zephyrproject.org/4.2.0/kernel/drivers/index.html

## 39. DEVICE_DT_GET and readiness

**INITIALIZATION**

Getting the pointer does not initialize the device.

```c
const struct device *dev = DEVICE_DT_GET(MY_NODE);

if (!device_is_ready(dev)) {
    printk("Device initialization did not succeed\n");
    return -ENODEV;
}
```

**Teaching notes**

MY_NODE represents a known enabled node with a generated device object. A readiness check verifies successful initialization. Deferred-init nodes are a special case and require an explicit device_init according to the device contract. The lab uses ordinary automatic initialization.

Reference: https://docs.zephyrproject.org/4.2.0/kernel/drivers/index.html

## 40. SYS_INIT runs a boot function

**INITIALIZATION**

It does not create a device object or a thread.

```c
static int app_setup(void)
{
    /* Brief application setup. */
    return 0;
}
SYS_INIT(app_setup, APPLICATION, 90);
```

**Teaching notes**

Include zephyr/init.h. In Zephyr 4.2 the SYS_INIT callback has the int function(void) form. A device init callback instead receives const struct device *. Use a device definition when you need per-instance configuration, runtime state, readiness, and an API.

Reference: https://docs.zephyrproject.org/4.2.0/doxygen/html/group__sys__init.html

## 41. A software device teaches the structure

**DRIVER LAB**

It stores a number in RAM.  
Its API reads and updates that number.  
A devicetree property supplies its initial value.

**Teaching notes**

This deliberately synthetic teaching device is not a hardware sensor driver. It teaches binding, instance creation, config, data, API dispatch, and automatic init on any suitable board. Real hardware drivers add registers, clocks, pin control, interrupts, power management, and hardware-specific validation.

## 42. Read-only configuration and mutable state

**DRIVER LAB**

Every instance receives its own config and data.

```c
struct demo_config {
    uint32_t initial_value;
};
struct demo_data {
    struct k_spinlock lock;
    uint32_t value;
};
```

**Teaching notes**

The lab stores the initial value in a const config object. data holds the changing value and a spinlock. The critical section only copies or changes an integer. It performs no blocking operation or output. The public teaching API is supervisor-only and performs a direct API-table cast.

## 43. A small API table

**DRIVER LAB**

Function pointers connect the API to its implementation.

```c
struct demo_api {
    int (*read)(const struct device *dev, uint32_t *value);
    int (*write)(const struct device *dev, uint32_t value);
};
```

**Teaching notes**

The complete lab provides inline wrappers, null-output checking, per-instance init, and spinlock protection. Established Zephyr subsystems use the subsystem/device API infrastructure including DEVICE_API and, when needed, generated syscall verification. This minimal private API intentionally avoids presenting a new public userspace subsystem.

Reference: https://docs.zephyrproject.org/4.2.0/kernel/drivers/index.html

## 44. Creating each device instance

**DRIVER LAB**

The complete macro appears in Lab 3.

```c
DEVICE_DT_INST_DEFINE(inst, demo_init, NULL,
                      &demo_data_##inst,
                      &demo_config_##inst,
                      POST_KERNEL, 80, &demo_api);
```

**Teaching notes**

inst is the instance index passed to the driver definition macro. The preceding NULL represents the optional power-management device pointer. DT_INST_FOREACH_STATUS_OKAY invokes the macro for matching enabled instances. Include the source through CMake and keep the local binding under dts/bindings.

## 45. The lab binding and overlay

**DRIVER LAB**

The YAML binding declares initial-value as an integer.

```c
/* app.overlay */
/ {
    demo0: demo {
        compatible = "techdhaba,day5-demo";
        initial-value = <10>;
        status = "okay";
    };
};
```

**Teaching notes**

The compatible is synthetic and used solely within this training application. The binding includes base.yaml and a required integer initial-value property. Source code defines DT_DRV_COMPAT techdhaba_day5_demo. Lab 3 adds a matching second node as an exercise to demonstrate per-instance state.

## 46. A driver debugging checklist

**DRIVER LAB**

| Symptom | First checks |
| --- | --- |
| No device symbol | Driver built and instance created? |
| Device not ready | Init return and dependencies? |
| Wrong behavior | Overlay and pin configuration? |
| Unexpected init order | west build -t initlevels |

**Teaching notes**

Inspect build/zephyr/zephyr.dts and build/zephyr/.config. Use a pristine rebuild after changing boards or fundamental configuration. Put breakpoints in the device init function, the subsystem API implementation, and the ISR or callback. Do not assume a successful compile proves electrical connectivity.

Reference: https://docs.zephyrproject.org/4.2.0/kernel/drivers/index.html

## 47. GPIO describes a digital pin

**GPIO**

A pin may be an input or an output.  
A controller owns a group of pins.  
Devicetree describes the pin and its flags.

**Teaching notes**

Use the board schematic and DTS to identify the physical pin. GPIO_DT_SPEC_GET produces a gpio_dt_spec containing the controller device pointer, pin number, and devicetree flags. An LED may be active-low, which changes the relation between logical active and physical voltage.

Reference: https://docs.zephyrproject.org/4.2.0/doxygen/html/group__gpio__interface.html

## 48. A devicetree GPIO specification

**GPIO**

The board needs a valid sw0 alias.

```c
static const struct gpio_dt_spec button =
    GPIO_DT_SPEC_GET(DT_ALIAS(sw0), gpios);

if (!gpio_is_ready_dt(&button)) {
    return -ENODEV;
}
int ret = gpio_pin_configure_dt(&button, GPIO_INPUT);
```

**Teaching notes**

The complete Lab 2 checks sw0 at compile time and checks all setup return values. The gpio-keys child node normally supplies board-appropriate active polarity and pulls. Internal pulls depend on hardware support. External switches need a defined voltage level and an appropriate pull resistor.

Reference: https://docs.zephyrproject.org/4.2.0/doxygen/html/group__gpio__interface.html

## 49. Logical state and electrical level

**GPIO**

| Operation | Uses active-low metadata? |
| --- | --- |
| gpio_pin_get_dt() | Yes, returns logical state |
| gpio_pin_set_dt() | Yes, takes logical state |
| gpio_pin_set_raw() | No, physical level |
| GPIO_INT_EDGE_TO_ACTIVE | Edge toward logical active |

**Teaching notes**

For an active-low button, logical 1 means pressed even though the pin is electrically low. For an active-low LED, gpio_pin_set_dt(&led, 1) requests illumination. This also explains why gpio_pin_set without DT flags in the earlier blink sample can invert the intended LED meaning.

Reference: https://docs.zephyrproject.org/4.2.0/doxygen/html/group__gpio__interface.html

## 50. A GPIO callback receives the event

**GPIO**

Treat a hardware GPIO callback as ISR context.

```c
static void button_irq(const struct device *port,
                       struct gpio_callback *cb,
                       gpio_port_pins_t pins)
{
    ARG_UNUSED(port); ARG_UNUSED(cb); ARG_UNUSED(pins);
    k_work_reschedule(&debounce_work, K_MSEC(30));
}
```

**Teaching notes**

The callback object and work object must have static or otherwise persistent lifetime. A memory-mapped controller commonly invokes this callback in interrupt context. Other controller implementations may differ. Keep the callback safe for ISR use and move pin rechecks and application output into the work handler.

Reference: https://docs.zephyrproject.org/4.2.0/doxygen/html/group__gpio__interface.html

## 51. Callback registration and interrupt enable

**GPIO**

Initialize work and state before enabling interrupts.

```c
gpio_init_callback(&button_cb, button_irq,
                   BIT(button.pin));
ret = gpio_add_callback(button.port, &button_cb);
/* Check ret before continuing. */
ret = gpio_pin_interrupt_configure_dt(
    &button, GPIO_INT_EDGE_BOTH);
```

**Teaching notes**

Lab 2 uses both edges so it can report a stable press and a stable release. Register the callback before enabling the event source. For a simpler press-only demonstration use GPIO_INT_EDGE_TO_ACTIVE, but that policy observes only active edges rather than every bounce transition.

Reference: https://docs.zephyrproject.org/4.2.0/doxygen/html/group__gpio__interface.html

## 52. One press may create several edges

**DEBOUNCE**

Mechanical contacts can bounce.  
The input can change several times briefly.  
The application needs a stable-state policy.

**Teaching notes**

Thirty milliseconds is a teaching parameter, not a universal physical specification. Measure the actual switch and define the desired response delay. Hardware filtering, interrupt filtering, periodic sampling, or a dedicated debounce state machine may be more suitable in a product.

## 53. Delayed work checks the settled input

**DEBOUNCE**

Each observed edge restarts a 30 ms delay.  
The handler reads the current logical level.  
A changed stable state produces one report.

**Teaching notes**

The simple Lab 2 pattern usually handles ordinary switch bounce. It is not a formal proof of an uninterrupted 30 ms quiet period under every race: an edge can arrive while the handler runs. A robust production version can track a timestamp or generation counter and verify the quiet interval before accepting a transition. Both edges improve the basic policy.

## 54. The debounce handler runs in a thread

**DEBOUNCE**

The complete lab also reports read errors.

```c
static void debounce_handler(struct k_work *work)
{
    ARG_UNUSED(work);
    int state = gpio_pin_get_dt(&button);
    if (state >= 0 && state != stable_state) {
        stable_state = state;
        printk("Button state: %d\n", state);
    }
}
```

**Teaching notes**

Only this workqueue worker updates stable_state after setup. Do not sleep for the debounce interval inside a GPIO callback or a shared work handler. Rescheduling models the delay without occupying the worker while the timeout runs. The system workqueue must still be available to execute the handler.

## 55. A debounced button and LED

**LAB 2**

Press and release the button.  
Observe one report per accepted state change.  
Compare raw edge count with accepted presses.

**Teaching notes**

The package contains the full C file, CMakeLists.txt, and prj.conf. It requires sw0. led0 is optional. The LED follows accepted logical button state. Use a separate pin and instrument if you want physical timing measurements. The default sample does not claim a quantified latency result.

## 56. UART carries a stream of bytes

**UART**

TX sends data and RX receives it.  
Both ends need matching serial settings.  
The application defines message boundaries.

**Teaching notes**

Start with the selected controller DTS settings and terminal configuration. A common teaching setting is 115200 baud, 8 data bits, no parity, and one stop bit, but verify the actual controller settings. Newline is an application convention. An RX callback chunk does not automatically equal one application message.

Reference: https://docs.zephyrproject.org/4.2.0/hardware/peripherals/uart.html

## 57. The three UART access modes

**UART**

| Mode | Typical application work |
| --- | --- |
| Polling | Check or send one byte directly |
| Interrupt-driven | Service UART FIFO in a callback |
| Async | Submit buffers and handle events |

**Teaching notes**

These are API styles. DMA is a hardware transfer engine often used by an async UART driver, and support is controller-dependent. DMA does not remove all interrupts: completion, errors, and buffer management still require events. Never enable interrupt-driven and async callbacks on the same UART simultaneously.

Reference: https://docs.zephyrproject.org/4.2.0/hardware/peripherals/uart.html

## 58. Polling starts with simple calls

**UART**

Input checks return promptly.  
Output may block while sending the byte.

```c
uint8_t byte;
if (uart_poll_in(uart, &byte) == 0) {
    uart_poll_out(uart, byte);
} else {
    k_msleep(1);
}
```

**Teaching notes**

Lab 4 includes this complete echo loop and readiness check. Sleeping only after no input avoids a continuous empty polling loop. This is still not appropriate for lossless high-rate reception without adequate hardware buffering. Output timing and traffic can delay the next input check.

Reference: https://docs.zephyrproject.org/4.2.0/hardware/peripherals/uart.html

## 59. A dedicated lab UART avoids contention

**UART**

The console may already own a UART.  
Shell or logging may also use it.  
The lab alias identifies a separate controller.

**Teaching notes**

For Labs 4 and 5, supply an overlay that assigns uartlab to an available enabled UART with valid pinctrl and baud settings. If intentionally reusing the console UART, disable every competing user and define another way to observe diagnostics. There is no universal UART pin assignment across FRDM-RW612 and STM32 boards.

## 60. Interrupt-driven RX needs a callback

**UART**

The callback drains bytes into a queue.

```c
ret = uart_irq_callback_user_data_set(
    uart, uart_isr, NULL);
if (ret == 0) {
    uart_irq_rx_enable(uart);
}
```

**Teaching notes**

Check that CONFIG_UART_INTERRUPT_DRIVEN is enabled and the selected driver implements the API. The callback should call uart_irq_update, inspect RX readiness, and read until the FIFO-read result indicates it has been drained. Parsing and printing belong in the consumer thread.

Reference: https://docs.zephyrproject.org/4.2.0/doxygen/html/group__uart__interrupt.html

## 61. The RX callback drains available bytes

**UART**

The complete Lab 5 counts bytes it cannot queue.

```c
if (!uart_irq_update(dev)) { return; }
if (uart_irq_rx_ready(dev)) {
    int n;
    do {
        n = uart_fifo_read(dev, buffer, sizeof(buffer));
        /* Copy n valid bytes to the application queue. */
    } while (n == sizeof(buffer));
}
```

**Teaching notes**

This fragment has a persistent declaration for buffer in the full callback body. A short FIFO read indicates the current receive FIFO has been drained as required by the API. A real driver or application must also decide how to handle error conditions and TX sources. Lab 5 only enables RX interrupts and echoes from the main thread.

Reference: https://docs.zephyrproject.org/4.2.0/doxygen/html/group__uart__interrupt.html

## 62. Interrupt-driven TX needs progress tracking

**UART**

uart_fifo_fill() may accept part of the buffer.  
Advance by the returned byte count.  
Disable the TX interrupt when no bytes remain.

**Teaching notes**

Leaving the transmit-ready interrupt enabled with no pending data can cause an interrupt storm. The required TX state must remain valid across callbacks and be protected according to the producer/ISR sharing protocol. The supplied RX lab deliberately uses polled TX in the consumer so the first experiment focuses on RX ownership.

Reference: https://docs.zephyrproject.org/4.2.0/doxygen/html/group__uart__interrupt.html

## 63. The async API owns buffers temporarily

**UART ASYNC**

A successful call starts a transfer.  
A later event reports its outcome.

```c
ret = uart_callback_set(uart, uart_event, NULL);

/* tx_buffer must stay valid until completion. */
ret = uart_tx(uart, tx_buffer, sizeof(tx_buffer),
              SYS_FOREVER_US);
```

**Teaching notes**

Check every return value. A static buffer has adequate lifetime but must also remain unchanged while owned by the driver. UART_TX_DONE reports completion. UART_TX_ABORTED may report a partial byte count and needs a retry or failure policy. Async callback execution context depends on the driver, so write it to be ISR-safe.

Reference: https://docs.zephyrproject.org/4.2.0/doxygen/html/group__uart__async.html

## 64. Important async events

**UART ASYNC**

| Event | Application meaning |
| --- | --- |
| UART_TX_DONE | TX buffer is available again |
| UART_RX_RDY | A valid byte range is available |
| UART_RX_BUF_REQUEST | Driver requests another buffer |
| UART_RX_BUF_RELEASED | Driver releases that RX buffer |
| UART_RX_DISABLED | Reception has stopped |

**Teaching notes**

UART_TX_ABORTED and UART_RX_STOPPED are also required failure paths. RX_RDY uses evt->data.rx.buf plus offset and len. Several RX_RDY events can reference one buffer. Do not equate a buffer event with a protocol frame. Ignore no failure event without a documented recovery policy.

Reference: https://docs.zephyrproject.org/4.2.0/doxygen/html/group__uart__async.html

## 65. RX data uses an offset and a length

**UART ASYNC**

A later event may describe another part of that buffer.

```c
const uint8_t *start =
    evt->data.rx.buf + evt->data.rx.offset;
size_t length = evt->data.rx.len;
/* Copy or process exactly these length bytes. */
```

**Teaching notes**

If a worker will process later, copy the described bytes into owned storage or implement a full ownership protocol. Merely queueing the buffer pointer and immediately returning it to the UART can corrupt what the worker reads. The buffer can remain driver-owned after an RX_RDY notification.

Reference: https://docs.zephyrproject.org/4.2.0/doxygen/html/group__uart__async.html

## 66. Two buffers allow continuous reception

**UART ASYNC**

| Current state | Next action |
| --- | --- |
| Driver receives into A | Provide free B when requested |
| Driver switches to B | A becomes reusable after release |
| Driver requests another buffer | Provide a released free buffer |
| No free buffer exists | Apply an explicit loss or stop policy |

**Teaching notes**

Do not blindly alternate buffers without tracking ownership. A buffer is reusable only after release and after any application users finish. If data is copied out at RX_RDY, application ownership can end quickly. A two-buffer pool can still fail if buffers are retained or the consumer cannot keep up.

Reference: https://docs.zephyrproject.org/4.2.0/doxygen/html/group__uart__async.html

## 67. DMA still needs CPU coordination

**UART ASYNC**

DMA moves a block between memory and hardware.  
The CPU handles setup, completion and errors.  
Buffer location and cache rules still matter.

**Teaching notes**

Some DMA engines require particular RAM regions and alignment. On cache-bearing processors, the driver and application contract determines cache cleaning or invalidation. Do not add cache operations blindly. Check DMA channel and request mapping, controller capabilities, memory accessibility, and the specific UART driver configuration.

## 68. Configuration selects an API

**UART**

| Purpose | prj.conf option |
| --- | --- |
| UART support | CONFIG_SERIAL=y |
| Interrupt-driven lab | CONFIG_UART_INTERRUPT_DRIVEN=y |
| Async extension | CONFIG_UART_ASYNC_API=y |
| DMA if required | Driver-specific DMA configuration |

**Teaching notes**

Global Kconfig availability does not prove a particular UART instance implements the feature. The API may return -ENOSYS or -ENOTSUP according to the function and driver. DMA configuration is SoC-specific. Build separate applications or separate UART instances for the interrupt and async exercises.

Reference: https://docs.zephyrproject.org/4.2.0/hardware/peripherals/uart.html

## 69. Wiring and terminal checks

**UART**

TX connects to the receiver RX.  
Both devices share ground and compatible logic levels.  
The terminal settings match the controller.

**Teaching notes**

Check the board schematic, jumper routes, debug-probe virtual COM connection, and USB serial identity. Do not connect raw MCU UART pins directly to RS-232 voltage levels. On a 3.3 V MCU use a compatible USB-UART adapter. Electrical guidance does not substitute for the board manual.

## 70. The same echo task in two modes

**LABS 4 AND 5**

| Lab | What to observe |
| --- | --- |
| 4: polling | Main repeatedly checks RX |
| 5: IRQ RX | Callback queues bytes |
| Both | Main sends the echo |
| Burst experiment | Count drops and find limits |

**Teaching notes**

These are hardware labs, requiring a real usable UART alias and controller capabilities. Observe CPU behavior and loss under traffic. No prefilled board-specific overlay is presented as universally correct. The overlay template requires actual node label and pinctrl selection from the board tree.

## 71. An interrupt storm

**DEBUGGING**

| Cause | Evidence to inspect |
| --- | --- |
| Source remains asserted | Peripheral status and acknowledgement |
| TX interrupt stays enabled | TX-ready with no queued data |
| Floating GPIO input | Unexpected repeated edges |
| Callback takes too long | Other work misses its timing |

**Teaching notes**

Break in the handler briefly, inspect peripheral status registers according to the reference manual, and use trace or a GPIO marker for timing. A breakpoint itself disturbs timing. Disabling all interrupts may hide the symptom while breaking the system clock and other drivers.

## 72. A UART with no visible output

**DEBUGGING**

| Layer | Question |
| --- | --- |
| Build | Right driver and API enabled? |
| Device | Node enabled and initialization successful? |
| Pins | Correct pinctrl, route and voltage? |
| Transport | Correct port, baud and ownership? |

**Teaching notes**

Separate missing output from missing execution. Put a breakpoint in main and in the API implementation. Check return values. Verify that the UART used by the lab is the port connected to the terminal. An async API error cannot be fixed by changing terminal baud alone.

## 73. The event path needs a loss policy

**DESIGN**

The producer can outrun the consumer.  
Every bounded queue can fill.  
Count losses and decide how to recover.

**Teaching notes**

For human buttons, accepting one settled state can be correct. For an encoder, losing edges can invalidate position. For UART bytes, dropping one byte can corrupt an entire protocol frame. Choose counting, queue depth, flow control, sampling rate, and framing recovery based on application requirements.

## 74. A combined event monitor

**PRACTICE**

Record timer events and button events.  
Send both to one processing thread.  
Report type, sequence and observed delay.

**Teaching notes**

Extension exercise: define an enum source and a compact record. Use a message queue copied from regular ISR callbacks. Have the consumer maintain independent per-source counters. Add serial output from the consumer. Count drops. Keep timestamp wrap and scheduler delay in the explanation. This is an exercise specification, not a claim that a combined hardware target has been tested.

## 75. Questions to check understanding

**REVIEW**

Can an ordinary ISR sleep?  
Does IRQ_CONNECT connect at runtime?  
Who executes a k_timer expiry handler?  
When may a UART RX buffer be reused?

**Teaching notes**

Answers: No. IRQ_CONNECT describes a static connection. The system clock interrupt handler invokes the timer expiry callback. An RX buffer can be reused after the driver releases it and any application users have finished. Ask learners to explain why each rule exists.

## 76. More questions for driver work

**REVIEW**

Does DEVICE_DT_GET initialize the device?  
Does a work item count every submission?  
Does async UART always remove interrupts?  
What does device_is_ready check?

**Teaching notes**

Answers: No, DEVICE_DT_GET obtains an instance pointer. Repeated work submissions can merge. Async UART still requires event handling and is not proof of DMA use by every driver. device_is_ready checks successful initialization of an available instance. A missing generated object is a build/link problem, not a readiness result.

## 77. What learners should now demonstrate

**DAY 5**

A short callback hands work to a thread.  
A timer sends observable event records.  
A device API uses per-instance state.  
GPIO and UART follow clear ownership rules.

**Teaching notes**

Assessment: ask learners to show a queue-overflow count, explain a chosen debounce policy, locate config/data/API in Lab 3, and describe TX/RX buffer ownership. The supplied package is source-reviewed teaching material. Actual Zephyr builds, flash operations, DMA behavior, and physical latency must be verified in the learner hardware environment.

## 78. Official reference material

**SOURCES**

Interrupts and timers: Zephyr kernel documentation  
Device model and UART: Zephyr 4.2 documentation  
GPIO and async events: Zephyr 4.2 API reference

**Teaching notes**

Source URLs:
irq: https://docs.zephyrproject.org/latest/kernel/services/interrupts.html
timer: https://docs.zephyrproject.org/latest/kernel/services/timing/timers.html
work: https://docs.zephyrproject.org/4.2.0/kernel/services/threads/workqueue.html
device: https://docs.zephyrproject.org/4.2.0/kernel/drivers/index.html
gpio: https://docs.zephyrproject.org/4.2.0/doxygen/html/group__gpio__interface.html
uart: https://docs.zephyrproject.org/4.2.0/hardware/peripherals/uart.html
async: https://docs.zephyrproject.org/4.2.0/doxygen/html/group__uart__async.html
uartirq: https://docs.zephyrproject.org/4.2.0/doxygen/html/group__uart__interrupt.html
init: https://docs.zephyrproject.org/4.2.0/doxygen/html/group__sys__init.html
The day assignment comes from the user-provided seven-day training TOC. Teaching explanations, synthetic examples, lab exercises, and proposed timing allocation were authored for this lesson.

# Appendix A: Complete lab source files

The following files also appear in the companion ZIP. They are authored teaching examples and were not built or tested against a physical target in this session.

## 01_timer_events/CMakeLists.txt

````text
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_day5)
target_sources(app PRIVATE src/main.c)

````

## 01_timer_events/README.md

````markdown
# Lab 1: Timer events

Objective: observe a timer callback handing copied records to a thread.

Build inside an initialized Zephyr 4.2 workspace:

```sh
west build -p always -b native_sim/native/64 01_timer_events -d build/day5-timer
west build -d build/day5-timer -t run
```

Use your supported hardware target instead of native_sim/native/64 if preferred.
The native simulator needs a compatible Linux host toolchain. macOS users can use
an appropriate Linux environment or build for a physical board.

Expected: 20 sequential records, about 250 ms apart, usually no drops. Worker
delay is an observed software interval, not a measurement of external IRQ latency.

Experiment: set TIMER_MS to 10 and WORKER_MS to 100. Expect queue overflow and
sequence gaps. Increasing queue depth only absorbs finite bursts.

````

## 01_timer_events/prj.conf

````ini
CONFIG_PRINTK=y
CONFIG_MAIN_STACK_SIZE=2048
CONFIG_ASSERT=y

````

## 01_timer_events/src/main.c

````c
/* SPDX-License-Identifier: Apache-2.0 */
/* Synthetic timer events. No external interrupt or GPIO is required. */
#include <zephyr/kernel.h>
#include <zephyr/sys/atomic.h>
#include <zephyr/sys/printk.h>

#define TIMER_MS 250
#define WORKER_MS 0

struct event {
    uint32_t sequence;
    uint32_t time_ms;
};
K_MSGQ_DEFINE(events, sizeof(struct event), 8, 4);
static atomic_t dropped;
static uint32_t next_sequence; /* Only the timer expiry handler writes this. */

static void expired(struct k_timer *timer)
{
    ARG_UNUSED(timer);
    struct event e = {
        .sequence = ++next_sequence,
        .time_ms = k_uptime_get_32(),
    };
    /* This callback runs in system clock interrupt context. Never wait here. */
    if (k_msgq_put(&events, &e, K_NO_WAIT) != 0) {
        atomic_inc(&dropped);
    }
}
K_TIMER_DEFINE(tick, expired, NULL);

int main(void)
{
    printk("Lab 1: timer events, period=%d ms\n", TIMER_MS);
    k_timer_start(&tick, K_MSEC(TIMER_MS), K_MSEC(TIMER_MS));
    for (int i = 0; i < 20; ++i) {
        struct event e;
        int ret = k_msgq_get(&events, &e, K_SECONDS(5));
        if (ret != 0) {
            printk("No event within timeout: %d\n", ret);
            break;
        }
        uint32_t delay = k_uptime_get_32() - e.time_ms;
        printk("seq=%u time_ms=%u worker_delay_ms=%u dropped=%ld\n",
               e.sequence, e.time_ms, delay, (long)atomic_get(&dropped));
        if (WORKER_MS > 0) {
            k_msleep(WORKER_MS);
        }
    }
    k_timer_stop(&tick);
    printk("Lab finished. dropped=%ld\n", (long)atomic_get(&dropped));
    return 0;
}

````

## 02_gpio_debounce/CMakeLists.txt

````text
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_day5)
target_sources(app PRIVATE src/main.c)

````

## 02_gpio_debounce/README.md

````markdown
# Lab 2: GPIO callbacks and teaching debounce

Requires a real GPIO controller with both-edge interrupts and an enabled `sw0`
alias. `led0` is optional. Check your board DTS and schematic. The GPIO driver
normally already owns its hardware IRQ, so do not reconnect that IRQ in app code.

```sh
west build -p always -b YOUR_BOARD 02_gpio_debounce -d build/day5-gpio
west flash -d build/day5-gpio
```

Replace YOUR_BOARD with your actual Zephyr board target. Watch the board console.
Expected: accepted logical state changes, press count, and raw edge count. With
an active-low button, logical 1 still means active/pressed. Both edges reset a
30 ms delayed work timeout. Workqueue load can add delay.

This is a teaching debounce policy. A new edge can race a running handler.
For strict quiet-interval guarantees, add a last-edge timestamp/generation check
or a sampled state machine. Measure the switch rather than treating 30 ms as a
universal specification. Disconnecting a floating input is not a valid test.

````

## 02_gpio_debounce/prj.conf

````ini
CONFIG_PRINTK=y
CONFIG_MAIN_STACK_SIZE=2048
CONFIG_ASSERT=y
CONFIG_GPIO=y
CONFIG_SYSTEM_WORKQUEUE_STACK_SIZE=2048

````

## 02_gpio_debounce/src/main.c

````c
/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/sys/atomic.h>
#include <zephyr/sys/printk.h>
#include <errno.h>

#define BUTTON_NODE DT_ALIAS(sw0)
#if !DT_NODE_HAS_STATUS_OKAY(BUTTON_NODE)
#error "This lab requires an enabled sw0 GPIO button alias"
#endif
static const struct gpio_dt_spec button = GPIO_DT_SPEC_GET(BUTTON_NODE, gpios);
#if DT_NODE_HAS_STATUS_OKAY(DT_ALIAS(led0))
#define HAVE_LED 1
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);
#endif
static struct gpio_callback button_cb; /* Must outlive callback registration. */
static atomic_t raw_edges;
static int stable_state;
static uint32_t presses; /* Written only by the workqueue handler. */

static void debounce_handler(struct k_work *work)
{
    ARG_UNUSED(work);
    int state = gpio_pin_get_dt(&button);
    if (state < 0) {
        printk("GPIO read failed: %d\n", state);
        return;
    }
    if (state == stable_state) {
        return;
    }
    stable_state = state;
    if (state) {
        ++presses;
    }
#ifdef HAVE_LED
    int ret = gpio_pin_set_dt(&led, state);
    if (ret < 0) {
        printk("LED update failed: %d\n", ret);
    }
#endif
    printk("state=%d presses=%u raw_edges=%ld\n", state, presses,
           (long)atomic_get(&raw_edges));
}
K_WORK_DELAYABLE_DEFINE(debounce_work, debounce_handler);

static void button_irq(const struct device *port, struct gpio_callback *cb,
                       gpio_port_pins_t pins)
{
    ARG_UNUSED(port); ARG_UNUSED(cb); ARG_UNUSED(pins);
    atomic_inc(&raw_edges);
    /* Both edges restart the teaching debounce delay. No sleep or print here. */
    (void)k_work_reschedule(&debounce_work, K_MSEC(30));
}

int main(void)
{
    int ret;
    if (!gpio_is_ready_dt(&button)) {
        printk("Button controller not ready\n");
        return -ENODEV;
    }
    ret = gpio_pin_configure_dt(&button, GPIO_INPUT);
    if (ret < 0) { return ret; }
    stable_state = gpio_pin_get_dt(&button);
    if (stable_state < 0) { return stable_state; }
#ifdef HAVE_LED
    if (!gpio_is_ready_dt(&led)) { return -ENODEV; }
    ret = gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
    if (ret < 0) { return ret; }
    ret = gpio_pin_set_dt(&led, stable_state);
    if (ret < 0) { return ret; }
#endif
    gpio_init_callback(&button_cb, button_irq, BIT(button.pin));
    ret = gpio_add_callback(button.port, &button_cb);
    if (ret < 0) { return ret; }
    ret = gpio_pin_interrupt_configure_dt(&button, GPIO_INT_EDGE_BOTH);
    if (ret < 0) {
        (void)gpio_remove_callback(button.port, &button_cb);
        return ret;
    }
    /* Recheck after enabling to reduce the setup-time transition gap. */
    (void)k_work_reschedule(&debounce_work, K_MSEC(30));
    printk("Lab 2 ready. Press and release sw0.\n");
    return 0; /* The system workqueue remains alive. */
}

````

## 03_device_model/CMakeLists.txt

````text
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_day5)
target_sources(app PRIVATE src/main.c)
target_sources(app PRIVATE src/demo_driver.c)
target_include_directories(app PRIVATE include)

````

## 03_device_model/README.md

````markdown
# Lab 3: A synthetic device driver

This device stores an integer in RAM. It teaches instance configuration, mutable
state, a private API table, devicetree binding, and automatic initialization.
It does not implement physical sensor registers, power management, or syscalls.

```sh
west build -p always -b native_sim/native/64 03_device_model -d build/day5-driver
west build -d build/day5-driver -t run
west build -d build/day5-driver -t initlevels
```

Expected: Initial value 10 and updated value 42. A hardware target can replace
native_sim. The app-local binding and app.overlay must remain within this app.

Exercises:

1. Change initial-value to 25 and rebuild.
2. Add a second enabled node with the same compatible and another initial value.
3. Obtain its device with DEVICE_DT_GET and verify the states stay independent.
4. Put a breakpoint in demo_init and explain why it runs before main.
5. Remove demo_driver.c from CMake and explain the resulting missing device.

The private API assumes the caller passes the correct demo device. For a public
Zephyr subsystem, use subsystem API metadata and syscall validation as required.

````

## 03_device_model/app.overlay

````dts
/ {
    demo0: demo {
        compatible = "techdhaba,day5-demo";
        initial-value = <10>;
        status = "okay";
    };
};

````

## 03_device_model/dts/bindings/misc/techdhaba,day5-demo.yaml

````yaml
description: Synthetic RAM-backed device for the TechDhaba Day 5 lab
compatible: "techdhaba,day5-demo"
include: base.yaml
properties:
  initial-value:
    type: int
    required: true
    description: Initial value of the synthetic device

````

## 03_device_model/include/demo.h

````c
/* SPDX-License-Identifier: Apache-2.0 */
#ifndef TECHDHABA_DEMO_H_
#define TECHDHABA_DEMO_H_
#include <zephyr/device.h>
#include <stdint.h>
/* Private supervisor-only API. This is not a generated userspace subsystem. */
struct demo_api {
    int (*read)(const struct device *dev, uint32_t *value);
    int (*write)(const struct device *dev, uint32_t value);
};
static inline int demo_read(const struct device *dev, uint32_t *value)
{
    const struct demo_api *api = (const struct demo_api *)dev->api;
    return api->read(dev, value);
}
static inline int demo_write(const struct device *dev, uint32_t value)
{
    const struct demo_api *api = (const struct demo_api *)dev->api;
    return api->write(dev, value);
}
#endif

````

## 03_device_model/prj.conf

````ini
CONFIG_PRINTK=y
CONFIG_MAIN_STACK_SIZE=2048
CONFIG_ASSERT=y

````

## 03_device_model/src/demo_driver.c

````c
/* SPDX-License-Identifier: Apache-2.0 */
#define DT_DRV_COMPAT techdhaba_day5_demo
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <errno.h>
#include "demo.h"

struct demo_config { uint32_t initial_value; };
struct demo_data {
    struct k_spinlock lock;
    uint32_t value;
};

static int demo_read_impl(const struct device *dev, uint32_t *value)
{
    if (value == NULL) { return -EINVAL; }
    struct demo_data *data = dev->data;
    k_spinlock_key_t key = k_spin_lock(&data->lock);
    *value = data->value;
    k_spin_unlock(&data->lock, key);
    return 0;
}
static int demo_write_impl(const struct device *dev, uint32_t value)
{
    struct demo_data *data = dev->data;
    k_spinlock_key_t key = k_spin_lock(&data->lock);
    data->value = value;
    k_spin_unlock(&data->lock, key);
    return 0;
}
static int demo_init(const struct device *dev)
{
    const struct demo_config *config = dev->config;
    struct demo_data *data = dev->data;
    data->value = config->initial_value;
    return 0;
}
static const struct demo_api demo_api = {
    .read = demo_read_impl,
    .write = demo_write_impl,
};
#define DEMO_DEFINE(inst)                                                   \
    static struct demo_data demo_data_##inst;                              \
    static const struct demo_config demo_config_##inst = {                 \
        .initial_value = DT_INST_PROP(inst, initial_value),                \
    };                                                                    \
    DEVICE_DT_INST_DEFINE(inst, demo_init, NULL, &demo_data_##inst,          \
                          &demo_config_##inst, POST_KERNEL, 80, &demo_api);
DT_INST_FOREACH_STATUS_OKAY(DEMO_DEFINE)

````

## 03_device_model/src/main.c

````c
/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/sys/printk.h>
#include <errno.h>
#include "demo.h"

int main(void)
{
    const struct device *dev = DEVICE_DT_GET(DT_NODELABEL(demo0));
    if (!device_is_ready(dev)) {
        printk("Demo device not ready\n");
        return -ENODEV;
    }
    uint32_t value;
    int ret = demo_read(dev, &value);
    if (ret != 0) { return ret; }
    printk("Initial value: %u\n", value);
    ret = demo_write(dev, 42);
    if (ret != 0) { return ret; }
    ret = demo_read(dev, &value);
    if (ret != 0) { return ret; }
    printk("Updated value: %u\n", value);
    return value == 42 ? 0 : -EIO;
}

````

## 04_uart_polling/CMakeLists.txt

````text
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_day5)
target_sources(app PRIVATE src/main.c)

````

## 04_uart_polling/README.md

````markdown
# Lab 4: UART polling echo

Copy uart.overlay.example to app.overlay and replace the placeholder controller
label. Add the exact board pinctrl settings. The .example file is intentionally
not auto-applied. Select a free UART and connect a compatible USB-UART adapter.

```sh
west build -p always -b YOUR_BOARD 04_uart_polling -d build/day5-uart-poll
west flash -d build/day5-uart-poll
```

Expected: bytes typed on the lab UART return as an echo. Console diagnostics can
appear on another port. Disable terminal local echo to avoid apparent duplicates.
Use 115200 8N1 only after verifying the actual UART configuration. Test slow input
first. This polling example does not promise lossless burst reception.

````

## 04_uart_polling/prj.conf

````ini
CONFIG_PRINTK=y
CONFIG_MAIN_STACK_SIZE=2048
CONFIG_ASSERT=y
CONFIG_SERIAL=y

````

## 04_uart_polling/src/main.c

````c
/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/sys/atomic.h>
#include <zephyr/sys/printk.h>
#include <errno.h>
#define UART_NODE DT_ALIAS(uartlab)
#if !DT_NODE_HAS_STATUS_OKAY(UART_NODE)
#error "Provide a real enabled uartlab alias in your board overlay"
#endif
static const struct device *const uart = DEVICE_DT_GET(UART_NODE);

int main(void)
{
    if (!device_is_ready(uart)) { return -ENODEV; }
    printk("Lab 4: polling echo uses the uartlab controller\n");
    while (1) {
        uint8_t byte;
        int ret = uart_poll_in(uart, &byte);
        if (ret == 0) {
            uart_poll_out(uart, byte); /* Blocking transmit of one byte. */
        } else if (ret == -1) {
            k_msleep(1); /* Avoid an empty busy polling loop. */
        } else {
            printk("uart_poll_in failed: %d\n", ret);
            return ret;
        }
    }
}

````

## 04_uart_polling/uart.overlay.example

````text
/* TEMPLATE ONLY: replace actual_uart_node with the real controller label.
 * Configure its pinctrl and DMA resources using the selected board/SoC DTS.
 * Prefer an available UART separate from the console, shell, and log backend.
 */
/ {
    aliases {
        uartlab = &actual_uart_node;
    };
};
&actual_uart_node {
    status = "okay";
    current-speed = <115200>;
};

````

## 05_uart_irq_rx/CMakeLists.txt

````text
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_day5)
target_sources(app PRIVATE src/main.c)

````

## 05_uart_irq_rx/README.md

````markdown
# Lab 5: Interrupt-driven receive with thread echo

Use a real uartlab overlay as in Lab 4. The driver must implement the UART
interrupt API. Use a dedicated UART. Do not enable the async callback API on the
same peripheral. The callback drains RX and copies bytes into a 128-byte queue.
The main thread transmits the echo with polling. Drops appear on idle timeouts.

```sh
west build -p always -b YOUR_BOARD 05_uart_irq_rx -d build/day5-uart-irq
west flash -d build/day5-uart-irq
```

Compare individual characters with pasted bursts. Explain why a bounded queue and
slow output can still lose bytes. Extension: add line framing, a drop recovery
policy, and UART error handling supported by the chosen controller. This small
lab does not claim complete protocol error recovery or interrupt-driven TX.

````

## 05_uart_irq_rx/prj.conf

````ini
CONFIG_PRINTK=y
CONFIG_MAIN_STACK_SIZE=2048
CONFIG_ASSERT=y
CONFIG_SERIAL=y
CONFIG_UART_INTERRUPT_DRIVEN=y

````

## 05_uart_irq_rx/src/main.c

````c
/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/uart.h>
#include <zephyr/sys/atomic.h>
#include <zephyr/sys/printk.h>
#include <errno.h>
#define UART_NODE DT_ALIAS(uartlab)
#if !DT_NODE_HAS_STATUS_OKAY(UART_NODE)
#error "Provide a real enabled uartlab alias in your board overlay"
#endif
static const struct device *const uart = DEVICE_DT_GET(UART_NODE);

K_MSGQ_DEFINE(rx_bytes, sizeof(uint8_t), 128, 1);
static atomic_t dropped;

static void uart_isr(const struct device *dev, void *user_data)
{
    ARG_UNUSED(user_data);
    if (!uart_irq_update(dev)) { return; }
    if (uart_irq_rx_ready(dev)) {
        uint8_t buffer[16];
        int n;
        do {
            n = uart_fifo_read(dev, buffer, sizeof(buffer));
            for (int i = 0; i < n; ++i) {
                if (k_msgq_put(&rx_bytes, &buffer[i], K_NO_WAIT) != 0) {
                    atomic_inc(&dropped);
                }
            }
        } while (n == sizeof(buffer)); /* Drain available RX data. */
    }
}

int main(void)
{
    if (!device_is_ready(uart)) { return -ENODEV; }
    int ret = uart_irq_callback_user_data_set(uart, uart_isr, NULL);
    if (ret != 0) {
        printk("IRQ callback setup failed: %d\n", ret);
        return ret;
    }
    uart_irq_rx_enable(uart);
    printk("Lab 5: IRQ RX, thread TX echo\n");
    while (1) {
        uint8_t byte;
        ret = k_msgq_get(&rx_bytes, &byte, K_SECONDS(1));
        if (ret == 0) {
            uart_poll_out(uart, byte);
        } else {
            printk("RX queue drops=%ld\n", (long)atomic_get(&dropped));
        }
    }
}

````

## 05_uart_irq_rx/uart.overlay.example

````text
/* TEMPLATE ONLY: replace actual_uart_node with the real controller label.
 * Configure its pinctrl and DMA resources using the selected board/SoC DTS.
 * Prefer an available UART separate from the console, shell, and log backend.
 */
/ {
    aliases {
        uartlab = &actual_uart_node;
    };
};
&actual_uart_node {
    status = "okay";
    current-speed = <115200>;
};

````

## README.md

````markdown
# TechDhaba Zephyr Day 5 labs

Trainer: Prashant Soni. API target: Zephyr 4.2. Source-reviewed teaching code.

| Lab | Prerequisites | Main outcome |
| --- | --- | --- |
| 01_timer_events | Working console | Timer callback, copied records, drop count |
| 02_gpio_debounce | sw0, GPIO interrupts, optional led0 | GPIO callback and delayed work |
| 03_device_model | App-local binding support | Config, data, API and device instance |
| 04_uart_polling | Dedicated UART and real overlay | Polled byte echo |
| 05_uart_irq_rx | Dedicated UART with interrupt API | RX callback and queue |

Start inside an initialized, activated Zephyr workspace. Replace YOUR_BOARD with
the exact supported target reported by your checkout. Commands assume this folder
is your current directory. Every lab has its own CMakeLists.txt and prj.conf.

Portable here means no physical peripheral is required for Labs 1 and 3. It does
not mean every host can run native_sim without its required host toolchain.

No Zephyr checkout/toolchain or physical board was available during authoring.
These projects have not been built, flashed, or measured on hardware here.
UART overlays need your controller, pinctrl and routing choices. Async UART and
direct/zero-latency IRQ code are taught in the lesson as architecture-dependent
fragments rather than falsely universal hardware projects.

Suggested experiments: overflow a queue, compare raw and debounced edges, add a
second synthetic device, compare polling with IRQ receive, and design an async
RX buffer ownership state machine. See each lab README for expected behavior.

````

# Appendix B: Assessment with model answers

| Question | Model answer |
| --- | --- |
| Why can an ISR interrupt a cooperative thread? | Cooperative scheduling constrains ordinary thread preemption, not hardware interrupts. |
| Why keep an ISR short? | It delays interrupted threads and potentially less urgent interrupts. |
| Can a binary semaphore count every press? | Its limit is one, so several pending gives can merge. |
| Is k_msgq_put with a local event safe? | Yes for copied payload bytes, provided the call succeeds. Pointers within the payload still need a lifetime rule. |
| Does zero latency mean no physical delay? | No. It describes a special kernel-masking arrangement on supported architectures. |
| Why does an enabled node still have no device symbol? | Its matching driver or instance may not have been compiled/created. |
| Why can DMA corrupt a worker's data? | The driver can overwrite or reuse a buffer before the worker has finished unless ownership is protected. |
| How do you know the selected UART supports async? | Check the driver/instance documentation and configuration, then check API setup return values and verify on the target. |
| Why not parse a long message in a UART ISR? | It increases interrupt residence time and latency for other work. Copy or queue bounded data and parse in a thread. |
| Why is a queue-depth increase sometimes insufficient? | Sustained producer throughput above consumer throughput eventually fills every bounded queue. |

# Appendix C: Validation status

Document layout, lab package structure, and C source syntax can be checked locally. A full Zephyr build requires a real checkout and toolchain. Runtime behavior, physical pin routing, IRQ latency, UART driver features and DMA/cache behavior require the actual target. Expected outputs in this lesson are teaching expectations, not captured hardware results.
