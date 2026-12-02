# Zephyr RTOS Day 8 — Advanced Drivers, Debugging and Production Readiness

Prashant Soni · TechDhaba · Zephyr v4.2.0

An advanced extension to the supplied seven-day course.

## Slide 1 — Advanced drivers, debugging and production readiness

### Speaker notes

- This is an advanced extension to the supplied seven-day course. Open with a driver that works once but fails under load, then ask what evidence would make the fix trustworthy.

- Retain Zephyr v4.2.0 as the API baseline. Native simulations exercise code paths and ownership. They do not establish board timing, electrical behavior, DMA coherence or power consumption.

### Sources

- Training scope: Zephyr Training TOC_17_11_26.docx ends at Day 7. User requested this Day 8 extension.

## Slide 2 — What you will be able to demonstrate

Use implementation evidence to explain driver behavior

- Build a device driver with two independent instances.

- Inject I2C errors through a real Zephyr emulator.

- Explain buffer ownership and bounded recovery.

- Debug a fatal path with the matching ELF.

- Package reproducible source and validation evidence.

### Speaker notes

- Ask participants to distinguish successful compilation from a tested driver transaction. Today the emulator sends traffic through the actual I2C API rather than bypassing the driver.

- The exercises include a controlled fatal experiment. The default application leaves that injection disabled.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/kernel.h

## Slide 3 — Build on the completed Day 7 capstone

Day 8 adds an engineering extension to the original course

Bring forward

- Device readiness and initialization order.

- Sensor workers and storage ownership.

- A source tree pinned to Zephyr 4.2.0.

Add today

- A custom driver and peripheral emulator.

- Tests for failure paths and useful diagnostics.

- A reviewable release evidence package.

### Speaker notes

- The original outline contains seven days. This deck deliberately extends the capstone themes rather than claiming a Day 8 was present in that source.

- The Day 7 BLE/OTA applications remain separate references. Day 8 focuses on the driver and engineering process.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/device.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/ztest.rst

## Slide 4 — Day 8 learning path

- 01: Driver contracts and Linux migration

- 02: Emulation and tests for error paths

- 03: Deferred work and buffer ownership

- 04: Debugging and timing measurements

- 05: Health supervision and integrated behavior

- 06: Labs, release evidence and review

### Speaker notes

- Use short build-and-run breaks after the driver, ownership and diagnostics sections. Keep hardware-specific questions visible as porting tasks rather than silently substituting a simulator result.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/kernel.h

## Slide 5 — Choose the execution target deliberately

The sample pack provides a native route before a board port

| Route | What it can establish | What needs another check |

| --- | --- | --- |

| native_sim/
native/64 | Driver/API behavior and deterministic tests. | Real interrupt timing and electrical transactions. |

| FRDM-RW612 port | Board driver, bus pinctrl and actual peripherals. | Adapt the synthetic register protocol to real hardware. |

| Cortex-M debug target | Fault registers, probe workflow and stack behavior. | Correct SDK, probe and architecture support. |

| Host GCC | Parser, retry policy and package integrity. | RTOS scheduling and peripheral behavior. |

### Speaker notes

- All measured values in a native run belong to that simulator run. A native cycle result is not an MCU performance claim.

- The two-register peripheral in this lesson is synthetic. Its compatible string intentionally identifies a training device.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/device.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/application/index.rst

## Slide 6 — Start debugging at the earliest failing layer

Follow evidence instead of changing unrelated options

- Build inputs and generated configuration

- Device registration and initialization

- Transaction result and data ownership

- Application recovery and reported state

### Speaker notes

- Keep a minimal reproducer. An undefined devicetree symbol suggests a different first check from a runtime NACK or a parser length error.

- Capture the command, board, configuration and exact failure before changing a setting.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/device.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/i2c.h

## Slide 7 — Map Linux responsibilities to Zephyr mechanisms

Preserve the hardware contract while changing the framework

| Linux concept | Zephyr counterpart | Migration decision |

| --- | --- | --- |

| probe + device data | Device init + config/data | Separate immutable wiring from mutable state. |

| file_operations / ioctl | Typed driver API | Expose operations the application actually needs. |

| device mutex | k_mutex | Protect state shared by callers. |

| work_struct | k_work | Move work into an allowed context. |

| runtime PM | pm_device_runtime_get / put | Balance ownership around each operation. |

### Speaker notes

- There is no universal one-to-one replacement for Linux character devices. A Zephyr kernel application can call a typed device API without a /dev node.

- A kernel-only custom API does not automatically create a userspace syscall, object validation or memory permissions.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/device.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/pm/device_runtime.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/workqueue.rst

## Slide 8 — Write the driver contract before its code

The synthetic peripheral exposes one byte of sample data

| Contract item | Training decision |

| --- | --- |

| Identity | I2C register 0x00 reads 0xA5. |

| Sample | Register 0x01 returns an unsigned byte. |

| Success | Return 0 and update the caller output. |

| Failure | Return a negative errno and preserve the output. |

| Concurrency | Serialize callers with one mutex per instance. |

### Speaker notes

- The emulator implements this deliberately small protocol. These register values do not describe the RW612 temperature sensor or any commercial device.

- Keeping the output unchanged on a failed read makes it harder to publish partially updated data as a valid sample.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/i2c.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/device.h

## Slide 9 — Keep the driver and emulator in separate files

The same driver source serves the app and the tests

| File | Responsibility |

| --- | --- |

| common/drivers/td_reg.c | Device instances and the production read operation. |

| common/emul/td_reg_emul.c | Synthetic register behavior and injected errors. |

| common/include/td_reg.h | Kernel-only typed API. |

| common/dts/bindings/misc/*.yaml | Compatible string and I2C properties. |

| tests/driver | Tests using the real driver and I2C emulator. |

### Speaker notes

- A test that replaces td_reg_read with a fake would skip the code under review. This design intercepts the peripheral side of the emulated bus instead.

- The native overlay supplies two addresses so tests can detect accidentally shared state.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/emul.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/device.h

## Slide 10 — Describe the peripheral with a binding

The binding selects the shape of a valid Devicetree node

```
description: Synthetic training register device
compatible: "techdhaba,training-register"
include: i2c-device.yaml
properties:
  sample-value:
    type: int
    default: 42
    description: Emulator initial sample byte
```

Full source: `examples/day-08/common/dts/bindings/misc/techdhaba,training-register.yaml`

### Speaker notes

- A binding describes data. It does not compile a driver by itself. Source inclusion and enabled device nodes still matter.

- The lesson uses a training-specific compatible string to avoid implying compatibility with an existing hardware sensor.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/device.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/emul.h

## Slide 11 — Create two device instances in Devicetree

Each enabled child has its own address and driver state

```
&i2c0 {
    td_reg0: reg@20 {
        compatible = "techdhaba,training-register";
        reg = <0x20>;
        sample-value = <42>;
    };
    td_reg1: reg@21 {
        compatible = "techdhaba,training-register";
        reg = <0x21>;
        sample-value = <17>;
    };
};
```

Full source: `examples/day-08/01_custom_i2c_driver/boards/native_sim_native_64.overlay`

### Speaker notes

- On physical hardware replace the bus, pinctrl and protocol with real board information. Copying these nodes onto a real bus does not create the synthetic peripheral.

- The native board filename includes its full qualifier: native_sim_native_64.overlay.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/i2c.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/device.h

## Slide 12 — Separate configuration from mutable data

The config contains wiring while data belongs to one instance

```
struct td_cfg {
    struct i2c_dt_spec bus;
};
struct td_data {
    struct k_mutex lock;
    uint32_t reads;
};

const struct td_cfg *cfg = dev->config;
struct td_data *data = dev->data;
```

Full source: `examples/day-08/common/drivers/td_reg.c`

### Speaker notes

- The sample stores an I2C specification in immutable configuration. The compiler can place this information in read-only memory.

- Avoid one global mutable data object for all instances. The instance test would expose that error.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/device.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/i2c.h

## Slide 13 — Register every enabled device instance

The instance macro creates config, data and the device object

```
#define TD_DEFINE(inst) \
 static const struct td_cfg cfg_##inst = { \
     .bus = I2C_DT_SPEC_INST_GET(inst)}; \
 static struct td_data data_##inst; \
 PM_DEVICE_DT_INST_DEFINE(inst, td_pm); \
 DEVICE_DT_INST_DEFINE(inst, td_init, \
     PM_DEVICE_DT_INST_GET(inst), \
     &data_##inst, &cfg_##inst, \
     POST_KERNEL, 90, &api);

DT_INST_FOREACH_STATUS_OKAY(TD_DEFINE)
```

Full source: `examples/day-08/common/drivers/td_reg.c`

### Speaker notes

- The sample chooses priority 90 after the default native I2C init priority. A board port must verify its actual dependency order.

- Registration produces objects at build time. The application does not discover and instantiate them dynamically.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/device.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/pm/device_runtime.h

## Slide 14 — Keep cleanup on every driver return path

The full source balances ownership around the transaction

- Validate output and lock instance state

- Acquire a runtime PM reference

- Read into a temporary byte

- Release PM and mutex, then return status

### Speaker notes

- The temporary byte prevents an I2C error from replacing a previously valid caller value.

- The full implementation preserves the transaction error when both the I/O operation and PM put fail. It returns the PM error when the I/O succeeded.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/pm/device_runtime.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/i2c.h

## Slide 15 — Commit output after the operation succeeds

Publish a new value after the read and PM cleanup succeed

```
uint8_t tmp;
rc = i2c_reg_read_byte_dt(&cfg->bus, 0x01, &tmp);
int put_rc = pm_device_runtime_put(dev);
if (!rc) {
    rc = put_rc;
}
if (!rc) {
    *value = tmp;
    data->reads++;
}
```

Full source: `examples/day-08/common/drivers/td_reg.c`

### Speaker notes

- The complete function checks a NULL output pointer and holds the instance mutex during this section. The excerpt omits those surrounding statements for readability.

- The function preserves the I2C error when PM cleanup also fails. If only cleanup fails, it reports that error and leaves the caller output unchanged.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/i2c.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/pm/device_runtime.h

## Slide 16 — Use the instance lock for the right state

A controller driver and a peripheral driver protect different resources

Peripheral state

- Cached values and operation counters.

- Multi-step register sequences.

- Shared configuration snapshots.

Controller state

- Bus arbitration and transfer serialization.

- Controller queues and hardware status.

- Driver-specific DMA completion state.

### Speaker notes

- Do not assume a bus lock makes two register operations atomic as one protocol sequence. The peripheral may need a higher-level transaction lock.

- Avoid holding an instance lock while waiting for an unrelated application event or invoking a callback that can re-enter the driver.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/i2c.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/kernel.h

## Slide 17 — Assign runtime PM ownership explicitly

The sample peripheral driver acquires its own reference

| Owner | What it holds | Release condition |

| --- | --- | --- |

| Application | The typed read call. | The call returns. |

| Peripheral driver | Its own runtime PM usage reference. | The transaction completes or fails. |

| Bus controller driver | Controller-specific PM and transfer state. | Its implementation finishes cleanup. |

| Board policy | System states and wake constraints. | The system policy permits sleep. |

### Speaker notes

- The sample does not manually suspend the parent I2C controller. Parent and dependency behavior depends on the controller driver and supported PM configuration.

- The synthetic PM callback has no physical rail to switch. A suspended PM state in native_sim is a software state result.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/pm/device_runtime.h

## Slide 18 — Enable PM after initialization succeeds

Only a ready bus allows the peripheral to become ready

```
if (!i2c_is_ready_dt(&cfg->bus)) {
    return -ENODEV;
}
k_mutex_init(&data->lock);

if (IS_ENABLED(CONFIG_PM_DEVICE_RUNTIME)) {
    return pm_device_runtime_enable(dev);
}
return 0;
```

Full source: `examples/day-08/common/drivers/td_reg.c`

### Speaker notes

- When runtime PM is disabled the read API remains usable through Zephyr inline PM stubs. The PM-enabled application exercises the actual usage-count path.

- The sample callback accepts suspend/resume for a synthetic peripheral. Hardware ports need actual safe-state actions.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/pm/device_runtime.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/device.h

## Slide 19 — Place the emulator below the actual driver

The application exercises the normal driver API

- Application calls td_reg_read

- Driver performs an I2C register read

- Native I2C controller routes the messages

- Peripheral emulator supplies data or an errno

### Speaker notes

- A backend API lets the test set a sample or inject the next bus failure. It does not replace the production read function.

- The emulator cannot establish pull-up sizing, clock stretching, pinmux correctness or actual controller timing.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/emul.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/i2c.h

## Slide 20 — Validate the emulated transaction shape

Reject a request that violates the synthetic register protocol

```
if (count != 2 || msgs[0].len != 1 ||
    (msgs[0].flags & I2C_MSG_READ) ||
    msgs[1].len != 1 ||
    !(msgs[1].flags & I2C_MSG_READ)) {
    return -EIO;
}
if (msgs[0].buf[0] == 0x01) {
    msgs[1].buf[0] = atomic_get(&data->sample);
    return 0;
}
```

Full source: `examples/day-08/common/emul/td_reg_emul.c`

### Speaker notes

- This is a short excerpt. The full function also consumes an injected failure and rejects unknown registers.

- An emulator should check the protocol that matters to the driver. Returning success for every request can hide malformed transactions.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/emul.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/i2c.h

## Slide 21 — Inject a failure for the next transaction

The backend consumes the injected errno once

```
int td_emul_fail_next(const struct emul *emul, int error)
{
    if (error >= 0) {
        return -EINVAL;
    }
    struct emul_data *data = emul->data;
    atomic_set(&data->fail_next, error);
    return 0;
}

int rc = atomic_set(&data->fail_next, 0);
```

Full source: `examples/day-08/common/emul/td_reg_emul.c`

### Speaker notes

- The final line runs in the transfer implementation, which returns the consumed error when nonzero.

- A one-shot failure allows the next operation to prove recovery without resetting the device object.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/emul.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/sys/atomic.h

## Slide 22 — Test the behavior that callers depend on

The driver suite runs the same implementation as the app

| Test | Expected result |

| --- | --- |

| Two ready devices | Both objects initialize on their shared parent. |

| Independent instances | Changing instance 0 leaves instance 1 unchanged. |

| NULL output | The driver returns -EINVAL. |

| Injected I2C error | The call fails and preserves the output byte. |

| PM after failure | The driver releases its runtime PM reference. |

### Speaker notes

- The test suite contains six cases because a direct sample-value read is separate from instance independence.

- Tests should verify visible contracts. Do not simply repeat the implementation as an assertion.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/ztest.rst

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/pm/device_runtime.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/emul.h

## Slide 23 — Check output preservation under a bus error

This test verifies the failed-read contract

```
ZTEST(driver, test_error_preserves_output)
{
    uint8_t value = 0xCC;
    td_emul_fail_next(emul, -EIO);
    zassert_equal(td_reg_read(dev, &value), -EIO);
    zassert_equal(value, 0xCC);
    zassert_ok(td_reg_read(dev, &value));
}
```

Full source: `examples/day-08/tests/driver/src/main.c`

### Speaker notes

- The suite creates the driver through Devicetree and uses EMUL_DT_GET to configure the corresponding peripheral emulator.

- Keeping the successful follow-up in this case catches a sticky injected-error bug.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/ztest.rst

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/emul.h

## Slide 24 — Lab checkpoint: run the driver tests

Explain the result before changing the emulator

- Build application 01 and observe both sample values.

- Build tests/driver and run its native executable.

- Change one initial sample in the overlay and rebuild.

- Inject -EIO and explain why output stays unchanged.

### Speaker notes

- Have participants locate the driver init function, the emulated controller and the peripheral emulator in the call path.

- The native build and run commands appear in the repository setup guide. Each test also has a Twister testcase definition.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/ztest.rst

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/emul.h

## Slide 25 — Check the context before choosing an API

A callback signature does not establish its execution context

When a real ISR runs

- Keep execution bounded.

- Use APIs documented as ISR-safe.

- Offload operations that may block.

When a thread runs

- A work handler may use thread APIs.

- A blocked system workqueue delays other work.

- Use a dedicated worker for long operations.

### Speaker notes

- The GPIO emulator calls the sample callback from its injection path. Its native callback observation is not proof of physical ISR execution.

- Use k_is_in_isr for diagnosis and inspect the actual driver contract. A real GPIO interrupt path normally invokes callbacks in interrupt context.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/gpio/gpio_emul.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/workqueue.rst

## Slide 26 — Preserve event count while deferring work

The work object carries readiness while the counter carries quantity

- GPIO callback increments an atomic counter

- The callback submits one work item

- The worker atomically drains the count

### Speaker notes

- Submitting the same work item repeatedly can coalesce submissions. That is suitable for "work is available" but cannot by itself count every event.

- The counter preserves the number of sampled callbacks, subject to its finite integer range. Real hardware can still lose edges before software sees them.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/sys/atomic.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/workqueue.rst

## Slide 27 — Keep the GPIO callback short

The sample records an event and schedules thread work

```
static void on_edge(const struct device *dev,
                    struct gpio_callback *cb,
                    gpio_port_pins_t pins)
{
    ARG_UNUSED(dev);
    ARG_UNUSED(cb);
    ARG_UNUSED(pins);
    atomic_inc(&pending);
    k_work_submit(&work);
}
```

Full source: `examples/day-08/02_gpio_deferred/src/main.c`

### Speaker notes

- The native demo injects ten rising edges using gpio_emul_input_set. Replace that injection with real wiring on hardware.

- The sample registers its callback and enables the interrupt before generating edges.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/gpio/gpio_emul.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/workqueue.rst

## Slide 28 — Drain the count with one atomic exchange

A new event can schedule another pass while work runs

```
static void process(struct k_work *item)
{
    ARG_UNUSED(item);
    atomic_val_t count = atomic_set(&pending, 0);
    atomic_add(&total, count);
    printk("drained=%ld total=%ld\n",
           (long)count, (long)atomic_get(&total));
}
```

Full source: `examples/day-08/02_gpio_deferred/src/main.c`

### Speaker notes

- Zephyr permits resubmission of a running work item. A new callback increments the counter and requests processing. An empty extra pass is harmless.

- A production handler should avoid expensive printk calls at high event rates. This output is for a small training demonstration.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/sys/atomic.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/workqueue.rst

## Slide 29 — Choose whether an event means state or quantity

The required semantics determine the data structure

State notification

- A device needs attention.

- Several notifications may coalesce.

- Read the current hardware state.

Counted event

- Every software-observed event matters.

- Use a counter, queue or ring buffer.

- Define overflow and loss reporting.

### Speaker notes

- An atomic counter can preserve quantity but carries no per-event payload or ordering metadata. Use a queue or ring when those matter.

- Do not equate software callback count with every physical pulse under all load conditions.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/threads/workqueue.rst

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/kernel.h

## Slide 30 — Transfer slab ownership exactly once

The producer stops touching a block after enqueue

- Free block belongs to the slab

- Producer allocates and fills the block

- FIFO transfers its pointer to the consumer

- Consumer finishes and returns it to the slab

### Speaker notes

- The FIFO copies a pointer, not the payload. A stack object or a block reused by the producer would violate the lifetime contract.

- Every failure before enqueue must free the block. After enqueue the consumer owns release.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/memory_management/slabs.rst

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/kernel.h

## Slide 31 — Reserve the FIFO link inside each slab block

The first word belongs to the FIFO while the item is queued

```
struct block {
    void *fifo_reserved;
    uint32_t seq;
    uint8_t payload[16];
};
K_MEM_SLAB_DEFINE(pool, sizeof(struct block), 4,
                  sizeof(void *));
K_FIFO_DEFINE(samples);
```

Full source: `examples/day-08/03_slab_fifo/src/main.c`

### Speaker notes

- The structure size and alignment satisfy this sample on the native target. Verify requirements when changing the payload, alignment or target ABI.

- A FIFO allows queued pointers. The slab sets the upper bound on this application’s outstanding data blocks.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/memory_management/slabs.rst

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/kernel.h

## Slide 32 — Return each consumed block to its pool

The consumer owns the item from dequeue until free

```
struct block *item = k_fifo_get(&samples, K_FOREVER);

printk("consume seq=%u\n", item->seq);

k_mem_slab_free(&pool, item);
/* Do not read item after this point. */
```

Full source: `examples/day-08/03_slab_fifo/src/main.c`

### Speaker notes

- The full application sends twelve blocks through a pool of four, joins the consumer and expects all four blocks back.

- If a consumer passes a pointer to another subsystem, release must move to that final owner or use an explicit reference protocol.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/memory_management/slabs.rst

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/kernel.h

## Slide 33 — Define what happens when capacity runs out

Buffer sizing and overload policy belong together

| Policy | Useful when | Tradeoff |

| --- | --- | --- |

| Wait with a bounded timeout | The producer can block. | Adds latency and can propagate backpressure. |

| Drop the newest item | Preserving queued history matters. | The newest observation is lost. |

| Replace old state | Only the latest value matters. | Intermediate events disappear. |

| Record a fault and recover | Loss violates the application contract. | Needs a bounded recovery policy. |

### Speaker notes

- The slab example waits up to 100 ms for a block. The integrated capstone uses a nonblocking message queue put and counts dropped readings.

- A larger queue does not fix a consumer whose average service rate is permanently too slow.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/memory_management/slabs.rst

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/kernel.h

## Slide 34 — Specify the frame format before parsing bytes

Application 04 uses a small synthetic streaming protocol

| Field | Size | Rule |

| --- | --- | --- |

| Sync | 1 byte | 0xA5 starts a new frame. |

| Length | 1 byte | Payload contains 1 to 8 bytes. |

| Payload | Length bytes | The parser retains bytes across fragments. |

| Check byte | 1 byte | XOR of length and all payload bytes. |

### Speaker notes

- This XOR field is an inexpensive teaching checksum. It does not provide cryptographic integrity or authenticate a sender.

- The byte stream can split one frame across several ring-buffer reads. Parser state therefore belongs to the consumer and outlives each chunk.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/data_structures/ring_buffers.rst

## Slide 35 — Publish bytes and then wake the consumer

A binary semaphore signals that data may be available

```
uint32_t written = ring_buf_put(&rx, data, length);
if (written != length) {
    /* Count overflow and apply the stream recovery policy. */
}
k_sem_give(&available);
```

Full source: `examples/day-08/04_ring_parser/src/main.c`

### Speaker notes

- In the actual sample the producer submits one byte at a time to demonstrate fragmentation. The example generalizes the same checked put to a chunk.

- For multiple producers add serialization appropriate to their contexts. DMA ownership and cache maintenance require separate analysis.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/data_structures/ring_buffers.rst

## Slide 36 — Drain the ring each time the consumer wakes

One notification can cover several pending byte chunks

```
k_sem_take(&available, K_FOREVER);
uint32_t count;
while ((count = ring_buf_get(&rx, bytes,
                            sizeof(bytes))) != 0) {
    for (uint32_t i = 0; i < count; i++) {
        int rc = td_parser_feed(&parser, bytes[i]);
        /* rc: 0 needs more, 1 frame, negative error. */
    }
}
```

Full source: `examples/day-08/04_ring_parser/src/main.c`

### Speaker notes

- The semaphore provides synchronization for the single producer and single consumer. The Zephyr ring-buffer documentation explains the corresponding memory-ordering requirements.

- Resetting a ring or parser while a different context uses it needs its own synchronization and a deliberate stream recovery policy.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/data_structures/ring_buffers.rst

## Slide 37 — Retain parser state across arbitrary fragments

Each byte advances a bounded state machine

- Wait for sync byte 0xA5

- Validate length from 1 through 8

- Accumulate exactly that many payload bytes

- Check the final byte and reset frame state

### Speaker notes

- A malformed length returns -EMSGSIZE before a payload write. A checksum mismatch returns -EBADMSG. The next complete frame can establish synchronization again.

- The parser output is available after a return value of 1. A caller should consume or copy that data before later frames overwrite it.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/data_structures/ring_buffers.rst

## Slide 38 — Reject an invalid length before writing payload

Bounds checking belongs before the state transition

```
case 1:
    if (byte == 0 || byte > TD_PAYLOAD_MAX) {
        parser->state = 0;
        return -EMSGSIZE;
    }
    parser->len = byte;
    parser->index = 0;
    parser->check = byte;
    parser->state = 2;
    return 0;
```

Full source: `examples/day-08/common/src/td_policy.c`

### Speaker notes

- The full function uses a pointer named p. This excerpt uses parser for readability but describes the same branch.

- The parser type is an internal state object. Callers initialize it to zero and pass only actual received bytes.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/data_structures/ring_buffers.rst

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/ztest.rst

## Slide 39 — Read related settings as one consistent snapshot

Independent reads can combine values from different updates

| Approach | Result for related fields |

| --- | --- |

| Two unsynchronized fields | A reader can observe a mixed configuration. |

| Separate atomic scalar updates | Each scalar is indivisible, but the pair can still mix. |

| Mutex around the whole structure | A reader obtains a consistent copy. |

| Immutable object with safe publication | Useful with a complete lifetime and memory-order plan. |

### Speaker notes

- The sample validates settings before replacing the structure, then copies a snapshot under the same mutex. It releases the mutex before using the copy.

- Atomic scalar access is useful when fields are truly independent. It does not create a multi-field transaction.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/sys/atomic.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/kernel.h

## Slide 40 — Copy the snapshot while holding the mutex

Use the local copy after releasing shared ownership

```
static struct td_settings snapshot(void)
{
    struct td_settings copy;
    k_mutex_lock(&settings_lock, K_FOREVER);
    copy = current;
    k_mutex_unlock(&settings_lock);
    return copy;
}
```

Full source: `examples/day-08/05_config_snapshot/src/main.c`

### Speaker notes

- The updater uses the same mutex to replace current. The sample rejects a period outside 10 to 60000 ms and a threshold outside the one-byte sample range.

- A consistent snapshot can become old, which is acceptable when the application defines a sampling or command boundary for updates.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/kernel.h

## Slide 41 — Retry only failures the operation can tolerate

The helper bounds total attempts and classifies status

| Return status | Training policy | Reason |

| --- | --- | --- |

| 0 | Stop successfully. | The operation completed. |

| -EIO / -EAGAIN | Retry within the limit. | A transient condition may recover. |

| -ETIMEDOUT | Retry only with safe operation semantics. | The prior operation may have side effects. |

| -EINVAL | Stop and report configuration or argument error. | Repeating the same invalid request adds no value. |

### Speaker notes

- The helper lists errors eligible for this read-only training transaction. It is not a universal bus or storage retry policy.

- A write, actuator command or partially completed DMA operation may be unsafe to repeat without identifying what actually completed.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/i2c.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/kernel.h

## Slide 42 — Bound total attempts and the backoff delay

This example makes at most three transaction calls

```
for (unsigned int attempt = 1; attempt <= 3; attempt++) {
    rc = transaction();
    if (!td_should_retry(rc, attempt, 3)) {
        break;
    }
    k_msleep(10 * attempt);
}
```

Full source: `examples/day-08/06_bounded_retry/src/main.c`

### Speaker notes

- The sample transaction fails twice with -EIO, then succeeds. Its backoff is intentionally simple and bounded.

- A bounded number of attempts does not bound total time when a driver call can wait forever. Check the lowest layer too.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/i2c.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/kernel.h

## Slide 43 — Distinguish a wait deadline from cancellation

An API timeout describes a specific layer of ownership

Application wait expires

- The caller stops waiting at its deadline.

- A submitted transfer may still be active.

- Buffers must retain their required lifetime.

Driver confirms cancellation

- The driver defines what has stopped.

- DMA and callbacks need a completion contract.

- Release memory only after ownership ends.

### Speaker notes

- Refer back to the Day 7 async I2C/SPI samples. A timed-out semaphore wait does not cancel their transfer.

- Use a driver-supported cancel/reset procedure if one exists, and verify its rules for callbacks, controller state and buffer reuse.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/i2c.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/kernel.h

## Slide 44 — Build with the debug options your release supports

These configuration symbols exist in Zephyr v4.2.0

```
# 09_fault_debug/prj.conf
CONFIG_DEBUG=y
CONFIG_DEBUG_OPTIMIZATIONS=y

# From the initialized west workspace:
west build -p always -b native_sim/native/64 \
  "$TD_DAY8/09_fault_debug" -d build/day8-debug
```

Full source: `examples/day-08/09_fault_debug/prj.conf`

### Speaker notes

- The v4.2.0 tree defines DEBUG and DEBUG_OPTIMIZATIONS. It does not define DEBUG_INFO. The code was corrected against the actual Kconfig rather than copying an unsupported setting.

- Debug optimization settings change stepping behavior and may change timing. Keep an optimized build when reproducing an optimization-sensitive issue.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/subsys/debug/Kconfig

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/application/index.rst

## Slide 45 — Preserve the artifacts that explain the failure

A binary alone loses much of the debugging context

| Artifact | What to inspect |

| --- | --- |

| zephyr.elf | Symbols, source lines and target instructions. |

| zephyr.map | Sections, addresses and size contributions. |

| zephyr/.config | The options the build actually selected. |

| zephyr.dts | Enabled devices, addresses and chosen nodes. |

| Command and revision | Board qualifier, overlays and source provenance. |

### Speaker notes

- An ELF from a different build can map a program counter to the wrong source line. Store the exact file associated with the image under investigation.

- Use the same optimization flags and build inputs when a failure depends on memory layout or timing.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/application/index.rst

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/subsys/debug/Kconfig

## Slide 46 — Break at the operation that owns the failure

Use the debugger corresponding to the target architecture

```
# In a debug session with the matching ELF:
break main
break read_sample
break fault_site
continue

backtrace
info threads
info registers
# Select the relevant frame before inspecting locals.
```

Full source: `examples/day-08/tools/day8-debug.gdb`

### Speaker notes

- Static function names appear when their debug symbols are present. The exact architecture register set differs between native x86-64 and Cortex-M.

- Native debugging uses host GDB. A Cortex-M board normally uses the matching cross GDB and its configured probe/debug server.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/subsys/debug/Kconfig

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/device.h

## Slide 47 — Classify the fatal event before interpreting registers

The reason and architecture determine the next evidence

| Class | First useful evidence |

| --- | --- |

| Kernel panic | Reason, current thread and call stack. |

| Assertion failure | Assertion text and the violated precondition. |

| CPU exception | Faulting PC and architecture status registers. |

| Stack protection event | Affected stack, bounds and protection mechanism. |

| Watchdog reset | Reset cause and the last recorded progress state. |

### Speaker notes

- A kernel panic is a deliberate fatal event, not a hardware memory fault. Application 09 uses k_panic to make the fatal path reproducible without undefined pointer dereferences.

- For Cortex-M CPU faults, interpret CFSR/HFSR and the stacked exception frame only when that information is valid for the actual core and exception.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/other/fatal.rst

## Slide 48 — Trigger a controlled fatal path for the lab

The default build leaves the injection disabled

```
__attribute__((noinline))
static void fault_site(void)
{
    k_panic();
}

if (IS_ENABLED(CONFIG_TD_INJECT_FATAL)) {
    k_msleep(100);
    fault_site();
}
```

Full source: `examples/day-08/09_fault_debug/src/main.c`

### Speaker notes

- The noinline attribute keeps a useful named call site for the debugger. It does not guarantee every debugger can reconstruct every optimized frame.

- Do not describe this experiment as an MPU fault. The Day 7 userspace example is the separate memory-protection exercise.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/other/fatal.rst

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/subsys/debug/Kconfig

## Slide 49 — Configure a supported coredump backend

Select a target with coredump architecture support

```
CONFIG_DEBUG_COREDUMP=y
CONFIG_DEBUG_COREDUMP_BACKEND_LOGGING=y
CONFIG_DEBUG_COREDUMP_MEMORY_DUMP_MIN=y
CONFIG_LOG=y
```

Full source: `examples/day-08/09_fault_debug/coredump.conf`

### Speaker notes

- The native simulator baseline does not claim support for this optional target experiment. Use a supported board or QEMU target and verify its Kconfig dependencies first.

- A minimum dump contains enough selected thread/stack state for a limited investigation. It does not include every memory region or let the device continue execution.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/debugging/coredump.rst

## Slide 50 — Decode coredump output with the matching ELF

The server consumes the ELF first and the dump second

```
python3 zephyr/scripts/coredump/\
  coredump_serial_log_parser.py capture.log dump.bin

python3 zephyr/scripts/coredump/\
  coredump_gdbserver.py build/zephyr/zephyr.elf dump.bin

# In the matching architecture GDB:
# target remote localhost:1234
# backtrace
```

Full source: `examples/day-08/tools/COREDUMP.md`

### Speaker notes

- These are command templates for the supported target experiment, not results from a captured board. Set the actual build path and debugger for that target.

- The v4.2 scripts define parser arguments as input log/output binary, and GDB server arguments as ELF/binary log.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/debugging/coredump.rst

## Slide 51 — Expose names and stack information in diagnostics

Application 08 keeps the logging configuration visible

```
CONFIG_LOG=y
CONFIG_THREAD_NAME=y
CONFIG_THREAD_STACK_INFO=y
CONFIG_INIT_STACKS=y

# Optional supported target fragment:
# CONFIG_THREAD_ANALYZER=y
```

Full source: `examples/day-08/08_diagnostics/prj.conf`

### Speaker notes

- The sample joins its short worker and queries k_thread_stack_space_get. A native stack observation is not a physical MCU stack margin measurement.

- THREAD_ANALYZER selects additional instrumentation. Its v4.2 Kconfig explicitly excludes ARCH_POSIX, which includes native_sim.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/subsys/debug/thread_analyzer/Kconfig

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/kernel.h

## Slide 52 — Interpret diagnostics within their configuration

Each tool observes a specific part of system behavior

| Observation | Useful for | Limitation |

| --- | --- | --- |

| Stack unused space | Investigating a configured thread stack. | A watermark is not a proof of worst-case safety. |

| Thread analyzer | Thread stack/runtime overview on supported targets. | v4.2 excludes ARCH_POSIX. |

| Deferred logs | Correlating events with low-rate evidence. | Buffers and output can drop or delay messages. |

| Trace or GPIO pulse | Measuring selected execution boundaries. | Instrumentation changes the measured path. |

### Speaker notes

- Native builds can validate the diagnostics API call and output format. Use the target execution path, representative workloads and interrupt nesting to choose a production stack budget.

- Tracing availability depends on hardware, backend and configuration. No tracing bandwidth or timing result is invented in this lesson.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/subsys/debug/thread_analyzer/Kconfig

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/subsys/debug/Kconfig

## Slide 53 — Define the measurement boundary before timing

A duration needs a start event, end event and clock

Application 07 measures

- Start just before the queue put.

- End when the receiver obtains the sample.

- Report minimum, maximum and mean cycles.

Interpret the result

- It includes scheduling and queue behavior.

- A blocking put can add producer wait time.

- It does not isolate ISR entry latency.

### Speaker notes

- The sample uses twenty observations and reports outside the loop. Treat this as a demonstrator, not a benchmark claim.

- A native cycle delta can be zero because simulated time does not advance for every instruction. Measure real MCU latency on the actual target.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/kernel.h

## Slide 54 — Subtract cycle counters within one wrap interval

Unsigned subtraction handles a single counter wrap

```
struct sample sent = { .start = k_cycle_get_32() };
k_msgq_put(&queue, &sent, K_FOREVER);

/* In the receiver: */
k_msgq_get(&queue, &received, K_FOREVER);
uint32_t delta = k_cycle_get_32() - received.start;

max_cycles = MAX(max_cycles, delta);
sum += delta;
```

Full source: `examples/day-08/07_queue_latency/src/main.c`

### Speaker notes

- The wrap period is 2^32 divided by counter frequency. Longer measurements need an appropriate wider counter or another timing strategy.

- The full source uses k_cyc_to_us_floor64 to convert its maximum observed cycle count. Dynamic clock behavior and counter definitions remain target concerns.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/kernel.h

## Slide 55 — Control the cost of observing the system

Keep measurement and reporting boundaries separate

Reduce disturbance

- Accumulate values in memory.

- Print after the measurement window.

- Use consistent optimization and workload.

Record the conditions

- Board and clock configuration.

- Interrupt and competing-thread load.

- Sample count and dropped observations.

### Speaker notes

- A maximum observed sample is not a mathematical worst-case bound. Include the workload and instrumentation when comparing runs.

- When a log line fixes a race, investigate the scheduling or memory-lifetime change caused by that line rather than treating the log as a solution.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/subsys/debug/Kconfig

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/kernel.h

## Slide 56 — Feed a watchdog only when progress is recent

Application 11 prints the feed decision without a real watchdog

```
uint32_t now = k_uptime_get_32();
bool healthy = atomic_get(&seen) &&
    td_heartbeat_fresh(now,
        (uint32_t)atomic_get(&last_progress), 250);

printk("supervisor %s\n", healthy ?
       "would feed watchdog" : "withholds feed");
```

Full source: `examples/day-08/11_health_supervisor/src/main.c`

### Speaker notes

- The demonstration records a heartbeat after each completed work iteration and eventually withholds feeding when progress becomes stale.

- A physical watchdog adapter needs a configured device, a legal timeout/window and reset-cause evidence. The demo does not reset a real board.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/kernel.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/sys/atomic.h

## Slide 57 — Choose recovery according to the failed contract

Keep the failure visible while applying bounded actions

| Failure | First response | Escalation condition |

| --- | --- | --- |

| Transient read error | Retry a safe operation within its limit. | The limit expires. |

| Invalid frame | Reject it and restore parser synchronization. | Repeated corruption exceeds policy. |

| Queue overflow | Count loss and apply the chosen drop policy. | Loss violates the required data contract. |

| Stale required worker | Withhold watchdog feeding. | A configured physical watchdog resets. |

### Speaker notes

- A production supervisor should record enough state to distinguish repeated boot failure from a transient event. Recovery must not erase the evidence that explains it.

- The exact escalation policy belongs to the product. These are training examples with explicit limits.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/kernel.h

## Slide 58 — Combine the tested pieces in a bounded pipeline

Application 12 uses the same driver and retry helper

- Custom I2C driver reads the sample

- Producer retries safe reads within a limit

- A bounded queue transfers successful readings

- Consumer reports values and error/loss counters

### Speaker notes

- The integrated application keeps hardware transactions in the producer and handles each negative return before publishing.

- The queue stores values, so the producer does not transfer a stack pointer. Wireless transport and NVS stay in the Day 7 pack.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/device.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/i2c.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/kernel.h

## Slide 59 — Publish only a successful bounded read

Every failed operation and full queue has a visible result

```
for (unsigned int attempt = 1; attempt <= 3; attempt++) {
    rc = td_reg_read(source, &reading.value);
    if (!td_should_retry(rc, attempt, 3)) {
        break;
    }
    k_msleep(5 * attempt);
}
if (rc) {
    atomic_inc(&errors);
} else if (k_msgq_put(&readings, &reading, K_NO_WAIT)) {
    atomic_inc(&dropped);
}
```

Full source: `examples/day-08/12_driver_capstone/src/main.c`

### Speaker notes

- The full sample sends ten numbered observations, stops the producer and reports counts. Its consumer uses an explicit receive timeout suitable for this finite training run.

- For a continuously running product, define shutdown or end-of-stream separately instead of relying on a quiet queue to mean completion.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/i2c.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/kernel.h

## Slide 60 — Build a test plan with distinct evidence levels

Use each test where its observation is meaningful

| Level | Evidence to collect | Next validation step |

| --- | --- | --- |

| Portable helper tests | Parser bounds, retry rules and wrap arithmetic. | Use adversarial input and wider integration cases. |

| Emulated driver tests | I2C message path, error handling and instance state. | Test real controller/peripheral behavior. |

| Native integration run | Ownership, queue flow and visible recovery. | Apply representative target load. |

| Board test | Real IRQ, bus, timing and PM behavior. | Preserve captures and repeatability. |

### Speaker notes

- The Day 8 tests exercise production helper code rather than copied test-only logic. A native emulator does not prove electrical behavior.

- The validation record will distinguish builds, executed tests and optional target exercises.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/ztest.rst

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/emul.h

## Slide 61 — Run the same suite through Twister on a normal host

Each suite has a testcase definition and a native target

```
# tests/driver/testcase.yaml
tests:
  techdhaba.day8.driver:
    platform_allow: [native_sim/native/64]
    tags: [day8, unit]

python3 zephyr/scripts/twister \
  -T "$TD_DAY8/tests" -p native_sim/native/64 \
  --inline-logs
```

Full source: `examples/day-08/tests/driver/testcase.yaml`

### Speaker notes

- The current execution environment previously restricted the local socket used by Twister multiprocessing. Direct native Ztest binaries provide explicit execution results without claiming a Twister pass.

- A CI runner should execute the command in a suitable environment and retain the resulting reports.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/twister.rst

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/ztest.rst

## Slide 62 — Hash release files with an explicit manifest

The host tool records paths, lengths and SHA-256 digests

```
entry = {
    "path": relative_path,
    "bytes": file.stat().st_size,
    "sha256": hashlib.sha256(file.read_bytes()).hexdigest(),
}

manifest = {"schema": 1, "files": entries}
```

Full source: `examples/day-08/tools/package_manifest.py`

### Speaker notes

- The supplied utility rejects files outside the selected root and checks the recorded size and digest. The host tests modify a file and verify that checking fails.

- Image signing and a protected trust chain remain the Day 7 topic. This manifest is an integrity and reproducibility aid, not a replacement for a signature.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/application/index.rst

## Slide 63 — Create and verify a small evidence package

Choose the files for the particular release investigation

```
python3 "$TD_DAY8/tools/package_manifest.py" create \
  --root "$PWD" --out build/day8-manifest.json \
  build/day8-debug/zephyr/zephyr.elf \
  build/day8-debug/zephyr/.config

python3 "$TD_DAY8/tools/package_manifest.py" verify \
  --root "$PWD" --manifest build/day8-manifest.json
```

Full source: `examples/day-08/tools/package_manifest.py`

### Speaker notes

- These commands show a two-file example; add the actual map, DTS, logs, firmware artifact and frozen manifest needed for your investigation.

- The file list is explicit so a packaging step does not silently scoop up unrelated credentials or large build caches.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/application/index.rst

## Slide 64 — Lab 1: migrate a driver responsibility

Port the contract before adapting real hardware

- Explain the legacy read path and its locking responsibility.

- Locate the equivalent typed API and per-instance data.

- Run both device instances through the I2C emulator.

- Add a register or validation rule and a corresponding test.

### Speaker notes

- Keep the synthetic driver as the first exercise. Only after its behavior is clear should learners substitute a real peripheral datasheet and board wiring.

- Ask which Linux responsibilities disappear because the app no longer uses a character-device interface, and which responsibilities remain because the hardware contract still exists.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/device.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/i2c.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/emul.h

## Slide 65 — Lab 2: prove memory ownership remains bounded

Use the slab and ring examples to make lifetime visible

- Run application 03 and account for all four pool blocks.

- Trace which context owns each block before and after FIFO put.

- Feed fragmented and corrupted frames to the parser tests.

- Define an overflow policy before increasing a buffer size.

### Speaker notes

- A pool returning to four free blocks proves the tested run returned its blocks. It does not prove every untested failure path is leak-free.

- Use a code review table with allocate, enqueue, dequeue and free sites. For ring data, separate byte storage from complete-frame validity.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/memory_management/slabs.rst

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/data_structures/ring_buffers.rst

## Slide 66 — Lab 3: investigate a controlled fatal event

Use the same symbols and configuration as the failing image

- Build application 09 with the default safe configuration.

- Rebuild with fatal.conf, then break at fault_site.

- Capture the reason, current thread and call stack.

- On a supported target, capture and decode a coredump.

### Speaker notes

- The intentional event is k_panic. Learners should not call its output a memory-protection fault.

- The optional coredump experiment requires supported architecture/backend configuration and the exact ELF. No captured hardware dump is included as a fabricated result.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/other/fatal.rst

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/debugging/coredump.rst

## Slide 67 — Lab 4: explain a timing result honestly

Measure a defined interval and retain the conditions

- Run the queue timing example and identify both boundaries.

- Record target, clock, workload and sample count.

- Move logging into the hot path and compare a target run.

- Explain why native simulator cycles cannot certify MCU latency.

### Speaker notes

- Do not require a nonzero simulator number. A zero delta can be a consequence of the simulation model.

- For a real comparison retain both binaries, their optimization settings and the measurement mechanism. A single observed maximum is not a proven worst-case bound.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/kernel.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/subsys/debug/Kconfig

## Slide 68 — Demonstrate the integrated application in order

- 1: Show the revision, target and selected configuration

- 2: Read both independent driver instances

- 3: Inject a bus failure and observe the preserved output

- 4: Run the integrated producer and bounded queue

- 5: Show test results and visible error/loss counts

- 6: Verify the evidence manifest after packaging

### Speaker notes

- A repeatable order makes a broken dependency easier to locate. The demonstration should stop and explain a failed readiness or test result rather than masking it.

- Participants can use the validation template in the sample pack to record actual observations.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/kernel.h

## Slide 69 — Discuss five engineering scenarios

Explain the contract and the evidence in every answer

- Ten callbacks arrive but one work handler runs. Is that loss?

- A read fails after the caller already had a valid sample.

- Only the second driver instance returns the wrong data.

- The cycle measurement reports zero in native_sim.

- The supervisor runs while the acquisition worker stops.

### Speaker notes

- Let participants reason before displaying the next slide. Ask which state belongs to a specific device instance and which evidence distinguishes software behavior from a hardware event.

- These questions reinforce the sample contracts rather than introducing new APIs.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/kernel.h

## Slide 70 — Connect each scenario to its engineering mechanism

A useful answer names both behavior and verification

| Scenario | Expected explanation |

| --- | --- |

| One work run for ten callbacks | Submissions may coalesce. A separate counter preserves software-observed quantity. |

| Failed read with a prior sample | Keep caller output unchanged and report the negative errno. |

| Second instance is wrong | Check separate data/config objects and its Devicetree address. |

| Zero native cycle delta | The simulation clock may not advance for each instruction. Use target measurements. |

| Supervisor alive, worker stale | Feed only when required work made recent progress. |

### Speaker notes

- Do not accept "increase priority" as an explanation without identifying the actual failed contract.

- Ask participants to point to the corresponding code or test in the pack.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/kernel.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/sys/atomic.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/device.h

## Slide 71 — Define acceptance before calling the port ready

Require evidence for the claims that matter to the board

| Area | Review evidence |

| --- | --- |

| Driver correctness | Protocol captures, errno behavior and instance tests. |

| Concurrency | Ownership rules, critical sections and bounded capacity. |

| Recovery | Fault trigger, observed result and escalation policy. |

| Timing and memory | Representative target measurements and stack budget. |

| Reproducibility | Pinned inputs, matching artifacts and retained test results. |

### Speaker notes

- Native tests cover useful software contracts. They leave bus electrical behavior, DMA/cache coherence, interrupt timing and physical PM to the real target.

- Acceptance criteria belong to the actual product requirements. The training rubric helps organize evidence without claiming certification.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/device.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/ztest.rst

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/application/index.rst

## Slide 72 — Prepare a focused patch for review

Keep the fix and its evidence small enough to assess

```
git status --short
git diff --check
git diff --stat

# Review and stage only the intended files.
# Commit after the relevant tests pass.
# For an upstream patch, follow that project's policy.
```

Full source: `examples/day-08/tools/REVIEW_CHECKLIST.md`

### Speaker notes

- This lesson does not submit an upstream Zephyr patch or contact maintainers. The requested Git push is only to the existing user training repository.

- A review description should state the concrete bug and the practical limit of the validation performed.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/application/index.rst

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/ztest.rst

## Slide 73 — Driver and concurrency references

Official Zephyr source links use the v4.2.0 baseline

- [Device model and instance macros](https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/device.h): Registration, immutable config and mutable data.

- [I2C transfer API](https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/i2c.h): Specifications, return codes and transaction interfaces.

- [Emulation framework](https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/emul.h): Peripheral emulators below real driver code.

- [Ring buffer documentation](https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/data_structures/ring_buffers.rst): Byte operations, partial transfers and concurrency.

- [Runtime device PM](https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/pm/device_runtime.h): Usage references, suspend/resume and errors.

### Speaker notes

- Use the header declarations and source implementation when a release-specific detail matters. The training register protocol remains synthetic.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/device.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/i2c.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/emul.h

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/data_structures/ring_buffers.rst

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/pm/device_runtime.h

## Slide 74 — Debugging and test references

Use the same version for configuration and tooling

- [Fatal-error handling](https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/other/fatal.rst): Reason codes and the fatal path.

- [Coredump workflow](https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/debugging/coredump.rst): Backends, capture conversion and offline GDB.

- [Thread analyzer configuration](https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/subsys/debug/thread_analyzer/Kconfig): Supported architectures and selected instrumentation.

- [Ztest](https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/ztest.rst): Unit test definitions and assertions.

- [Twister](https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/twister.rst): Discovery, execution and reports.

### Speaker notes

- The native thread-analyzer restriction is explicit in the referenced Kconfig. The optional target experiments should be validated on supported hardware or QEMU.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/kernel/services/other/fatal.rst

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/services/debugging/coredump.rst

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/subsys/debug/thread_analyzer/Kconfig

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/ztest.rst

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/twister.rst

## Slide 75 — Find the sample that matches the mechanism

Every application has its own build inputs and README

| Application | Application |

| --- | --- |

| 01 custom I2C driver | 07 queue timing |

| 02 deferred GPIO work | 08 diagnostics |

| 03 slab and FIFO ownership | 09 controlled fatal path |

| 04 ring and frame parser | 10 driver runtime PM |

| 05 configuration snapshot | 11 health supervisor |

| 06 bounded retry | 12 integrated driver capstone |

### Speaker notes

- The source map links every code/command slide to its corresponding file. The full implementations include declarations, includes and cleanup omitted from short slide excerpts.

- Use native_sim/native/64 for the baseline. Read hardware adaptation notes before substituting a board target.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/application/index.rst

## Slide 76 — Submit a reproducible Day 8 package

Make it possible for another engineer to verify the result

| Deliverable | Required contents |

| --- | --- |

| Source and configuration | Application, driver, binding, overlay and exact command. |

| Test evidence | Test cases, target, actual results and known gaps. |

| Debug artifacts | Matching ELF, map, generated config/DTS and logs. |

| Ownership and recovery note | Buffer lifetime, bounds, retry and escalation decisions. |

| Integrity manifest | Explicit files, lengths and SHA-256 digests. |

### Speaker notes

- Close by asking which observation would still be needed before this driver could ship on the real board.

- The complete pack and presentation are intended for the same main branch as the earlier training days.

### Sources

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/application/index.rst

- https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/ztest.rst
