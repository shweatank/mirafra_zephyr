"""Worked answers and narrowly scoped, reviewable reference changes."""
import difflib, re
from pathlib import Path

ANSWERS={
'overview':[
 'Replace the heartbeat label with `training heartbeat`. Rebuild and identify the src/main.c object in verbose output. The link stage also reruns.',
 'The static worker prints worker messages and main prints main messages. The changed reference names both roles. Output order depends on readiness, priority and wake time, so compare counts and identity rather than demanding one interleaving.',
 'main and worker each own an independent thread lifecycle. Returning from main ends main only. The static worker retains its own stack and remains eligible until its entry returns.'],
'setup-west':[
 'Run `python --version`, `west --version`, `west topdir`, `west list`, `git -C "$ZEPHYR_BASE" rev-parse HEAD` and the selected compiler --version. Save actual command output, not the versions printed in this guide.',
 'Build with two distinct `-d` directories, then run `diff -u build/first/zephyr/.config build/second/zephyr/.config`. If the inputs and targets match, configuration should agree. Absolute metadata paths can differ in other artifacts.',
 'Run `west topdir` from the application directory. Compare that location with the intended workspace. Set ZEPHYR_BASE explicitly or use the correct initialized workspace and its active virtual environment.'],
'build-generated':[
 'Locate `build/zephyr/.config`, `build/zephyr/zephyr.dts`, `build/zephyr/include/generated/zephyr/autoconf.h`, and `build/zephyr/zephyr.elf`. Match a configured option and node across input and generated output.',
 'Pass `-- -DCMAKE_EXPORT_COMPILE_COMMANDS=ON` to west build. Open build/compile_commands.json, locate src/main.c and reuse that command with preprocessing flags in a private output directory. Preserve its include paths and definitions.',
 'Check node status in zephyr.dts, compatible-to-driver matching, driver CONFIG values in .config, and driver source selection in CMake. DEVICE_DT_GET cannot create an object whose driver was never linked.'],
'boot-init':[
 'Exchange priorities 80 and 81 on the POST_KERNEL markers. The marker sequence becomes 12QPA. Initialization levels still constrain order before and after those entries.',
 'Run `west build -d BUILD_DIRECTORY -t initlevels`. Find the five application init entries and compare their levels and priorities with src/main.c. Other drivers can appear between these entries.',
 'Keep PRE_KERNEL preparation nonblocking. Store a flag or small state there, and perform delayed work in APPLICATION initialization or a thread after kernel services are available.'],
'cmake-scopes':[
 'The exercise starter intentionally changes the td_policy public include path to PRIVATE. td_policy still finds its header, but app cannot include it. Restore PUBLIC in the solution. Keep the internal directory PRIVATE.',
 'The practical reference declares `add_library(td_units INTERFACE)`, assigns its helper include path with INTERFACE, and links app to td_units. The helper converts 31 C to 31000 mC before policy evaluation.',
 'Change `target_include_directories(td_policy PRIVATE include)` to PUBLIC for the exported API directory. Avoid a global include_directories call, which can conceal an incorrect target dependency.'],
'kconfig':[
 'Set CONFIG_TD_PERIOD_MS=200 in prj.conf. Confirm .config contains that value and the output identifies a 200 ms period.',
 'Use `west build ... -- -DEXTRA_CONF_FILE=debug.conf`. The fragment selects CONFIG_TD_PERIOD_MS=50. Check the final .config instead of assuming the fragment won.',
 'A request such as CONFIG_TD_PERIOD_MS=1 violates range 10–5000. Read the warning, choose a supported value, and rebuild. Do not edit generated autoconf.h.'],
'devicetree':[
 'Change initial-value from 7 to 9 in app.overlay. The build-time DT example prints DT value=9 after rebuilding.',
 'The reference adds td1 with initial-value 100, instantiates it through the same driver macro, and reads both devices independently.',
 'Remove initial-value from the training node to reproduce a binding error. Restore it because the binding marks the property required. Configuration should fail before C compilation when the required property is missing.'],
'device-model':[
 'Change the minimal td0 initial-value to 9. The solution also updates the demonstration check from 7 to 9 so the app still reflects its intended result.',
 'The practical driver already exposes checked read and write operations. The reference writes 42 to device A and reads device B independently. Trace wrapper, API table, instance data and return code.',
 'Guard a NULL output pointer before taking the data lock or writing through it, then return -EINVAL. The corrected minimal driver includes this guard. Its existing state remains untouched on failure.'],
'threads':[
 'Change the worker sleep from 200 ms to 100 ms. Keep main at 400 ms. Compare worker/main output counts and explain the new ready times.',
 'Create the dynamic worker with K_MSEC(100), retain input=21 until join completes, and then check result=42. The parameter storage remains alive throughout execution.',
 'Allocate separate K_THREAD_STACK_DEFINE and struct k_thread objects for simultaneously active workers. Alternatively join and prove termination before reusing storage.'],
'scheduling':[
 'Change worker priority from 5 to 2. Compare its eligibility with main and predict the effect at the delayed start. Main still sleeps between ticks.',
 'Build both provided variants. The practical worker uses K_PRIO_COOP(0) and performs a bounded 20 ms CPU burst. The native timing model may not reproduce MCU preemption timing, so confirm the scheduling conclusion on a physical target or architecture-appropriate emulator.',
 'k_yield does not make a lower-priority thread eligible ahead of a ready higher-priority thread. Wait on an event, block for data or deliberately sleep when the task has no work.'],
'timing':[
 'Change the one-shot delay from 500 ms to 250 ms. k_timer_status_sync still returns one expiry, and the next status read returns zero because reading consumes the recorded count.',
 'Change the bounded simulated work from 1000 us to 20000 us. The absolute-deadline example continues incrementing the target time by 100 ms. A relative sleep after work adds the work time to each period. Compare actual timestamps.',
 'The semaphore limit of one coalesces repeated gives. Use a suitably bounded counting semaphore when only the count matters, or message records when each event carries data. Count saturation or rejected records explicitly.'],
'interrupts':[
 'Timer expiry should report interrupt context, while the work handler reports thread context. Do not interpret a software timer as an external IRQ latency measurement.',
 'The reference changes the queue to two entries and introduces a 100 ms worker delay. ISR puts keep K_NO_WAIT and increment the atomic drop count on failure.',
 'In the ISR copy a small event to k_msgq with K_NO_WAIT or give a semaphore. A thread performs the blocking operation. Define a drop, count or resynchronization policy for overload.'],
'workqueues':[
 'The starter uses schedule for the second request. An existing one-second delay stays in effect. The corrected reference uses reschedule so the deadline moves to 250 ms after the second request.',
 'The reference reduces the synthetic producer period to 20 ms. Compare the separately counted events with handler invocations. Equal counts on a quiet run do not prove that coalescing cannot occur under load.',
 'Use static storage or an owner object that outlives every pending/running use. Stop the source, then use an appropriate synchronized cancel or flush before freeing the owner.'],
'mutexes':[
 'Change the threshold increment from 1000 to 2000. The protected result becomes 32000.',
 'The solution adds mirrored_counter and increments it under the same mutex as counter. After both workers signal completion, both values are 2000. The invariant holds at every unlock boundary.',
 'Thread A holding lock1 while waiting for lock2 and B holding lock2 while waiting for lock1 creates a cycle. Require both paths to acquire lock1 then lock2, and release in reverse order.'],
'semaphores':[
 'Change the semaphore limit from one to two. Both nonblocking takes now succeed and the final available count is zero.',
 'Count timer expiry attempts separately from successful takes. A saturated binary semaphore does not retain multiplicity. Increase the count limit only after choosing a bounded maximum and overflow policy.',
 'If edges carry payloads, use a message queue with timestamps and sequence numbers. If only the count matters, use a bounded counting semaphore or atomic counter plus a wake signal.'],
'message-queues':[
 'Change queue capacity from four to two. Preserve the producer timeout, then compare accepted sequence numbers and rejected puts. The exact interleaving is target-dependent.',
 'The overload reference increases worker delay to 200 ms. Existing sequence numbers expose skipped records, and the atomic drop counter accounts for rejected puts.',
 'Replace a short-lived buffer pointer with an inline byte array in the queue record, or allocate an item from a bounded pool and transfer ownership until the consumer returns it. k_msgq only copies the struct bytes.'],
'fifo-lifo':[
 'The solution uses a separate LIFO and separate items, preserving FIFO order 10,11,12 and demonstrating LIFO order 12,11,10.',
 'The practical app already has a sequence field. The solution adds a continuity check at the consumer and retains the final free-block count of four. Each allocated item is freed once.',
 'A linked item reserves its linkage word for the kernel. Enqueueing it again before removal can corrupt list membership. Wait for ownership to return or allocate a distinct item.'],
'events-polling':[
 'The reference posts BIT(0) twice and increments the atomic count twice. The reported flags remain one while count becomes two.',
 'The solution creates a second stop semaphore and polls an array of two readiness events. It consumes the object after observing its ready state.',
 'Define one clear owner for clearing bits. If the design needs occurrence counting, replace the bit with a counter or record queue. Clearing must not discard a new condition that a producer posted concurrently.'],
'memory':[
 'After freeing the first slab block, allocate again and check that it succeeds. Clear the old pointer to prevent a duplicate free. The solution supplies this exact sequence.',
 'The practical app allocates at most the four slab blocks and returns each after consumption. Wait for the consumer to join and verify k_mem_slab_num_free_get returns four.',
 'Keep the buffer until its final asynchronous user completes. Transfer exclusive ownership through the queue, or use a reference-counted scheme with one release per owner.'],
'atomics-ringbuffers':[
 'The ring buffer accepts eight of ten bytes. Drain it, then retry the unaccepted two bytes from input+accepted. The solution demonstrates this bounded remainder transfer.',
 'The practical reference keeps parser state and accepts one byte at a time. Test two-byte and mixed-size chunks while preserving the same frame contents and checksum.',
 'Reject a length above sizeof(parser.payload) before writing payload bytes. Reset or resynchronize parser state on rejection. The preserved td_parser implementation contains the bounds and checksum checks.'],
'gpio':[
 'Change the blink interval to 250 ms. For hardware selection, the supplied solution overlay sets led0 to orange_led_3, which resolves to PD13.',
 'Maintain one ISR-safe raw-edge counter and one worker-owned accepted-press counter. A stable quiet interval produces one accepted event. Record both counts after several presses.',
 'In the callback call k_work_reschedule on persistent delayable work. In its handler read the settled pin and decide whether to accept the press. Never call k_msleep in the ISR.'],
'uart-poll-irq':[
 'Change the greeting bytes in persistent storage and keep the configured 115200 8N1 terminal. Trace uart_poll_out for each transmitted byte.',
 'The IRQ callback drains RX into a bounded queue. Add the reporting count in the consumer context and account for rejected queue puts. Inspect state through a debugger when the console is disabled.',
 'Disable shell, console, logging backends and other consumers of the laboratory UART, or move the lab to another verified instance. The provided project disables console ownership.'],
'uart-async-dma':[
 'Change the persistent TX string, start the transfer and wait for TX_DONE or TX_ABORTED before editing it again. A pointer to a returned local array is invalid.',
 'Slow the copied-chunk consumer and check the existing dropped and errors counters. A rejected queue put drops its copied chunk, while the DMA buffer remains owned by the driver until release.',
 'RX_RDY reports a range and may occur several times per buffer. Only RX_BUF_RELEASED returns the buffer. The reference pool marks release there and supplies spare buffers on request.'],
'i2c':[
 'The exercise starter uses address 0x49 while the wired sensor remains at 0x48. Record the controller error, then restore reg=<0x48> in the solution.',
 'The practical reference tries each read at most three times, sleeps between failed attempts, and publishes valid=0 if all fail. Reconnection can recover on the next sampling round.',
 'Publish a record with valid=false and the current failure code. Keep last-good value and timestamp in separate fields if the product needs them. Do not silently relabel old data as a new reading.'],
'spi':[
 'The reference changes the transmit pattern. With PC3 wired to PC2, every returned byte must match at the selected mode and frequency.',
 'The practical solution increases the block from 64 to 96 bytes and retains the first-mismatch report. Increase only within the controller, stack and test limits.',
 'An open MISO can float or hold a level. The TX completion only proves the controller shifted data. Restore the verified loopback or use a real peripheral protocol and independent device response.'],
'pwm':[
 'At period 1 ms, use pulse 250 us for 25 percent duty. The supplied minimal reference already implements it. Measure period and active width with a scope.',
 'The practical reference produces 21 bounded steps, waits 50 ms between steps and returns at zero duty. A separate thread can continue while the fade sleeps.',
 'Reserve TIM4 CH1/PD12 for PWM. Remove GPIO writes to PD12 and check the resolved pinctrl. A pin can only implement the selected hardware function at one time.'],
'adc':[
 'Apply ground, then a measured safe input. Record raw counts, configured resolution, reference assumptions and conversion return. Expected ideal values depend on the actual reference.',
 'The practical reference accumulates eight samples in int32_t, averages the raw values and calls adc_raw_to_millivolts_dt. Compare its result and noise spread with individual readings.',
 'Use the configured ADC parameters through adc_raw_to_millivolts_dt and check its return code. If conversion is unsupported, report raw counts plus the missing reference information.'],
'custom-gpio':[
 'Change the application sleep from 500 ms to 250 ms. The module source remains unchanged, proving the public application behavior can vary independently.',
 'Choose an allowed PD13–PD15 output in the supplied mask and configure it through the custom GPIO API. A set mask is BIT(pin), and reset uses BIT(pin+16) in BSRR. The solution guide preserves the driver mask.',
 'Check gpio-reserved-ranges and the driver pin mask. Reject a reserved pin rather than changing unrelated MODER or BSRR bits. Some API-level assertions can reject invalid requests before driver entry.'],
'custom-uart':[
 'Modify only the echo greeting, then trace the private API wrapper, driver TX operation, hardware try_tx helper and USART data register write. Keep the buffer lifetime valid.',
 'For OVER8=0, BRR approximates PCLK/baud. For an illustrative PCLK=42 MHz and baud=115200, rounding yields 365 and actual baud about 115068.5. Read the real PCLK and enforce the driver error limit before using this result.',
 'Use clock_control_get_rate on the USART peripheral clock source. The CPU core clock can differ from APB1. The supplied module keeps the baud calculation helper separate so its input and range checks can be tested.'],
'logging':[
 'CONFIG_LOG_DEFAULT_LEVEL=4 allows debug by default, while the module declares its own debug level. Compare the resolved filters and observe each message. Build-time filtering can remove statements.',
 'Aggregate counters over a bounded interval and log one summary in a worker. The diagnostics example exposes named worker and stack evidence. Keep high-rate event handling separate from formatted output.',
 'Use an ISR-safe atomic counter, then report snapshots from a thread. Compare behavior with the documented log level and backend rather than treating logging as free.'],
'zbus':[
 'Change the initial synthetic publication from 25000 to 26000 mC. Every synchronous listener sees the new value for that publish.',
 'The practical solution adds a second synchronous listener with a bounded publication counter. Both observers stay short and never block on unrelated work.',
 'A normal subscriber queue carries a channel reference, so later reads can see the newest value. Select a message subscriber with sufficient bounded storage or copy records into an explicit queue when history matters.'],
'storage':[
 'Run the NVS executable twice with `-flash=/absolute/path/to/lab-flash.bin`. The second stored count should be one larger. Use an isolated file for this app, and keep it out of Git.',
 'Add a second settings key only after validating its name, exact length and legal range in the handler. The supplied reference demonstrates these checks for td/threshold and change-only saving.',
 'Compare incoming value with current state and call settings_save_one only when a meaningful change occurs. Update the in-memory state after successful persistence, and choose a documented wear/latency policy.'],
'ble':[
 'Change CONFIG_BT_DEVICE_NAME to TechDhaba-Exercise. Scan again and distinguish a cached client name from the current advertising content.',
 'Enable the CCC notification setting on the counter characteristic. Decode exactly four bytes in little-endian order. Handle notify errors before subscription as normal expected state.',
 'Inspect characteristic properties, CCC writes, client subscription status and bt_gatt_notify return. Connection alone does not subscribe or confirm application receipt.'],
'networking':[
 'Change the UDP payload to Exercise and compare the received length with sizeof(payload). The C string terminator is included because this lab transmits sizeof(payload).',
 'The TCP solution increases the payload beyond the server buffer. Its send and receive loops handle partial progress until the known fixed payload length completes. This lab uses a fixed-length framing agreement.',
 'Accumulate recv results until the agreed length arrives, EOF occurs or a timeout/error terminates the operation. A production variable-length protocol can use a bounded length prefix.'],
'modules':[
 'Change the reusable module threshold comparison input or function policy, rebuild, and observe the consumer result. The consumer includes only td_policy.h.',
 'The practical solution adds CONFIG_TD_POLICY_THRESHOLD to the module Kconfig and uses the resolved value in the consumer. The module is registered before find_package(Zephyr).',
 'Read module-discovery output, module.yml paths, the module CMakeLists source list and the consumer link dependency. A header declaration alone does not supply the linked implementation.'],
'mcuboot':[
 'After sysbuild, inspect domains.yaml and the image-specific configurations. Identify which image verifies signatures and which image contains application main.',
 'Use the STM32F407 workflow in WORKFLOW.md with the MCUboot module and Arm toolchain installed. Record the boot log, resolved slot layout, signed artifact and confirmation result. A compiled signed image is not a physical boot test.',
 'Evaluate mandatory health criteria before calling boot_write_img_confirmed. To observe rollback, first stage a real test upgrade using a compatible update mode and layout. Skipping confirmation in a factory image alone is insufficient.'],
'testing':[
 'The minimal suite checks 29999, 30000 and 30001 against a 30000 threshold. Add the boundary assertion before changing implementation. All three expectations come from the stated inclusive threshold rule.',
 'The practical suite checks a NULL output pointer, invalid threshold with unchanged output, and recovery on the next valid call. All six runtime cases must pass.',
 'Report compile-only as built, simulator runtime as simulator-tested and physical execution as hardware-tested. Keep the exact command and test report for each claim.'],
'debugging':[
 'Run the native ELF/executable under a compatible GDB, break at policy_input, inspect reading=31000 and the call stack. On STM32 use west debug with the matching probe and ELF.',
 'Pass `-- -DEXTRA_CONF_FILE=fatal.conf` when building the practical app. Run it in an isolated native session and expect k_panic to terminate with a fatal report. A successful nonzero fatal result is the intended observation.',
 'Match the failing image build identity to its ELF before symbolization. Preserve PC/LR/SP and architecture fault status. Reproduce the first incorrect operation instead of interpreting an unrelated symbol map.'],
'power-production':[
 'The baseline performs 1000 us of bounded busy work, then sleeps for two seconds. Compare this activity schedule, but do not infer physical current from simulation.',
 'Exercise the device get/read/put path with an injected read failure. Verify every successful get has a matching put and that the final software PM state returns to suspended.',
 'Check whether the PM callback actually disables clocks or controls the physical power rail. Measure current with board LEDs, probe and console effects documented. A state flag alone is insufficient.'],
'capstone':[
 'Change the synthetic alarm threshold from 30000 to 31000 in the minimal policy. Compare valid samples against the new inclusive threshold. The invalid sample must never report an active alarm.',
 'Run the practical app twice with its own `-flash=/absolute/path/to/capstone.bin`. The first run saves 31000 and the second reports loaded_threshold=31000 without an unnecessary rewrite.',
 'Make the consumer lower priority than the nonblocking producer, remove producer sleeps and reduce queue capacity to two. Keep invalid sample at sequence zero so an accepted invalid sample is visible. Count every rejected put, wait for the consumer to drain, and compare accepted+rejected with eight attempts.']
}

def apply_solution(t,n,starter,reference,sol):
    """Apply concrete source changes where the exercise calls for a code variant.

    Design/evidence tasks intentionally use a complete, correct baseline plus
    their worked reasoning. Each generated patch is an actual reference diff.
    """
    slug=t['slug']; main=reference/'src/main.c'
    def edit(rel,old,new,required=True,at=reference):
        p=at/rel
        if not p.exists() or old not in p.read_text():
            if required: raise ValueError(f'Missing solution edit {slug}/{n}: {rel}: {old!r}')
            return
        p.write_text(p.read_text().replace(old,new))
    if n==1:
        changes={
          'overview':('src/main.c','heartbeat %d','training heartbeat %d'),
          'kconfig':('prj.conf','CONFIG_TD_PERIOD_MS=100','CONFIG_TD_PERIOD_MS=200'),
          'devicetree':('app.overlay','<7>','<9>'),
          'threads':('src/main.c','K_MSEC(200)','K_MSEC(100)'),
          'scheduling':('src/main.c','NULL, 5, 0, 10','NULL, 2, 0, 10'),
          'timing':('src/main.c','K_MSEC(500)','K_MSEC(250)'),
          'mutexes':('src/main.c','threshold+=1000','threshold+=2000'),
          'semaphores':('src/main.c','tokens, 0, 1','tokens, 0, 2'),
          'message-queues':('src/main.c','sizeof(struct sample), 4, 4','sizeof(struct sample), 2, 4'),
          'spi':('src/main.c','0x12,0x34,0xA5,0x5A','0xAA,0x55,0x00,0xFF'),
          'zbus':('src/main.c','25000 + i','26000 + i'),
          'ble':('prj.conf','TechDhaba-Lab','TechDhaba-Exercise'),
          'networking':('src/main.c','"TechDhaba"','"Exercise"'),
        }
        if slug in changes: edit(*changes[slug])
        if slug=='boot-init':
            edit('src/main.c','post_early, POST_KERNEL, 80','post_early, POST_KERNEL, 81')
            edit('src/main.c','post_later, POST_KERNEL, 81','post_later, POST_KERNEL, 80')
        if slug=='cmake-scopes':
            edit('CMakeLists.txt','td_policy PUBLIC include','td_policy PRIVATE include',at=starter)
        if slug=='device-model':
            edit('app.overlay','<7>','<9>')
            edit('src/main.c','value == 7','value == 9')
        if slug=='i2c': edit('boards/stm32f4_disco.overlay','@48','@49',at=starter); edit('boards/stm32f4_disco.overlay','<0x48>','<0x49>',at=starter)
        if slug=='workqueues': edit('src/main.c','k_work_reschedule','k_work_schedule',at=starter)
        if slug=='events-polling':
            edit('src/main.c','atomic_inc(&produced);','atomic_inc(&produced);\n    atomic_inc(&produced);\n    k_event_post(&events, BIT(0));')
        if slug=='fifo-lifo':
            edit('src/main.c','K_FIFO_DEFINE(fifo);','K_FIFO_DEFINE(fifo);\nK_LIFO_DEFINE(lifo);\nstatic struct item reverse_items[3];')
            edit('src/main.c','    return 0;','''    for (int i=0;i<3;++i) { reverse_items[i].value=10+i; k_lifo_put(&lifo,&reverse_items[i]); }
    for (int i=0;i<3;++i) { struct item *p=k_lifo_get(&lifo,K_NO_WAIT); if (!p) { return 1; } printk("lifo=%d\\n",p->value); }
    return 0;''')
        if slug=='memory':
            edit('src/main.c','if (ra == 0) { k_mem_slab_free(&pool, a); }','''if (ra == 0) {
        k_mem_slab_free(&pool,a); a=NULL;
        int again=k_mem_slab_alloc(&pool,&a,K_NO_WAIT);
        printk("reallocate=%d\\n",again);
        if (!again) { k_mem_slab_free(&pool,a); a=NULL; }
    }''')
        if slug=='atomics-ringbuffers':
            edit('src/main.c','    return 0;','''    uint32_t remaining=(uint32_t)sizeof(tx)-written;
    uint32_t retried=ring_buf_put(&ring,tx+written,remaining);
    uint32_t extra=ring_buf_get(&ring,rx+read,sizeof(rx)-read);
    printk("retried=%u total=%u full_match=%d\\n",retried,read+extra,
           read+extra==sizeof(tx) && !memcmp(tx,rx,sizeof(tx)));
    return 0;''')
        if slug in {'uart-poll-irq','uart-async-dma','custom-uart'}:
            text=main.read_text();main.write_text(text.replace('TechDhaba','TechDhaba exercise'))
        if slug in {'gpio','custom-gpio'}:
            # Minimal blink apps express their delay in slightly different forms.
            text=main.read_text(); changed=re.sub(r'(K_MSEC\()500(\))',r'\g<1>250\2',text)
            changed=changed.replace('k_msleep(500)','k_msleep(250)')
            main.write_text(changed)
            if slug=='gpio':
                p=reference/'boards/stm32f4_disco.overlay'; p.parent.mkdir(exist_ok=True)
                p.write_text('/ { aliases { led0 = &orange_led_3; }; };\n')
        if slug=='capstone': edit('src/main.c','milli_c >= 30000','milli_c >= 31000')
    if n==2:
        if slug=='overview': edit('src/main.c','worker %d','worker role: %d'); edit('src/main.c','main %d','main role: %d')
        if slug=='threads': edit('src/main.c','5, 0, K_NO_WAIT','5, 0, K_MSEC(100)')
        if slug=='devicetree':
            p=reference/'app.overlay';p.write_text(p.read_text()+'\n/ { td1: td-counter-second { compatible = "techdhaba,virtual-counter"; initial-value = <100>; status = "okay"; }; };\n')
            edit('src/main.c','    return value == 7 ? 0 : 1;','''    const struct device *second=DEVICE_DT_GET(DT_NODELABEL(td1));
    if (!device_is_ready(second)) { return 1; }
    int other;
    rc=td_counter_read(second,&other);
    printk("second counter=%d rc=%d\\n",other,rc);
    return value==7 && !rc && other==100 ? 0 : 1;''')
        if slug=='timing': edit('src/main.c','k_busy_wait(1000)','k_busy_wait(20000)')
        if slug=='interrupts':
            edit('src/main.c','#define WORKER_MS 0','#define WORKER_MS 100')
            edit('src/main.c','sizeof(struct event), 8, 4','sizeof(struct event), 2, 4')
        if slug=='workqueues': edit('src/main.c','K_MSEC(100)','K_MSEC(20)')
        if slug=='mutexes':
            edit('src/main.c','static int counter;','static int counter;\nstatic int mirrored_counter;')
            edit('src/main.c','counter++;','counter++;\n        mirrored_counter++;')
            edit('src/main.c','    return 0;','    printk("mirrored=%d\\n", mirrored_counter);\n    return 0;')
        if slug=='message-queues': edit('src/main.c','#define WORKER_MS 100','#define WORKER_MS 200')
        if slug=='fifo-lifo': edit('src/main.c','printk("consume seq=%u\\n", p->seq);','__ASSERT(p->seq==(uint32_t)i,"sequence mismatch");\n        printk("consume seq=%u\\n", p->seq);')
        if slug=='semaphores':
            edit('src/main.c','K_SEM_DEFINE(ready, 0, 1);','K_SEM_DEFINE(ready, 0, 1);\nstatic atomic_t attempts;')
            edit('src/main.c','    k_sem_give(&ready);','    atomic_inc(&attempts);\n    k_sem_give(&ready);')
            edit('src/main.c','printk("Worker handles notification %d\\n", i + 1);','printk("Worker handles notification %d\\n", i + 1);\n        k_msleep(600);')
            edit('src/main.c','    return 0;','    printk("attempts=%ld consumed=6\\n",(long)atomic_get(&attempts));\n    return 0;')
        if slug=='gpio':
            edit('src/main.c','static int stable_state;','static unsigned accepted_presses;\nstatic int stable_state;')
            edit('src/main.c','printk("Accepted logical state=%d generation=%u\\n", state, before);','if (state) { accepted_presses++; }\n        printk("state=%d raw_edges=%u accepted_presses=%u\\n",state,before,accepted_presses);')
        if slug=='uart-poll-irq':
            edit('src/main.c','static atomic_t dropped;','static atomic_t dropped;\nstatic atomic_t received;\nstatic unsigned processed; /* Worker-owned. Inspect with a debugger. */')
            edit('src/main.c','for (int i = 0; i < n; ++i) {','for (int i = 0; i < n; ++i) {\n                atomic_inc(&received);')
            edit('src/main.c','            uart_poll_out(uart, byte);','            processed++;\n            uart_poll_out(uart, byte);')
        if slug=='uart-async-dma': edit('src/main.c','            printk("RX copied %u bytes:", c.len);','            k_msleep(200); /* Deliberate slow consumer for overload evidence. */\n            printk("RX copied %u bytes:", c.len);')
        if slug=='custom-gpio':
            edit('src/main.c','static const struct gpio_dt_spec button =','static const struct gpio_dt_spec second_led = GPIO_DT_SPEC_GET(DT_ALIAS(led1), gpios);\nstatic const struct gpio_dt_spec button =')
            edit('src/main.c','    int candidate = 0;','    td_gpio_error=gpio_pin_configure_dt(&second_led,GPIO_OUTPUT_INACTIVE);\n    if (td_gpio_error) { return 0; }\n    int candidate = 0;')
            edit('src/main.c','            td_gpio_error = gpio_pin_set_dt(&led, stable);','            td_gpio_error = gpio_pin_set_dt(&led, stable);\n            if (!td_gpio_error) { td_gpio_error=gpio_pin_set_dt(&second_led,stable); }')
        if slug=='atomics-ringbuffers':
            edit('src/main.c','''    for (size_t i = 0; i < sizeof(frame); i++) {
        uint32_t n = ring_buf_put(&rx, &frame[i], 1);
        if (n != 1) {''','''    for (size_t i=0;i<sizeof(frame);) {
        uint32_t chunk=MIN((size_t)(i%2+1),sizeof(frame)-i);
        uint32_t n=ring_buf_put(&rx,&frame[i],chunk);
        if (n != chunk) {''')
            edit('src/main.c','        k_sem_give(&available);','        i+=n;\n        k_sem_give(&available);')
        if slug=='storage':
            edit('src/main.c','static int32_t threshold=30000;','static int32_t threshold=30000;\nstatic int32_t interval_ms=100;')
            edit('src/main.c','    if (strcmp(name,"threshold")!=0) { return -ENOENT; }','''    if (!strcmp(name,"interval_ms")) {
        if (len!=sizeof(interval_ms)) { return -EINVAL; }
        int32_t value;
        int n=read_cb(arg,&value,sizeof(value));
        if (n!=sizeof(value)) { return n<0 ? n : -EINVAL; }
        if (value<10 || value>5000) { return -EINVAL; }
        interval_ms=value;
        return 0;
    }
    if (strcmp(name,"threshold")!=0) { return -ENOENT; }''')
            edit('src/main.c','    return 0;\n}', '''    return 0;
}''')
            text=main.read_text();idx=text.rfind('    return 0;')
            text=text[:idx]+'''    int32_t desired_interval=250;
    printk("loaded_interval_ms=%d\\n",(int)interval_ms);
    if (interval_ms!=desired_interval) {
        rc=settings_save_one("td/interval_ms",&desired_interval,sizeof(desired_interval));
        if (rc) { return rc; }
        interval_ms=desired_interval;
    }
'''+text[idx:];main.write_text(text)
        if slug=='power-production':
            edit('src/main.c','#include "td_reg.h"','#include "td_reg.h"\n#include "td_reg_emul.h"\n#include <zephyr/drivers/emul.h>\n#include <errno.h>')
            edit('src/main.c','        uint8_t v;','        if (i==1) { td_emul_fail_next(EMUL_DT_GET(DT_NODELABEL(td_reg0)),-EIO); }\n        uint8_t v;')
        if slug=='spi': edit('src/main.c','tx[64], rx[64]','tx[96], rx[96]')
        if slug=='networking': edit('src/main.c','"TechDhaba"','"TechDhaba TCP payload longer than thirty-two bytes to require multiple server reads"')
        if slug=='modules':
            p=reference/'module/Kconfig';p.write_text(p.read_text()+'\nconfig TD_POLICY_THRESHOLD\n    int "Alarm threshold in milli-Celsius"\n    range 0 100000\n    default 30000\n')
            edit('src/main.c','td_alarm_high(31000,30000)','td_alarm_high(31000,CONFIG_TD_POLICY_THRESHOLD)')
        if slug=='zbus':
            edit('src/main.c','ZBUS_LISTENER_DEFINE(status_listener, observer);','''ZBUS_LISTENER_DEFINE(status_listener, observer);
static unsigned publications;
static void count_publication(const struct zbus_channel *chan) { ARG_UNUSED(chan); printk("publications=%u\\n",++publications); }
ZBUS_LISTENER_DEFINE(count_listener,count_publication);''')
            edit('src/main.c','ZBUS_OBSERVERS(status_listener)','ZBUS_OBSERVERS(status_listener,count_listener)')
        if slug=='events-polling':
            main.write_text('''/* SPDX-License-Identifier: Apache-2.0 */
#include <zephyr/kernel.h>
K_SEM_DEFINE(data,0,1);
K_SEM_DEFINE(stop,0,1);
int main(void) {
 struct k_poll_event events[2]={
  K_POLL_EVENT_INITIALIZER(K_POLL_TYPE_SEM_AVAILABLE,K_POLL_MODE_NOTIFY_ONLY,&data),
  K_POLL_EVENT_INITIALIZER(K_POLL_TYPE_SEM_AVAILABLE,K_POLL_MODE_NOTIFY_ONLY,&stop)};
 k_sem_give(&stop);
 int rc=k_poll(events,2,K_MSEC(100));
 if (rc) { return rc; }
 if (events[1].state==K_POLL_STATE_SEM_AVAILABLE) { rc=k_sem_take(&stop,K_NO_WAIT); printk("stop received rc=%d\\n",rc); }
 return rc;
}
''')
        if slug=='debugging':
            p=reference/'prj.conf'; p.write_text(p.read_text()+'\nCONFIG_TD_INJECT_FATAL=y\n')
    if n==3 and slug=='capstone':
        edit('src/main.c','sizeof(struct reading),4,4','sizeof(struct reading),2,4')
        edit('src/main.c','NULL,5,0,0','NULL,10,0,0')
        edit('src/main.c','.valid=i!=3','.valid=i!=0')
        edit('src/main.c','        k_msleep(30);','')
    # Persist exact source deltas for learner review, rather than a fabricated patch.
    patches=[]
    paths=set(p.relative_to(starter) for p in starter.rglob('*') if p.is_file()) | set(p.relative_to(reference) for p in reference.rglob('*') if p.is_file())
    for rel in sorted(paths):
        if rel.name in {'README.md','ORIGIN.md'}: continue
        a=starter/rel; b=reference/rel
        try:
            before=a.read_text().splitlines(True) if a.exists() else []
            after=b.read_text().splitlines(True) if b.exists() else []
        except UnicodeDecodeError: continue
        if before!=after: patches.extend(difflib.unified_diff(before,after,fromfile='a/'+str(rel),tofile='b/'+str(rel)))
    sol.mkdir(parents=True,exist_ok=True)
    if patches: (sol/'solution.patch').write_text(''.join(patches))
