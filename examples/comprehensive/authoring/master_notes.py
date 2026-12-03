# Each row: concept explanation | minimal illustrative code/config/command.
# Snippets are extensions (B) or conceptual fragments (D), never claimed standalone.
NOTES={
1:r'''
Zephyr combines a small RTOS kernel with device drivers and optional services for resource-constrained products.|#include <zephyr/kernel.h>\nint main(void) { k_sleep(K_MSEC(10)); return 0; }
Bare metal provides direct control; an RTOS adds scheduling; Linux adds a different process and virtual-memory environment.|/* RTOS waits without burning the CPU. */\nk_sleep(K_MSEC(20));
Applications call services and drivers; the scheduler chooses ready threads underneath those calls.|const struct device *dev = DEVICE_DT_GET(DT_ALIAS(led0));
Keep policy in application modules and electrical behavior behind drivers; middleware is optional build content.|target_sources(app PRIVATE src/main.c src/policy.c)
A vendor SDK can pin downstream patches and modules; its version is not interchangeable with upstream Zephyr.|west list -f '{name}: {revision}'
Pin the release and module revisions; check maintenance policy and security fixes rather than assuming v4.2.0 is an LTS.|west manifest --freeze > manifest-lock.yml
''',
2:r'''
A virtual environment isolates Python tools; the SDK provides target toolchains and host utilities.|python3 -m venv .venv\n. .venv/bin/activate\npython -m pip install west
The west manifest pins repositories; modules contribute drivers, libraries and build integration.|west topdir\nwest list\nwest manifest --freeze
Initialize once, update declared repositories, then build and use the board-specific flash/debug runner.|west init -m https://github.com/zephyrproject-rtos/zephyr --mr v4.2.0 zephyr-workspace
An out-of-tree application can live beside zephyr without modifying the upstream source tree.|find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})\nproject(td_app)\ntarget_sources(app PRIVATE src/main.c)
CMake selects sources, prj.conf selects software, and overlays describe application hardware changes.|# prj.conf\nCONFIG_GPIO=y
A pristine build discards cached board/configuration choices; use separate directories for different targets.|west build -p always -b qemu_cortex_m3 projects/01_boot -d build/boot
ELF retains symbols; the map explains placement; zephyr.dts and .config show resolved hardware and software.|ls build/boot/zephyr/zephyr.elf build/boot/zephyr/zephyr.dts\ncat build/boot/zephyr/.config
''',
3:r'''
CMake generates a build graph; Ninja executes it; Kconfig and devicetree generate different configuration artifacts.|west build -d build/boot -t menuconfig
Dependencies restrict visibility and valid values; select forces a symbol and can bypass its dependencies, whereas imply is weaker.|config TD_FEATURE\n    bool "Teaching feature"\n    depends on GPIO\n    default n
menuconfig explores the resolved configuration; persist intended changes in source configuration, not only generated .config.|west build -d build/boot -t menuconfig
Application Kconfig must source the Zephyr tree and declare application options before they are used.|mainmenu "TechDhaba"\nsource "Kconfig.zephyr"\nconfig TD_PERIOD_MS\n    int "Period"\n    default 250
Extra configuration fragments add software choices; devicetree overlays are a separate input.|west build -b qemu_cortex_m3 projects/01_boot -d build/extra -- -DEXTRA_CONF_FILE=debug.conf
Preprocessing expands macros, compilation emits objects and linking resolves symbols and places sections.|west build -b qemu_cortex_m3 projects/01_boot -d build/boot -- -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
Inspect generated symbols and sections using the actual cross-toolchain selected for this build.|west build -d build/boot -t rom_report\nwest build -d build/boot -t ram_report
Use the exact compiler command from compile_commands.json, replace -c with -E, and remove its object-output/dependency flags.|python tools/preprocess.py build/boot src/main.c > main.i
Conditional code follows the resolved configuration; keep configuration and the frozen manifest with test evidence.|if (IS_ENABLED(CONFIG_GPIO)) { /* GPIO-enabled build */ }
''',
4:r'''
Node labels identify source nodes, aliases expose board-independent application names, and phandles reference other nodes.|#define LED_NODE DT_ALIAS(led0)\n#define CONSOLE_NODE DT_CHOSEN(zephyr_console)
compatible matches a binding; status enables a node; reg and interrupts are interpreted by its bus and interrupt parent.|/ { td0: td-counter { compatible = "techdhaba,counter"; status = "okay"; }; };
Bindings validate property names and types; a node alone does not create its software driver.|description: Teaching counter\ncompatible: "techdhaba,counter"\ninclude: base.yaml
Pinctrl selects the SoC pin functions; copying another board's pinctrl can disconnect or electrically conflict with hardware.|/* Overlay fragment; labels must exist on this board. */\n&uart0 { status = "okay"; };
Overlays modify the selected hardware tree; zephyr.dts is the final resolved view used for generated headers.|cat build/gpio/zephyr/zephyr.dts
Choose node selection macros by the intended contract: label, alias, path or chosen role.|#define N DT_NODELABEL(gpio0)\n#define C DT_CHOSEN(zephyr_console)
Property macros expand at compile time; reg addresses and foreach usage require properties supplied by the actual binding.|#define PIN_COUNT DT_PROP(DT_NODELABEL(gpio0), ngpios)
Typed GPIO/I2C/SPI spec helpers bundle the controller and per-device parameters from devicetree.|static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);
A disabled node or missing linked driver can cause device symbol errors; ready=false can mean initialization failed.|if (!device_is_ready(dev)) { return -ENODEV; }
Hardware identity belongs in devicetree; software policies and enabled implementations belong in Kconfig.|/* DTS selects the device; Kconfig enables GPIO support. */\nCONFIG_GPIO=y
''',
5:r'''
Reset startup is architecture-specific; inspect the ELF before choosing a reset breakpoint symbol.|# GDB, after loading the exact ELF\ninfo functions reset
Startup initializes writable data, zero-initialized storage and stack state before normal application code.|static int initialized = 3;\nstatic int zeroed; /* BSS: begins as zero. */
The main function runs in a kernel thread after initialization, and its return does not terminate other threads.|int main(void) { printk("main thread\n"); return 0; }
Initialization levels define what kernel services are available; a smaller priority runs earlier within a level.|SYS_INIT(td_init, APPLICATION, 90);
SYS_INIT registers a function; device macros register device instances with their own initialization metadata.|static int td_init(void) { return 0; }\nSYS_INIT(td_init, APPLICATION, 90);
Static thread and initialization declarations execute through generated kernel tables rather than calls written in main.|K_THREAD_DEFINE(tid, 1024, worker, NULL, NULL, NULL, 5, 0, 0);
Boot ROM is vendor hardware/platform behavior; MCUboot is optional firmware that verifies and chooses application images.|SB_CONFIG_BOOTLOADER_MCUBOOT=y
Halt-on-reset requires probe/runner support; break main first, then move backward using mapped startup symbols.|west debug -d build/boot\n# In GDB: break main
''',
6:r'''
Ready means eligible to execute; blocked means waiting on a timeout or object; running means selected on a CPU.|k_sleep(K_MSEC(10)); /* Running -> sleeping -> ready. */
Static and dynamic thread creation both require an entry, stack and scheduling policy.|k_thread_create(&thread, stack, K_THREAD_STACK_SIZEOF(stack), worker, NULL, NULL, NULL, 5, 0, K_NO_WAIT);
Use the kernel stack macros so architecture-specific alignment and guard requirements are honored.|K_THREAD_STACK_DEFINE(stack, 1536);\nstatic struct k_thread thread;
Cooperative threads run until they block/yield or an applicable higher execution context takes over; preemptive threads can be preempted.|/* Typical preemptive priority, subject to configured ranges. */\nk_thread_priority_set(k_current_get(), 5);
In Zephyr a numerically smaller scheduling priority is higher; valid cooperative and preemptive ranges are configured.|/* Priority 3 is higher than priority 5. */\nk_thread_priority_set(tid, 3);
Yield offers execution to eligible peers; sleep blocks for time; abort terminates a thread and requires resource cleanup planning.|k_yield();\nk_sleep(K_MSEC(20));
A delayed start can be cancelled or explicitly started; thread parameters are three pointer-sized arguments.|k_thread_create(&thread, stack, sizeof(stack), worker, ctx, NULL, NULL, 5, 0, K_MSEC(100));
High-priority CPU-bound code can starve lower priorities; bound work and block on events instead of spinning.|if (k_sem_take(&ready, K_MSEC(100)) == 0) { process(); }
Name threads for diagnostics; thread-local storage support and cost depend on configuration/toolchain.|k_thread_name_set(tid, "sensor");
Affinity matters only on an SMP-capable configuration and requires the relevant scheduler support.|/* Configuration-dependent extension; check return code. */\nint rc = k_thread_cpu_pin(tid, 0);
''',
7:r'''
A mutex has an owner and is intended for thread context; unlock from the owning thread.|k_mutex_lock(&lock, K_FOREVER);\nshared_count++;\nk_mutex_unlock(&lock);
Priority inheritance can boost a mutex owner blocked by a higher-priority waiter; it does not remove all blocking hazards.|/* Low owns lock; High's lock request triggers inheritance. */\nk_mutex_lock(&lock, K_FOREVER);
A semaphore carries a bounded count and has no mutex-style owner; it can signal an event from an ISR.|K_SEM_DEFINE(ready, 0, 1);\nk_sem_give(&ready);
Events represent flags; polling waits for supported object readiness without consuming the underlying data.|K_EVENT_DEFINE(events);\nk_event_post(&events, BIT(0));
A condition variable must be paired with a predicate under a mutex; waiting releases and later reacquires that mutex.|while (!available) { k_condvar_wait(&changed, &lock, K_FOREVER); }
Atomic operations protect individual supported atomic accesses; multi-step object invariants still need a protocol.|atomic_inc(&counter);\natomic_val_t n = atomic_get(&counter);
Spinlocks protect short nonblocking sections across CPUs; local interrupt locking alone does not serialize another CPU.|k_spinlock_key_t key = k_spin_lock(&spin);\nshared_count++;\nk_spin_unlock(&spin, key);
Choose one global lock order and handle timeout failures; bounded waits are not automatically deadlock-free.|if (k_mutex_lock(&lock, K_MSEC(20)) != 0) { return -EBUSY; }
Use a mutex for ownership, a semaphore for count/notification and a queue for payload transfer.|/* Queue transfers both availability and a copied payload. */\nk_msgq_put(&queue, &record, K_NO_WAIT);
volatile forces relevant observable accesses but does not make increments atomic or establish a full synchronization protocol.|/* Correct atomic shared increment. */\natomic_inc(&counter);
''',
8:r'''
Message queues copy fixed-size records, so the sender's stack record can be reused after a successful put.|K_MSGQ_DEFINE(queue, sizeof(struct sample), 4, 4);\nint rc = k_msgq_put(&queue, &record, K_MSEC(10));
FIFO/LIFO APIs transfer pointers; a queued item's first word is reserved for the kernel link and its lifetime must outlast queuing.|struct item { void *reserved; int value; };\nk_fifo_put(&fifo, &persistent_item);
Pipes transfer byte streams; reads may return fewer bytes than requested, so preserve framing explicitly.|int n = k_pipe_write(&pipe, bytes, length, K_MSEC(10));
A ring buffer stores bytes with separate producer/consumer positions; multi-producer access requires external serialization.|uint32_t n = ring_buf_put(&ring, bytes, length);
Pointer transfer needs a clear allocation, consumption and release owner; copying and lifetime are separate concerns.|k_fifo_put(&fifo, block); /* Receiver returns block to its slab. */
Copy queues isolate small values; pointer queues avoid large copies but transfer lifetime responsibility.|struct sample copy;\nk_msgq_get(&queue, &copy, K_FOREVER);
A full queue is a design event; count dropped records or apply bounded blocking instead of silently losing state.|if (k_msgq_put(&queue, &record, K_NO_WAIT)) { atomic_inc(&drops); }
Separate acquisition from processing so slow consumers do not run in the acquisition context.|k_msgq_get(&queue, &record, K_FOREVER);\nprocess_record(&record);
CPU ordering and DMA cache visibility are different problems; a barrier alone does not clean dirty cache lines.|/* Cache-capable target only; align/size according to its rules. */\nint rc = sys_cache_data_flush_range(buf, len);
ISR producers must use only ISR-safe operations and nonblocking timeouts; defer expensive processing to a thread.|int rc = k_msgq_put(&queue, &record, K_NO_WAIT);
''',
9:r'''
Uptime is monotonic since boot; cycles provide finer counters whose conversion depends on the configured frequency.|int64_t ms = k_uptime_get();\nuint32_t cycles = k_cycle_get_32();
Relative waits measure from the call; an absolute schedule targets a fixed time base.|int64_t next = k_uptime_get() + 100;\nk_sleep(K_TIMEOUT_ABS_MS(next));
A timer expiry handler runs in clock interrupt context; it may signal work but must not sleep.|static void expiry(struct k_timer *t) { k_sem_give(&ready); }
The system workqueue is a shared thread; slow handlers delay unrelated work using the same queue.|K_WORK_DEFINE(work, handle);\nk_work_submit(&work);
Delayable work combines a timeout with queued execution; reschedule changes its deadline according to API semantics.|k_work_reschedule(&debounce, K_MSEC(20));
A dedicated workqueue isolates slow operations at the cost of another stack and scheduler object.|k_work_queue_start(&queue, stack, K_THREAD_STACK_SIZEOF(stack), 6, NULL);
Repeated submits can coalesce; cancellation needs synchronization before freeing handler-owned context.|struct k_work_sync sync;\nk_work_cancel_delayable_sync(&debounce, &sync);
Measure before/after with a hardware-appropriate counter and account for logging overhead and counter wrap.|uint32_t elapsed = k_cycle_get_32() - start;\nuint64_t ns = k_cyc_to_ns_floor64(elapsed);
A fixed next-release deadline avoids accumulating processing time into every period; define an overrun policy.|next += 100;\nk_sleep(K_TIMEOUT_ABS_MS(next));
''',
10:r'''
Interrupt routing uses architecture/SoC metadata and a supported controller; do not invent vector numbers.|/* Template: replace real IRQ and priority from the target. */\nIRQ_CONNECT(MY_IRQ, MY_PRIO, isr, NULL, 0);
An ISR must finish quickly, cannot sleep and may call only APIs explicitly permitted in interrupt context.|k_sem_give(&ready); /* Process in a waiting thread. */
Zero-latency IRQs are architecture/configuration-specific and bypass normal kernel masking; treat them as outside normal kernel interaction.|/* Conceptual IRQ flag; only on supporting targets. */\nIRQ_ZERO_LATENCY
Higher interrupt urgency and nesting are architecture-dependent; measure worst-case masking and nested execution.|uint32_t entered = k_cycle_get_32(); /* Instrument, do not print in ISR. */
Deferred work moves nonurgent processing into a schedulable thread.|k_work_submit(&deferred);
A DMA transfer has device/channel setup, source/destination blocks, request routing and completion handling.|struct dma_config cfg = { .channel_direction = MEMORY_TO_MEMORY, .block_count = 1 };
DMA buffers must remain alive and satisfy alignment/cache requirements until completion or confirmed cancellation.|static uint8_t rx_buf[256] __aligned(32); /* Verify actual target requirement. */
A completion callback records status and signals a thread; error codes and callback context follow the driver contract.|static void done(const struct device *d, void *u, uint32_t ch, int status)\n{ /* Record status; signal a thread using ISR-safe operations. */ }
A ping-pong pipeline processes one buffer while DMA fills another, with explicit ownership at each completion.|enum owner { FREE, DMA_OWNED, CPU_OWNED };
DMA request IDs, channels and cache policy vary by SoC; start from a matching board sample.|west build -b YOUR_DMA_BOARD "$ZEPHYR_BASE/samples/drivers/dma/loop_transfer"
''',
11:r'''
Static storage persists for the program; stack storage belongs to a call/thread; heap storage requires explicit release.|static uint8_t persistent[32];\nuint8_t temporary[16];
Check allocations, bound sizes and free exactly once; avoid unpredictable heap use in critical paths.|void *p = k_malloc(64);\nif (p != NULL) { k_free(p); }
Memory slabs allocate equal-size blocks and bound allocation behavior and memory use.|K_MEM_SLAB_DEFINE(pool, 32, 4, 4);\nvoid *block;\nint rc = k_mem_slab_alloc(&pool, &block, K_NO_WAIT);
Pools make capacity explicit; general heap fragmentation can make a large allocation fail despite free bytes.|/* Four fixed blocks cannot promise a fifth allocation. */\nk_mem_slab_free(&pool, block);
Measure unused stack and exercise worst-case paths; guards detect some overruns but do not replace sizing.|size_t unused;\nint rc = k_thread_stack_space_get(tid, &unused);
Packed layouts may produce unaligned fields; parse external bytes explicitly instead of dereferencing a packed register struct.|uint16_t v = sys_get_le16(&packet[1]);
Userspace uses permissions and memory domains to limit access, subject to MPU/MMU and architecture support.|CONFIG_USERSPACE=y
A user thread can only access granted kernel objects and allowed memory through supported interfaces.|k_object_access_grant(&ready, user_tid);
A protection fault is evidence of access violation; capture fault status and the instruction/address before guessing.|/* GDB: inspect the actual exception frame and fault registers. */\ninfo registers
Shared memory on another core requires an ownership and coherency protocol plus signaling; a C pointer alone is insufficient.|struct shared_desc { uint32_t sequence; uint32_t length; };
''',
12:r'''
A device object links a configured hardware instance to driver state and API; readiness reflects initialization success.|const struct device *dev = DEVICE_DT_GET(DT_NODELABEL(td0));\nif (!device_is_ready(dev)) { return -ENODEV; }
Immutable configuration holds instance parameters; mutable data holds state; an API table exposes operations.|struct td_cfg { int initial; };\nstruct td_data { atomic_t value; };
Device definition macros generate instance objects and initialization metadata for enabled nodes.|DEVICE_DT_INST_DEFINE(0, td_init, NULL, &data, &cfg, POST_KERNEL, 90, NULL);
DT_DRV_COMPAT selects matching instances and foreach macros generate one object per enabled instance.|#define DT_DRV_COMPAT techdhaba_counter\nDT_INST_FOREACH_STATUS_OKAY(TD_DEFINE)
A driver source must actually be compiled and its Kconfig enabled; a devicetree binding alone does not link code.|zephyr_library_sources_ifdef(CONFIG_TD_COUNTER td_counter.c)
A small virtual counter driver is enough to demonstrate binding, instance data, initialization and an application-facing API.|int td_counter_get(const struct device *dev, int *out);
Callbacks and async operations need documented execution context, buffer ownership and cancellation semantics.|typedef void (*td_done_t)(int status, void *user);
Serialize state shared by application threads and callback/ISR contexts using a compatible mechanism.|atomic_set(&data->value, new_value);
Power callbacks must preserve correct device state across suspend and resume; use PM only when the driver supports it.|PM_DEVICE_DT_INST_DEFINE(0, td_pm_action);
An undefined __device_dts_ord symbol often means a referenced device instance was not produced by its driver.|rg '__device_dts_ord' build/driver/zephyr/zephyr.map
Applications request behavior through the API; the driver owns hardware details and initialization.|int rc = td_counter_get(dev, &count);
''',
13:r'''
GPIO configuration includes logical polarity; input reads and output writes must match the selected pin flags.|int rc = gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);
An edge ISR only schedules delayed work; the worker samples the stable level after a debounce interval.|k_work_reschedule(&button_work, K_MSEC(25));
UART polling is simple but blocking; IRQ and async modes require their distinct buffer/callback contracts.|uart_poll_out(console, 'T');
I2C transfers can fail due to wiring, address, power or bus state; preserve and report the actual error.|int rc = i2c_write_read_dt(&sensor, &reg, 1, buf, sizeof(buf));
SPI transactions need mode, frequency, word size and CS behavior; keep TX/RX buffers valid through completion.|int rc = spi_transceive_dt(&spi, &tx_set, &rx_set);
ADC channels need gain, reference, acquisition time and input selection appropriate to the analog source.|int rc = adc_channel_setup_dt(&adc);\nint rc2 = adc_read_dt(&adc, &sequence);
PWM APIs use a channel period and pulse width; physical behavior depends on polarity and controller resolution.|int rc = pwm_set_dt(&pwm, PWM_MSEC(20), PWM_MSEC(1));
The counter subsystem exposes hardware counting and alarms independently of kernel software timers.|uint32_t ticks;\nint rc = counter_get_value(counter_dev, &ticks);
A watchdog must be fed only after meaningful health checks; supported timeouts and reset behavior are hardware-specific.|int rc = wdt_feed(wdt_dev, channel_id);
RTC maintains calendar-style time only with suitable hardware/clock/power configuration; uptime is different.|struct rtc_time now;\nint rc = rtc_get_time(rtc_dev, &now);
Sensor APIs expose standard channels; trigger callbacks can have driver-specific context and should defer slow work.|sensor_sample_fetch(sensor);\nsensor_channel_get(sensor, SENSOR_CHAN_AMBIENT_TEMP, &value);
I2S uses clock, format and memory-block ownership contracts; configure against a real codec and board wiring.|int rc = i2s_configure(i2s_dev, I2S_DIR_TX, &cfg);
CAN needs transceiver, bitrate and bus termination; CAN FD requires controller and transceiver support.|int rc = can_start(can_dev);
USB needs a board with a supported USB device controller and correct stack/sample configuration.|west build -b YOUR_USB_BOARD "$ZEPHYR_BASE/samples/subsys/usb/console"
''',
14:r'''
zbus gives publishers a stable channel contract and observers a way to react without direct module references.|int rc = zbus_chan_pub(&channel, &reading, K_MSEC(20));
Normal subscribers queue channel references; message subscribers preserve per-publication message copies with capacity limits.|const struct zbus_channel *changed;\nzbus_sub_wait(&subscriber, &changed, K_FOREVER);
Listeners run in publisher context while the channel is locked; do not block or recursively acquire it.|const struct reading *r = zbus_chan_const_msg(chan);
Validate a message before distributing it; handle failed publication and observer resource exhaustion.|if (zbus_chan_pub(&channel, &reading, K_NO_WAIT) != 0) { dropped++; }
A later channel read sees current state, not necessarily each historical event; select the observer type accordingly.|zbus_chan_read(changed, &latest, K_MSEC(20));
Queues deliver records to consumers; zbus distributes channel state/events to multiple observers according to their type.|/* Single consumer stream: k_msgq; multi-observer state: zbus. */
D-Bus is generally a process IPC service with a different runtime and transport model; zbus is in-process embedded communication.|/* zbus runs inside the Zephyr application address space. */
Keep sensor acquisition, decision and transport modules behind typed contracts so transport can change independently.|struct reading { int32_t milli_c; uint32_t sequence; };
A state machine makes startup, healthy, degraded and recovery transitions explicit and testable.|enum state { STARTING, HEALTHY, DEGRADED, RECOVERING };
''',
15:r'''
GAP controls discovery and connections; GATT organizes application attributes and access operations.|int rc = bt_enable(NULL);
Advertisements expose limited discovery data; scanning and connection creation are distinct procedures.|int rc = bt_le_scan_start(BT_LE_SCAN_ACTIVE, device_found);
Central initiates a connection; peripheral advertises connectably; roles do not decide every GATT client/server behavior.|/* Peripheral teaching baseline. */\nCONFIG_BT_PERIPHERAL=y
Services group characteristics; descriptors such as CCC configure client behavior.|BT_GATT_PRIMARY_SERVICE(&service_uuid)
Use a consistent 128-bit UUID contract and document byte encoding through Zephyr helpers.|BT_UUID_128_ENCODE(0x12345678,0x1234,0x5678,0x1234,0x56789abcdef0)
Read/write are client operations; notify is unacknowledged at ATT level and indicate includes confirmation.|int rc = bt_gatt_notify(conn, attr, payload, len);
Notifications require a client subscription represented by the CCC descriptor; connection alone is insufficient.|BT_GATT_CCC(ccc_changed, BT_GATT_PERM_READ | BT_GATT_PERM_WRITE)
ATT notification payload is constrained by negotiated MTU; application fragmentation is needed for larger messages.|uint16_t mtu = bt_gatt_get_mtu(conn); /* Account for ATT overhead. */
Pairing establishes security; bonding stores keys; authentication strength depends on the pairing method and policy.|int rc = bt_conn_set_security(conn, BT_SECURITY_L2);
Persistent Bluetooth state needs settings initialization/loading with a valid backend before normal use.|int rc = settings_load();
Handle disconnection explicitly, release owned connection references and schedule advertising/reconnect from an appropriate context.|bt_conn_unref(owned_conn);\nowned_conn = NULL;
Use sequence IDs, bounded command lengths and explicit acknowledgments; reconnect must not repeat a non-idempotent action blindly.|struct command { uint32_t seq; uint8_t opcode; };
Keep referenced connections alive with bt_conn_ref and follow API-specific buffer-copy or lifetime rules.|owned_conn = bt_conn_ref(conn);
''',
16:r'''
An interface being administratively up does not prove link or IP readiness; wait for relevant network events.|struct net_if *iface = net_if_get_default();
Sockets expose streams or datagrams; handle short sends/receives and all error paths.|int fd = zsock_socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
DNS resolves names; DHCP configures addresses; both can fail or take time independently.|int rc = zsock_getaddrinfo("example.com", "443", &hints, &result);
Wi-Fi/Ethernet link setup is board/driver-specific; use the target sample before layering application protocols.|west build -b frdm_rw612 "$ZEPHYR_BASE/samples/net/wifi/shell"
MQTT requires a live network, broker configuration, event processing and keepalive maintenance.|int rc = mqtt_connect(&client);
HTTP handles request/response framing; TLS adds certificate validation and secure transport rather than fixing application trust decisions.|int rc = http_client_req(fd, &request, 5000, user_data);
Use bounded retries with backoff and explicit state; a failed connection is not repaired by a tight infinite retry loop.|k_sleep(K_MSEC(backoff_ms));
Do not hardcode secrets in shared examples; use supported credentials and protected storage appropriate to the target threat model.|int rc = tls_credential_add(tag, TLS_CREDENTIAL_CA_CERTIFICATE, ca, ca_len);
Capture packets with timestamps and correlate them with actual device events; protect credentials in captures.|west build -d build/net -t menuconfig
Socket portability does not make radio initialization, blobs, pinctrl or TLS backend identical across boards.|/* Keep board link setup separate from publish_sample(). */
''',
17:r'''
Flash programming and erasing have granularity and alignment rules; erased value and write blocks are device properties.|size_t block = flash_get_write_block_size(flash_dev);
Fixed partitions reserve address ranges; compare offsets/sizes before combining storage and firmware slots.|#define STORAGE FIXED_PARTITION_ID(storage_partition)
Flash areas restrict operations to a selected partition; offsets inside the area are relative.|const struct flash_area *area;\nint rc = flash_area_open(STORAGE, &area);
NVS maps IDs to records on erase sectors, using metadata to recover from interrupted writes.|ssize_t n = nvs_write(&fs, 1, &counter, sizeof(counter));
Settings gives named key/value handlers; persistence depends on an enabled backend such as NVS.|int rc = settings_save_one("td/period", &period, sizeof(period));
LittleFS targets embedded flash needs; FAT is useful for block media/interoperability; neither removes backend requirements.|struct fs_file_t file;\nfs_file_t_init(&file);
Mount first, initialize file objects, check return values and close objects on every path.|int rc = fs_open(&file, "/lfs/config", FS_O_CREATE | FS_O_WRITE);
Throttle writes and persist meaningful changes; frequent repeated writes waste flash endurance.|if (new_period != saved_period) { persist_pending = true; }
Power-loss testing should cut power at controlled points and verify recoverability, not just a normal software reset.|/* Commit a versioned record; check validity after reboot. */\nstruct config_record { uint32_t version; uint32_t crc; };
Keep application configuration and Bluetooth keys in a coherent settings setup; validate missing/invalid records.|settings_subsys_init();\nsettings_load();
''',
18:r'''
MCUboot chooses and verifies an application; it is a separate firmware image, not a library replacing main.|SB_CONFIG_BOOTLOADER_MCUBOOT=y
Sysbuild orchestrates image dependencies and per-image configuration with distinct output directories.|west build --sysbuild -b nrf52840dk/nrf52840 projects/11_mcuboot -d build/booted
Headers/trailers and slot alignment depend on the chosen boot strategy; do not invent slot sizes.|cat build/booted/domains.yaml
Signing authenticates an image; encryption hides contents; the mechanisms solve different requirements.|# Inspect the generated signed image; keep private keys out of the archive.\nls build/booted/*/zephyr/zephyr.signed.bin
Development keys are reproducible test assets; production private keys need controlled access and lifecycle management.|/* Never embed a production signing private key in application source. */
Swap, overwrite and direct-XIP strategies have different slot/trailer/rollback requirements; select one supported layout.|west build -d build/booted -t menuconfig
Test boots can roll back unless confirmed; permanent requests and confirmation have different timing and purpose.|int rc = boot_write_img_confirmed();
Confirm only after meaningful self-tests; sleeping for three seconds is not a health check.|if (sensor_ok && storage_ok) { boot_write_img_confirmed(); }
mcumgr is a management protocol layer; SMP transport and image management must be built and reachable.|west build --sysbuild -b nrf52840dk/nrf52840 "$ZEPHYR_BASE/samples/subsys/mgmt/mcumgr/smp_svr"
Select UART or BLE transport in the pinned SMP sample and preserve its required configuration fragments.|# Inspect the sample's sample.yaml and README.rst before selecting CONF_FILE.
An application version label is not anti-rollback; anti-rollback needs a trusted policy and protected monotonic state when required.|/* Record image version and trusted security-counter policy separately. */
Interrupt an actual update and inspect bootloader recovery evidence; use controlled lab hardware and recoverable flashing access.|/* Test points: upload, trailer update, first boot, pre-confirmation. */
Factory flash bypasses normal delivery; application update, bootloader update and OTA must have separate procedures.|/* Transport -> staging -> verification -> boot -> health -> confirmation. */
''',
19:r'''
Idle can select supported power states; entering them depends on policy, enabled devices and wake constraints.|k_sleep(K_SECONDS(1)); /* Lets the idle thread run. */
System PM concerns the CPU/system state; device PM suspends/resumes specific peripherals.|CONFIG_PM=y\nCONFIG_PM_DEVICE=y
Runtime PM balances usage references; every successful get needs a matching put.|int rc = pm_device_runtime_get(dev);\n/* Use dev only on success; then pm_device_runtime_put(dev). */
A wake source must remain powered/routed through the selected sleep state; a configured GPIO IRQ may be insufficient.|/* Board-specific: verify wake-capable pin and power-state table. */
Tickless operation reduces periodic tick wakeups but does not guarantee low current if peripherals remain active.|CONFIG_TICKLESS_KERNEL=y
Suspend/resume must preserve or restore state and reject unsupported actions safely.|int rc = pm_device_action_run(dev, PM_DEVICE_ACTION_SUSPEND);
Measure the actual board supply current over active/sleep duty cycles using suitable equipment.|/* Log timestamps separately; collect current waveform with the instrument. */
Debug probes, USB bridges and logging can prevent sleep or dominate board current; isolate these effects experimentally.|CONFIG_LOG=n
A low-power node samples briefly, batches processing/transmission and sleeps with a documented wake strategy.|sample_once();\nk_sleep(K_SECONDS(10));
''',
20:r'''
printk is a simple output facility; logging adds module levels, backends and buffering choices.|LOG_MODULE_REGISTER(td, LOG_LEVEL_INF);\nLOG_INF("sample=%d", value);
Deferred logging moves formatting/transport work, but buffers can fill and timing behavior changes.|CONFIG_LOG=y\nCONFIG_LOG_MODE_DEFERRED=y
Assertions catch violated assumptions and enter fatal handling; production failure policy must be defined.|__ASSERT(value >= 0, "invalid value");
Use the board runner and exact ELF; a probe connection alone does not prove the flashed image matches the source.|west debug -d build/app
Watchpoints catch accesses with limited hardware resources; optimization can remove source-level variables.|# GDB\nbreak main\nwatch shared_count
Thread-aware views depend on debugger/RTOS integration; inspect stacks and blocked objects to explain scheduling.|# GDB with supported Zephyr awareness\ninfo threads
Stack diagnostics measure configured/observed usage, not every future path; include worst-case interrupts and logging.|int rc = k_thread_stack_space_get(tid, &unused);
Cortex-M CFSR/HFSR and the stacked PC help distinguish fault classes; unavailable or invalid addresses must be interpreted carefully.|# GDB, Cortex-M only\nx/wx 0xE000ED28\nx/wx 0xE000ED2C
Core dumps require a supported backend and enough storage/transport; collect matching ELF and configuration.|CONFIG_DEBUG_COREDUMP=y
Tracing captures event order/latency with overhead; timestamp sources and buffer loss must be documented.|uint32_t stamp = k_cycle_get_32();
Debug optimization preserves inspectability better than an aggressive release build but can alter timing and size.|CONFIG_DEBUG=y\nCONFIG_DEBUG_OPTIMIZATIONS=y
Reproduction needs seed, configuration, load and actual logs; preserve the first failure rather than repeatedly rerunning silently.|LOG_ERR("seq=%u state=%d rc=%d", seq, state, rc);
''',
21:r'''
Pure functions can be tested without peripherals; adapters isolate hardware-dependent I/O.|bool alarm_high(int milli_c) { return milli_c >= 30000; }
ztest suites organize cases and setup/teardown fixtures; choose isolation per test or per suite deliberately.|ZTEST(alarm, threshold) { zassert_true(alarm_high(30000)); }
Fakes provide controlled dependencies and error injection; assert behavior instead of implementation details.|/* Inject -EIO and verify policy enters DEGRADED. */\nint fake_read(void) { return -EIO; }
Twister reads testcase.yaml/sample.yaml metadata and selects supported platforms and harnesses.|west twister -T projects/12_ztest -p qemu_cortex_m3 --inline-logs
Emulation tests algorithms and kernel behavior; real hardware is needed for analog, radio, timing and power claims.|/* A passing emulator test does not validate a physical I2C bus. */
Coverage shows exercised code/conditions; it does not prove requirements completeness or absence of races.|west twister -T projects/12_ztest -p qemu_cortex_m3 --coverage
Warnings and static analysis catch classes of defects but need triage and target-aware configuration.|target_compile_options(app PRIVATE -Wall -Wextra)
Sanitizers are target/toolchain-dependent; do not enable host-only instrumentation blindly on an MCU.|/* Select a supported native test platform for sanitizer experiments. */
A CI matrix compiles supported board/configuration combinations and saves logs/artifacts for failures.|# Matrix example: qemu_cortex_m3 and native_sim/native/64.
HIL controls real stimuli, power and observations; account for fixture errors separately from DUT failures.|/* Fixture action: disconnect sensor; DUT must report invalid sample. */
Regression tests reproduce a known defect and fail before its fix; test timeouts and resource exhaustion too.|zassert_false(alarm_high(29999));\nzassert_true(alarm_high(30000));
''',
22:r'''
Architecture implements CPU conventions; SoC describes silicon integration; board supplies actual wiring and external components.|west boards | rg 'stm32f4_disco|frdm_rw612'
Board layout follows the selected Zephyr release; use a neighboring board with the same SoC as a reference.|ls "$ZEPHYR_BASE/boards/nxp/frdm_rw612"
Board metadata identifies targets; DTS describes hardware; defconfig enables board defaults; runners flash/debug.|cat "$ZEPHYR_BASE/boards/nxp/frdm_rw612/board.yml"
Validate clocks and memory before peripherals; a wrong console pin can hide an otherwise running system.|# Inspect chosen console and pinctrl in the final zephyr.dts.
Bring up reset, clock, console and LED before complex storage/radio features; add one verified step at a time.|west build -b NEW_BOARD "$ZEPHYR_BASE/samples/hello_world"
A module descriptor connects external code to CMake/Kconfig and can provide DTS/board roots.|build:\n  cmake: .\n  kconfig: Kconfig
The manifest pins a module revision; local overrides should be explicit and reproducible.|west manifest --freeze > manifest-lock.yml
Use stable internal interfaces and tests so shared modules do not depend on one application's globals.|target_sources(app PRIVATE src/policy.c)
Upstream contributions need issue context, focused patches, tests and compliance checks according to current project guidance.|git diff --check\ngit format-patch -1
''',
23:r'''
SMP allows simultaneous execution, so local interrupt masking cannot protect shared state from another CPU.|k_spinlock_key_t key = k_spin_lock(&lock);\n/* Short shared-state update. */\nk_spin_unlock(&lock, key);
IPC/OpenAMP add cross-core transport and lifecycle requirements; memory cache ownership and signaling must be specified.|struct ipc_service_cb callbacks = { .bound = endpoint_bound, .received = received };
TrustZone isolates secure/nonsecure worlds; TF-M provides secure services on supported layouts and targets.|/* Build a supported TF-M PSA sample before custom secure partition work. */
Enable the pinned optional Rust module and follow its supported platforms; safe wrappers must uphold all C FFI contracts.|west config manifest.project-filter +zephyr-lang-rust\nwest update zephyr-lang-rust
A real inference pipeline needs a trained model, preprocessing agreement and held-out evaluation; rule-based demos are not trained AI.|struct features { int32_t mean_square; };
AI can propose code and tests; engineers must review requirements and run actual checks before accepting results.|/* Prompt: report actual build/test commands and failures; do not infer success. */
Record external module revisions, unsupported APIs and integration status so an example is not mistaken for a validated product.|west list -f '{name} {revision}' > revisions.txt
''',
24:r'''
Separate acquisition, policy and transport; queues preserve records while zbus publishes shared state to multiple consumers.|struct sample { uint32_t seq; int32_t milli_c; bool valid; };
Expose selected sensor values over GATT and persist configuration through a tested settings backend.|settings_save_one("td/threshold", &threshold, sizeof(threshold));
A two-board protocol needs command IDs, completion ACKs, retries and duplicate suppression across reconnection.|struct ack { uint32_t seq; int32_t result; };
Stage a signed update through a real transport, test boot, confirm after health checks and prove rollback separately.|if (self_test_passed) { boot_write_img_confirmed(); }
Choose a wake schedule, measure current and compute average consumption from the captured duty cycle.|/* Iavg = sum(current_i * duration_i) / total_duration. */
A custom driver should have binding/schema, instance generation and behavioral tests with at least two configurations.|DT_INST_FOREACH_STATUS_OKAY(TD_DEFINE)
MQTT reconnect is a state machine; define queue/drop policy while offline and validate broker recovery.|enum link_state { OFFLINE, CONNECTING, ONLINE, BACKOFF };
Integrate features incrementally and define health ownership; watchdog feeding must depend on progress of critical components.|if (sensor_progress && transport_progress) { wdt_feed(wdt_dev, channel); }
'''
}
