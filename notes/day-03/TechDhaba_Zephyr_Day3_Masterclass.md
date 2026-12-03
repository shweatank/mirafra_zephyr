# TechDhaba Zephyr RTOS — Day 3 Masterclass

## Kernel, Multithreading, Scheduling, and Workqueues

**Presenter:** Prashant Soni  
**Audience:** Embedded C engineers, Linux driver developers, and engineers moving from bare metal to Zephyr  
**Duration:** Six hours of teaching and practical work, excluding breaks  
**Alignment:** Day 3 of `Zephyr Training TOC_17_11_26.docx`; continuation of `TechDhaba_Zephyr_Day2_Masterclass.md`  
**Reference version:** Zephyr 4.2.0 APIs, with broadly applicable Zephyr 4.x concepts  
**Lab platform:** A supported single-core board with console output, or `qemu_cortex_m3` in an existing Zephyr installation  
**Validation:** Code, configuration, and API usage were reviewed. These projects were not compiled, simulated, or flashed in this session because the authoring environment has no Zephyr workspace, west, CMake, SDK, or QEMU. Expected output below describes intended behavior, not recorded execution.

The original TOC puts semaphores, mutexes, IPC, and memory allocators on Day 4. Today uses only a small mutex/semaphore example to explain priority inheritance and a scalar atomic value for one shared variable. Full synchronization design remains Day 4. GPIO interrupts, timers, and real sensor drivers remain later topics.

---

## Contents

1. Learning outcomes and six-hour schedule
2. Bridge from Day 2: configuration becomes running threads
3. Kernel responsibilities and execution contexts
4. Why threads do not all start from main
5. Thread anatomy, lifecycle, and context switching
6. Static definitions versus runtime thread creation
7. Priority numbers, cooperative threads, and preemptive threads
8. Sleep, yield, busy waiting, and time slicing
9. Scheduling timelines and common misconceptions
10. Priority inversion and inheritance
11. Periodic activity, jitter, and deadlines
12. System and custom workqueues
13. Delayable work: schedule, reschedule, and cancellation
14. Object lifetime, shared state, and workqueue deadlocks
15. Build and run instructions
16. Lab 1: static and runtime-created threads
17. Lab 2: six scheduling experiments
18. Lab 3: system workqueue delays and custom queue isolation
19. Lab 4: schedule versus reschedule
20. Lab 5: controlled priority inheritance preview
21. Lab 6: synthetic sensor monitoring mini-project
22. Debugging and stack analysis
23. Exercises, assessment, and instructor answers
24. CMake supplement: PRIVATE, PUBLIC, and INTERFACE
25. Design worksheet and Day 4 handoff
26. Official references

## 1. Learning outcomes and six-hour schedule

By the end of Day 3, a learner should be able to create threads, explain which ready thread runs, predict the effect of sleep/yield/time slicing, and choose between a dedicated thread and a workqueue. The learner should also be able to demonstrate how a slow work handler delays unrelated items on its queue, explain a delayable work deadline, and diagnose an apparent missing thread without immediately changing priorities.

| Session | Focus | Minutes | Practical evidence |
|---|---|---:|---|
| 1 | Kernel contexts, main, thread anatomy | 30 | Identify current context and explain main |
| 2 | Static/runtime threads, stacks, lifecycle | 60 | Lab 1 and thread joins |
| 3 | Priorities, preemption, cooperative execution | 55 | Lab 2 cases 0, 1, 2, and 5 |
| 4 | Time slicing and priority inheritance | 30 | Lab 2 cases 3/4; Lab 5 instructor demo |
| 5 | System/custom workqueues and blocking | 70 | Lab 3 comparison |
| 6 | Delayable work and mini-project | 70 | Labs 4 and 6 |
| 7 | Debugging, stack analysis, assessment | 45 | Capture evidence and answer scenarios |
| **Total** | **Teaching and practical work** | **360** | |

The CMake supplement answers the follow-up build-system question. It can be pre-reading or an additional session; it is not hidden inside the six-hour allocation. Lab 5 can remain an instructor demonstration when learners have not yet studied mutexes.

**Before class:** Confirm the Day 2 application builds and its console works. Record the exact Zephyr revision and board target. Keep those versions for this class; changing the SDK or upgrading the workspace is a separate activity.

## 2. Bridge from Day 2: configuration becomes running threads

Day 2 described how CMake selects sources, Kconfig resolves software features, and Devicetree describes hardware. Day 3 asks what the resulting program does after the kernel starts.

| Day 2 input | Day 3 consequence |
|---|---|
| `target_sources(app PRIVATE src/main.c)` | Compile the file containing application thread entries and work handlers |
| `CONFIG_MAIN_THREAD_PRIORITY=0` | Set the main thread's scheduling priority |
| `CONFIG_MAIN_STACK_SIZE=2048` | Reserve the requested main stack capacity, with architecture-specific overhead/alignment |
| `CONFIG_SYSTEM_WORKQUEUE_PRIORITY=5` | Choose the priority of the system workqueue thread |
| `CONFIG_TIMESLICING=y` | Enable the configured equal-priority slicing behavior |
| Board timer and console configuration | Supply kernel timing and a way to observe behavior |

These labs deliberately use console output and synthetic data. You can study scheduling before adding GPIO or I2C failures. Later, replace the synthetic input with the Day 2 configured device.

## 3. Kernel responsibilities and execution contexts

The kernel maintains runnable threads, blocked threads, timeouts, and kernel objects. The scheduler selects execution according to the configured policy. The architecture code saves and restores enough CPU context for a thread to continue where it stopped.

Think of a sensor application with acquisition, processing, and reporting. Threads express independently scheduled activities. Hardware interrupts signal events. Work handlers perform deferred tasks in a queue-owned thread. These contexts have different rules.

| Context | What runs here? | Can it perform a blocking thread wait? | What should remain bounded? |
|---|---|---|---|
| Application thread | `main()` or a thread entry function | Yes, subject to API rules | CPU work and critical sections |
| Workqueue thread | A submitted work handler | Thread APIs are available, but waiting holds up the queue | Each handler's total duration |
| Normal ISR | Interrupt callback | No blocking wait | Interrupt processing time |
| Idle thread | Kernel idle processing | Application code should not treat this as a general worker | Idle hooks and power handling |

**A work handler is thread context.** The producer might be an ISR, but submitting work does not execute its handler inside that ISR. The workqueue's thread invokes it later.

In contrast, a thread entry called directly as an ordinary C function runs on the caller's stack. The function's name does not establish a new execution context.

```c
/* This is just a normal function call on the current thread. */
sensor_entry(NULL, NULL, NULL);

/* This asks the kernel to create a separately scheduled thread. */
k_thread_create(&sensor_thread, sensor_stack,
                K_THREAD_STACK_SIZEOF(sensor_stack), sensor_entry,
                NULL, NULL, NULL, 2, 0, K_NO_WAIT);
```

## 4. Why threads do not all start from main

Zephyr starts its main thread as part of kernel initialization, and the main thread eventually calls application `main()`. Static thread definitions are described separately in the firmware. The kernel initializes those descriptions and makes eligible threads runnable according to their configured start delay.

`main()` therefore does not need to call every entry function. After initialization, the scheduler calls into each thread's prepared execution context when that thread becomes eligible to run.

```c
K_THREAD_DEFINE(sensor_tid, 2048, sensor_entry,
                NULL, NULL, NULL, 2, 0, 0);
```

This definition supplies storage and startup information. It is not an instruction in the body of `main()`. In the Zephyr 4.2 macro, the last argument is an integer delay in milliseconds: `0` means no startup delay. Do not mechanically replace it with the `k_timeout_t` arguments used by `k_thread_create()`.

Important consequences:

- A static worker can run without a direct C call from main.
- Source-file order does not define execution order.
- A zero startup delay means eligible without that delay, not guaranteed to run first.
- Main has its own priority and can delay lower-priority workers while it remains ready.
- Returning from main ends the main thread; it does not terminate all other threads.
- Application startup state must be ready before a worker uses it. Use controlled start or synchronization when order matters.

Do not use a high-priority static thread to replace formal device initialization. The initialization framework and application scheduling solve different problems.

## 5. Thread anatomy, lifecycle, and context switching

A thread needs an entry function, stack, control structure, priority, options, and initial scheduling state. An entry receives three `void *` parameters and normally returns `void`.

```c
static void sensor_entry(void *p1, void *p2, void *p3)
{
    /* Convert parameters only to the types that the creator supplied. */
    const struct sensor_config *cfg = p1;
    ARG_UNUSED(p2);
    ARG_UNUSED(p3);
    /* cfg must remain valid throughout its use by this thread. */
}
```

| Component | Example | Purpose |
|---|---|---|
| Control structure | `struct k_thread` | Kernel bookkeeping for the thread |
| Stack | `K_THREAD_STACK_DEFINE(...)` | Calls, local variables, and saved context |
| Entry | `sensor_entry` | First application function for the new thread |
| Identity | `k_tid_t` | Reference used by thread APIs |
| Base priority | `2` | Normal scheduling rank |
| Parameters | `p1`, `p2`, `p3` | Entry arguments whose lifetime must be managed |

### 5.1 A teaching lifecycle

```mermaid
stateDiagram-v2
    direction TB
    [*] --> Inactive: Create without starting
    Inactive --> Ready: Start or startup delay expires
    Ready --> Running: Scheduler selects
    Running --> Ready: Preempt or yield
    Running --> Waiting: Sleep or block
    Waiting --> Ready: Event or timeout
    Running --> Terminated: Return or abort
    Terminated --> [*]
```

This is a conceptual view, not a literal list of mutually exclusive internal flags. Suspension can coexist with waiting: a suspended thread remains unschedulable even after a separate wait timeout expires, until it is resumed. Interrupt execution also temporarily replaces thread execution without making the interrupted thread conceptually wait for an application event.

### 5.2 What a context switch preserves

Suppose thread A is midway through a function when a higher-priority ready thread B takes over. A's registers and stack context are preserved. B resumes its own execution. When A runs again, it continues its computation; its entry function does not automatically restart.

On Cortex-M, exception machinery and architecture context-switch code cooperate to achieve this. The precise saved register set depends on architecture, floating-point use, and configuration. Avoid teaching one universal register-save sequence for every Zephyr target.

### 5.3 Returning, joining, suspending, and aborting

| Operation | Meaning | Suitable use |
|---|---|---|
| Return from entry | This thread finishes naturally | Finite worker job |
| `k_thread_join(tid, timeout)` | Caller waits for target termination | Confirm completion before reusing resources |
| `k_thread_suspend(tid)` | Prevent target scheduling | Explicit control with a matching resume |
| `k_thread_resume(tid)` | Remove suspension | Resume a suspended activity |
| `k_thread_abort(tid)` | Force target termination | Exceptional control with explicit resource cleanup planning |

Aborting a thread does not magically undo its writes or release every application resource it owns. Prefer an agreed shutdown protocol and join for ordinary cleanup. A flag requesting stop must itself have valid synchronization; `volatile` does not provide that protocol.

## 6. Static definitions versus runtime thread creation

There are two separate questions: **When is the thread created?** and **Where does its storage come from?** Runtime creation does not imply heap allocation.

| Approach | Creation | Storage | Typical use |
|---|---|---|---|
| `K_THREAD_DEFINE` | Described statically and initialized at startup | Reserved statically | Fixed application activities |
| `k_thread_create` with stack/control object globals | At an application-selected time | Reserved statically | Start after devices/configuration are ready |
| Runtime create with supported dynamic storage APIs | At runtime | Allocated according to the selected API/configuration | Variable activity count, with explicit failure/lifetime handling |

The core labs use the first two approaches. They need no heap.

### 6.1 A static definition

```c
K_THREAD_DEFINE(worker_tid, 2048, worker_entry,
                NULL, NULL, NULL, 3, 0, 0);
```

Read it as: reserve the thread and stack, use `worker_entry`, pass three null arguments, select priority 3, use no extra options, and request no startup delay.

### 6.2 Runtime creation using permanent storage

```c
K_THREAD_STACK_DEFINE(worker_stack, 2048);
static struct k_thread worker_thread;

k_tid_t tid = k_thread_create(&worker_thread, worker_stack,
    K_THREAD_STACK_SIZEOF(worker_stack), worker_entry,
    NULL, NULL, NULL, 3, 0, K_FOREVER);

/* Initialize application-owned state before making the worker ready. */
k_thread_start(tid);
```

Use the stack definition/access macros. A plain `char stack[2048]` does not establish the architecture's stack alignment, metadata, or protection requirements. Pass the documented usable size macro rather than guessing from `sizeof(stack)`.

Keep the `struct k_thread`, stack, and referenced parameters valid until the thread has completed and the necessary synchronization confirms it. A pointer to a creator's local configuration becomes invalid if the creator returns while the worker still uses it.

### 6.3 When can the created thread run?

With `K_NO_WAIT`, a newly ready higher-priority thread can run before `k_thread_create()` returns to its caller. Initialize shared state first, or create the thread inactive and start it afterward. Naming a new running thread later is useful for diagnostics but is not an initialization barrier.

## 7. Priority numbers, cooperative threads, and preemptive threads

For ordinary Zephyr thread priorities, a smaller numeric value means higher priority. The available ranges come from `CONFIG_NUM_COOP_PRIORITIES` and `CONFIG_NUM_PREEMPT_PRIORITIES`.

| Example priority | Class | Relative scheduling meaning |
|---:|---|---|
| -3 | Cooperative | Higher than -2 and -1 |
| -2 | Cooperative | Higher than -1 |
| -1 | Cooperative | Higher than ordinary preemptive priorities |
| 0 | Preemptive | Higher than 1, 2, 3, and so on |
| 2 | Preemptive | Higher than 5 |
| 5 | Preemptive | Lower than 2 |

These examples require the configured ranges to include the values. Special MetaIRQ configurations add behavior beyond this ordinary model; the class labs do not enable or use them.

### 7.1 Preemptive thread

If a higher-priority thread becomes ready while an ordinary preemptive thread is executing, the scheduler can switch to that higher-priority thread at a scheduling opportunity. The preempted thread later continues from its saved context.

Example: acquisition at priority 2 sleeps; reporting at priority 5 runs. Acquisition's sleep expires, so acquisition can preempt reporting. Reporting's entry does not restart when reporting resumes.

### 7.2 Cooperative thread

A running ordinary cooperative thread retains the CPU until it voluntarily yields, blocks, sleeps, or finishes. A different ordinary thread becoming ready does not by itself force it off the CPU, even if the ready thread has a higher priority.

This can surprise engineers who assume that priority always permits immediate thread preemption. A cooperative thread at -1 can delay a ready cooperative thread at -2 until it reaches a suitable scheduling point.

Normal hardware interrupts can still interrupt cooperative execution. Cooperative scheduling is not equivalent to disabling interrupts. Special MetaIRQ threads and architecture-specific exceptional behavior are outside this lab's assumptions.

### 7.3 Scheduler lock

`k_sched_lock()` temporarily prevents ordinary thread preemption of the calling thread. It does not generally disable interrupts. On SMP it also does not stop another CPU from accessing shared memory.

Keep lock regions short and balanced with `k_sched_unlock()`. Do not use this as a replacement for a mutex, atomic operation, or spinlock chosen for the actual sharing relationship. The relevant synchronization tools are covered on Day 4.

## 8. Sleep, yield, busy waiting, and time slicing

| API or mechanism | Does the caller become unready? | Does it let a lower-priority ready thread run? | Practical meaning |
|---|---|---|---|
| `k_sleep(K_MSEC(100))` | Yes, during its sleep | It may, if no higher-priority ready thread wins | Wait without occupying the CPU |
| `k_msleep(100)` | Yes | Same scheduling idea | Millisecond convenience wrapper |
| `k_yield()` | No | No, merely yielding does not select a lower-priority thread | Offer CPU to ready threads of equal/higher priority |
| `k_busy_wait(100)` | No | No voluntary release; ordinary preemption rules still apply | Busy wait for approximately 100 microseconds |
| Time slicing | Keeps competing threads ready | Does not make different priority levels fair | Rotate eligible equal-priority preemptive threads |

### 8.1 Sleep expires into readiness

`k_msleep(10)` suspends the current thread for the requested sleep interval. After the timeout, the thread becomes eligible to run. An eligible thread can still wait behind higher-priority activity. Tick resolution, interrupt load, and scheduling affect the observed interval.

Do not describe this as “the function runs again exactly 10 ms later.” It is a timeout request, not a reserved execution slot.

### 8.2 Yield does not lower priority

Consider A at priority 2 and B at priority 5. A runs this loop:

```c
while (1) {
    do_some_cpu_work();
    k_yield();
}
```

A stays ready and outranks B. If there is no other ready thread of equal or higher priority to select, A continues. B can starve indefinitely. Replacing a missing wait with yield is therefore often an ineffective fix.

Make A wait for a real input/event when there is no useful work, or sleep for an intentional interval when polling is the chosen design.

### 8.3 Busy waiting

`k_busy_wait()` deliberately occupies the calling execution context for a short delay. It may be appropriate for specific hardware timing requirements. A long busy wait in a cooperative thread is particularly disruptive because ordinary threads cannot preempt it.

The unit is microseconds. `k_msleep(100)` asks for 100 milliseconds; `k_busy_wait(100)` asks for approximately 100 microseconds. The two calls also have fundamentally different scheduling behavior.

### 8.4 Time slicing configuration

```ini
CONFIG_TIMESLICING=y
CONFIG_TIMESLICE_SIZE=10
CONFIG_TIMESLICE_PRIORITY=0
```

In this lab, the slice is configured to 10 ms. The priority threshold determines which preemptive priorities participate: priorities higher than the threshold are exempt. With the threshold at 0, the ordinary preemptive workers in our lab are eligible.

Two CPU-bound workers at priority 3 can now alternate without explicit yields. A priority-2 worker still outranks a priority-5 worker; slicing does not guarantee priority 5 a percentage of the CPU. Slicing also does not force a running ordinary cooperative thread to rotate.

Treat the slice as a limit/opportunity in the configured scheduling system, not a promise that every worker obtains an identical measured CPU budget. Interrupts, blocking, scheduler transitions, and higher-priority work change actual execution.

## 9. Scheduling timelines and common misconceptions

Use the following simplified timeline before running the experiments. Assume one CPU, ordinary preemptive threads, no relevant interrupts other than the clock, and no scheduler lock. The figures are hypothetical.

| Time | A: priority 2 | B: priority 5 | CPU owner and reason |
|---|---|---|---|
| 0 ms | Ready | Ready | A, because A outranks B |
| 2 ms | Calls sleep for 10 ms | Ready | B can run while A is unready |
| About 12 ms | Becomes ready | Running | A can preempt B |
| 14 ms | Finishes | Ready | B resumes its saved computation |

Change A's sleep at 2 ms to yield. A stays ready and still outranks B, so the table no longer predicts that B runs at 2 ms.

Change A to a cooperative thread and arrange a higher-priority thread to become ready during A's CPU-bound interval. That ready thread waits until A relinquishes execution under the ordinary cooperative rules.

### 9.1 “Thread B is called, but its scheduled time is too short”

This diagnosis mixes function calls with scheduling. First establish what happened:

1. Was B created and started?
2. Is B ready, sleeping, blocked, suspended, or terminated?
3. Is a higher-priority thread continuously ready?
4. Is a cooperative thread holding the CPU?
5. Is B inside a work handler, waiting behind another handler?
6. Did B fault or exhaust its stack?
7. Is the console misleading because printing itself blocks or interleaves?

If B is preempted halfway through a function, it normally resumes from that point. The scheduler does not throw away the half-finished work at the end of a slice. A thread can miss a deadline without its computation being restarted.

### 9.2 Ready is different from running

A work submission can succeed and its handler can remain unexecuted. A sleep can expire and the thread can remain unscheduled. Both observations can be correct because readiness is a necessary condition for scheduling, not proof of immediate execution.

## 10. Priority inversion and inheritance

Suppose a low-priority thread L owns a mutex needed by high-priority H. H blocks waiting for the mutex. Medium-priority M is ready and can preempt L. H's progress now depends on L releasing the mutex, while M delays L.

| Thread | Base priority | Role |
|---|---:|---|
| H | 1 | Needs a resource held by L |
| M | 4 | Has independent CPU work |
| L | 8 | Owns the mutex H needs |

Zephyr mutex priority inheritance can temporarily boost the owner's effective priority when a higher-priority thread blocks on its mutex. In this example L can inherit priority 1, run ahead of M, and release the resource. Restoration follows the mutex implementation's rules when the dependency ends.

Inheritance does not shorten the resource operation itself. A thread boosted to a high priority can still be blocked on I/O. It does not solve deadlock, make an oversized critical section acceptable, or transfer priority through arbitrary workqueue dependencies. Multiple nested mutexes introduce additional restoration limitations; keep this initial demonstration to one shared mutex.

Lab 5 uses a semaphore to establish that L owns the resource before H starts. The semaphore is a setup signal, not the object providing inheritance. Full semaphore/mutex selection, ownership, recursive locks, and deadlock prevention belong to Day 4.

## 11. Periodic activity, jitter, and deadlines

An acquisition loop often looks like this:

```c
while (1) {
    sample_sensor();
    k_msleep(100);
}
```

The interval from one sample start to the next is approximately the sampling work plus the requested sleep plus scheduling delay. If sampling takes 8 ms, this is not a strict 100 ms sampling period.

For a periodic release design, track an absolute next-release time and define what to do on overrun. For example, use the following conceptual algorithm; it is intentionally pseudocode because the selected tick/absolute-time APIs and overrun policy should be chosen for the target:

```text
next_release = current_time
repeat:
    acquire_one_sample
    next_release = next_release + period
    if next_release is still in the future:
        wait_until next_release
    otherwise:
        count a missed release
        apply the chosen skip, catch-up, or fault policy
```

Do not subtract two unsigned timestamps and pass the wrapped result as a huge sleep when the deadline is already in the past.

| Term | Meaning in this class | Example |
|---|---|---|
| Execution time | CPU time consumed by the work | Computation needs 2 ms |
| Response time | Event/release to completion | Sample request to completed processing |
| Jitter | Variation in observed timing | Sample starts shift from cycle to cycle |
| Deadline | Latest acceptable completion | Alarm computation must finish within 10 ms |
| Queue wait | Time between submission and handler start | Earlier handlers hold the queue |

Choosing a high priority is only one part of meeting a deadline. Account for interrupt execution, nonpreemptible sections, resource waits, queue delays, and actual worst-case work.

## 12. System and custom workqueues

A workqueue contains a queue of work items and a thread that invokes their handlers. Items on a queue are processed serially. A handler does not get a private stack: it uses its queue's thread stack.

| Choice | Execution resources | Appropriate when |
|---|---|---|
| System workqueue | Shared queue thread and stack | Work is short and can tolerate the shared queue's behavior |
| Custom workqueue | Additional thread and stack owned by the queue | A subsystem needs a separate priority or isolation from other handlers |
| Dedicated application thread | Its own thread, stack, and control loop | Activity waits for inputs, has a long-lived state machine, or needs independent scheduling |

### 12.1 Minimal work example

```c
static void process_handler(struct k_work *work)
{
    ARG_UNUSED(work);
    /* Perform a short bounded operation in system-workqueue context. */
}

K_WORK_DEFINE(process_work, process_handler);

/* Called by an eligible producer after initialization. */
int ret = k_work_submit(&process_work);
if (ret < 0) {
    /* Handle a rejected submission according to the application policy. */
}
```

Submission is a request to the queue. It is not an ordinary synchronous call to `process_handler()`.

### 12.2 Custom queue

```c
static struct k_work_q app_queue;
K_THREAD_STACK_DEFINE(app_queue_stack, 2048);

k_work_queue_start(&app_queue, app_queue_stack,
    K_THREAD_STACK_SIZEOF(app_queue_stack), 5, NULL);

int ret = k_work_submit_to_queue(&app_queue, &process_work);
```

The queue object and its stack outlive all use. Start the queue before any producer can submit work. In these labs the static queue starts once and remains valid for the life of the program.

Starting a custom queue costs RAM for its stack and thread/queue state. Creating a new queue for every tiny event is rarely a useful design.

### 12.3 One handler holds up everything behind it

If handler A calls `k_msleep(350)`, the queue's worker thread sleeps. Unrelated application threads can run, but handler B behind A cannot start until A returns and the queue moves to B.

Moving A to a custom queue can separate their queue wait. It does not create more CPU capacity on a single-core target. A custom CPU-bound high-priority queue can still delay lower-priority threads through ordinary scheduling.

### 12.4 A work item is not an event counter

Submitting the same work item while it is already queued normally leaves that single queued instance in place. Six successful producer attempts do not imply six callbacks. If a handler is running, a submission can queue a further execution; this still does not store an arbitrary count of event records.

Typical submission returns in Zephyr 4.2 are:

| Return | Meaning for ordinary submission |
|---:|---|
| 0 | Already submitted/queued |
| 1 | Newly queued |
| 2 | Running item queued for another execution on its current queue |
| Negative | Submission failed; inspect the API-specific error |

If every sample must be retained, store sample records in an appropriate data queue/buffer and use work as a wake-up mechanism. Choose and implement that IPC on Day 4. If the requirement is only to process the latest state, a coalescing work notification can be suitable.

### 12.5 Passing context to handlers

```c
struct channel_context {
    struct k_work work;
    int channel_id; /* Immutable after initialization in this example. */
};

static void channel_handler(struct k_work *work)
{
    struct channel_context *ctx =
        CONTAINER_OF(work, struct channel_context, work);
    /* Read ctx->channel_id; do not assume one global channel. */
}
```

Initialize the containing object before submitting its member. Keep it alive until all relevant processing completes. This technique supplies context; it does not synchronize mutable payload fields.

## 13. Delayable work: schedule, reschedule, and cancellation

`struct k_work_delayable` adds timeout scheduling around an underlying work item. After the requested delay expires, the item is submitted to its chosen queue. The handler still waits for that queue's worker thread.

There are therefore at least two delays to consider: the timeout before submission and the queue/scheduler delay before execution. Delayable work does not guarantee that the handler starts at the timeout instant.

### 13.1 Schedule versus reschedule

```c
k_work_schedule(&report_work, K_MSEC(200));
k_work_reschedule(&report_work, K_MSEC(200));
```

| API | Typical intent | Existing scheduled timeout |
|---|---|---|
| `k_work_schedule` | Start a timeout if there is no pending schedule/submission | Retain it |
| `k_work_reschedule` | Set/reset a delayed submission relative to the new request | Change it |
| `k_work_schedule_for_queue` | Schedule on a chosen queue | Same scheduling idea |
| `k_work_reschedule_for_queue` | Reset schedule on a chosen queue | Same rescheduling idea |

**Important boundary:** Rescheduling does not remove an execution that has already been submitted to a queue, and does not stop a running handler. “Reschedule postpones the old job” is only a safe simplified explanation while discussing an outstanding timeout that has not yet become queued work. A new timeout can coexist with already queued/running work.

### 13.2 Quiet-period example

Assume events at 0, 50, 100, and 150 ms, with a 200 ms delay. Each call occurs while the relevant original timeout remains outstanding.

| Event time | Repeated schedule | Repeated reschedule |
|---:|---|---|
| 0 ms | Timeout targets about 200 ms | Timeout targets about 200 ms |
| 50 ms | Retains about 200 ms | Changes to about 250 ms |
| 100 ms | Retains about 200 ms | Changes to about 300 ms |
| 150 ms | Retains about 200 ms | Changes to about 350 ms |

Handler execution may happen later than these target submission times. A real button debouncer must also address edge races, verify the stable input state, and define what happens if a new edge arrives while handling an earlier timeout. Lab 4 demonstrates the timing primitive with synthetic events; it is not a complete hardware debouncer.

### 13.3 Periodic self-rescheduling

A handler can schedule itself again. If it requests another 100 ms after finishing, the elapsed start-to-start interval includes handler time and queue delay. This is useful for background polling with flexible timing; it is not automatically a strict periodic release mechanism.

### 13.4 Cancellation and completion

| Operation | What it is useful for | Key limit |
|---|---|---|
| Asynchronous cancel | Request removal of scheduled/queued work | A handler may already be running |
| Synchronous cancel | Cancel and wait for relevant in-progress handling to finish | Caller must be in a permitted thread context |
| Flush | Establish completion of the relevant submitted work | It is not cancellation |
| Flush delayable | Force the scheduled item toward execution and wait as documented | It can change timing; it is not a passive observation |

```c
static struct k_work_sync cancel_sync;

/* First stop producers that could submit this object again. */
bool was_pending =
    k_work_cancel_delayable_sync(&report_work, &cancel_sync);
```

Do not synchronously wait from a handler for work that requires the same queue's thread to execute. Do not reuse a synchronization object concurrently for unrelated operations. A successful cancellation does not prevent a different producer from submitting new work later; lifetime cleanup requires control of the producers too.

`k_work_is_pending()` is a snapshot. “If not pending, then free/reinitialize” is racy when another context can submit the object after the check. Use an ownership/shutdown protocol and the appropriate completion API.

## 14. Object lifetime, shared state, and workqueue deadlocks

### 14.1 Lifetime failure

```c
/* Incorrect when the handler can execute after this function returns. */
void submit_bad(void)
{
    struct channel_context temporary;
    k_work_init(&temporary.work, channel_handler);
    k_work_submit(&temporary.work);
}
```

The queue retains a pointer to `temporary.work`; it does not copy the enclosing object. After return, the stack storage can be reused, so the handler can access invalid data.

Use static storage, a containing long-lived owner, or an allocated object whose ownership is explicitly transferred and released after completion. Do not reinitialize a busy work item.

### 14.2 Shared values

Two threads can access the same global memory in a normal supervisor application. Sharing an address does not establish safe concurrent access. A plain increment has a read/modify/write sequence that can lose updates.

Lab 6 uses an `atomic_t` for one scalar temperature value. An atomic scalar read supplies a single current value. It does not create a coherent snapshot of a separate timestamp, status field, and temperature together. Use a suitable synchronization or message-passing design for those multi-field records.

### 14.3 Same-queue dependency deadlock

Handler A runs on queue Q, submits B to Q, and waits for B to finish. B waits for Q's worker thread, which is still inside A. Nothing makes progress.

Possible redesigns include returning from A and continuing processing in a later handler, using a dedicated state-machine thread, or using a genuinely independent execution context with a carefully reviewed dependency. Merely increasing Q's priority does not break the cycle.

### 14.4 Queue dependencies and priority inversion

An urgent thread can wait for a low-priority queue while unrelated medium-priority CPU work runs. Do not assume mutex inheritance automatically raises the queue's priority through this application dependency. Avoid such dependencies on urgent paths, or explicitly design the queue/thread priorities and response-time budget.

## 15. Build and run instructions

The accompanying ZIP contains seven independent applications. Each includes `CMakeLists.txt`, `prj.conf`, and source. The scheduling and isolation labs also include their custom `Kconfig` definitions and optional fragments.

From inside one selected application directory in an active Zephyr workspace:

```bash
# Simulator example, if this board and its runner are installed.
west build -p always -b qemu_cortex_m3 .
west build -t run
```

For a physical board:

```bash
# YOUR_BOARD is a placeholder: use your exact working Day 2 board target.
west build -p always -b YOUR_BOARD .
west flash
```

Use a serial monitor connected to the board's configured console. The kernel labs do not require an LED alias or a sensor. `west build -t run` requires a simulator runner; it is not the general command for flashing hardware.

Inspect configuration after building:

```bash
rg 'CONFIG_MAIN_THREAD_PRIORITY|CONFIG_SYSTEM_WORKQUEUE_PRIORITY|CONFIG_TIMESLIC' \
  build/zephyr/.config
```

The sequence experiments assume one active CPU. SMP execution can make multiple threads run simultaneously, changing the observations. The selected default priorities intentionally make main a high-priority controller; they are experimental settings, not a production priority prescription.

### Common CMakeLists.txt for labs 1–6

```cmake
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_day3)
target_sources(app PRIVATE src/main.c)
```

### Common prj.conf baseline

```ini
CONFIG_PRINTK=y
CONFIG_CONSOLE=y
CONFIG_THREAD_NAME=y
CONFIG_MAIN_THREAD_PRIORITY=0
CONFIG_MAIN_STACK_SIZE=2048
CONFIG_SYSTEM_WORKQUEUE_STACK_SIZE=2048
CONFIG_SYSTEM_WORKQUEUE_PRIORITY=5
CONFIG_NUM_COOP_PRIORITIES=4
CONFIG_NUM_PREEMPT_PRIORITIES=16
CONFIG_ASSERT=y
CONFIG_TIMESLICING=n
```

The two custom Kconfig labs add their application-specific assignments. Keep these files together as supplied. An unknown-symbol error usually means the associated `Kconfig` file was omitted or the project was built from the wrong directory.

## 16. Lab 1: static and runtime-created threads

**Directory:** `01_static_runtime_threads`  
**Objective:** Explain why one worker starts without a call from main, create another worker at runtime without allocating a heap stack, and wait for both to terminate.

### src/main.c

```c
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/util.h>

/* Runtime creation can use permanent storage: no heap is needed here. */
K_THREAD_STACK_DEFINE(runtime_stack, 2048);
static struct k_thread runtime_thread;
static const char runtime_label[] = "runtime";

static void worker(void *p1, void *p2, void *p3)
{
    const char *label = p1;
    ARG_UNUSED(p2);
    ARG_UNUSED(p3);

    for (int i = 0; i < 5; ++i) {
        printk("%u ms: %s iteration=%d priority=%d\n",
               k_uptime_get_32(), label, i,
               k_thread_priority_get(k_current_get()));
        /* Sleep this thread; the scheduler can run other ready threads. */
        k_msleep(200);
    }
    /* Returning ends this worker, without ending the other threads. */
}

/* In this Zephyr 4.2 macro, the last argument is an integer delay in ms. */
K_THREAD_DEFINE(static_worker, 2048, worker,
                "static", NULL, NULL, 4, 0, 0);

int main(void)
{
    printk("main runs in its own kernel thread\n");
    /* K_FOREVER creates an initially inactive thread. */
    k_tid_t tid = k_thread_create(&runtime_thread, runtime_stack,
        K_THREAD_STACK_SIZEOF(runtime_stack), worker,
        (void *)runtime_label, NULL, NULL, 3, 0, K_FOREVER);
    (void)k_thread_name_set(tid, "td_runtime");
    k_thread_start(tid);

    /* These joins block main until the workers actually terminate. */
    int a = k_thread_join(tid, K_SECONDS(5));
    int b = k_thread_join(static_worker, K_SECONDS(5));
    printk("join results: runtime=%d static=%d\n", a, b);
    return 0;
}
```

**Walkthrough:** The static macro defines `static_worker`. The runtime stack and control structure are permanent globals. Main creates the runtime thread inactive, assigns a name, starts it, and joins both workers. Each worker prints five iterations and sleeps between them.

Expected evidence:

- Both labels appear, each with iterations 0 through 4.
- The runtime worker reports priority 3; the static worker reports priority 4.
- Both joins return 0 if completion occurs within the requested timeout.
- The exact first few lines depend on readiness and scheduling. Source declaration order is not the required observation.

**Modify:** Change main to a finite CPU-bound loop before its joins. Predict why lower-priority workers start later. Then replace that loop with a sleep and compare. Do not make the controller loop infinite; keep the experiment recoverable.

**Explain:** Which object supplies the runtime thread's memory? Why does `k_thread_create()` not require `k_malloc()` here? What would become invalid if the stack/control structure were ordinary locals in a returning function?

## 17. Lab 2: six scheduling experiments

**Directory:** `02_scheduler_experiments`  
**Objective:** Predict behavior before running it, then explain differences using readiness and priority.

### Kconfig

```kconfig
mainmenu "TechDhaba scheduling experiments"
source "Kconfig.zephyr"
config TD_SCHED_CASE
    int "Experiment: 0 busy, 1 yield, 2 sleep, 3 equal, 4 sliced, 5 cooperative"
    range 0 5
    default 0
```

### cooperative.conf

```ini
CONFIG_TD_SCHED_CASE=5
```

### equal.conf

```ini
CONFIG_TD_SCHED_CASE=3
```

### Additional prj.conf assignments

```ini
CONFIG_TD_SCHED_CASE=0
```

### sleep.conf

```ini
CONFIG_TD_SCHED_CASE=2
```

### sliced.conf

```ini
CONFIG_TD_SCHED_CASE=4
CONFIG_TIMESLICING=y
CONFIG_TIMESLICE_SIZE=10
CONFIG_TIMESLICE_PRIORITY=0
```

### src/main.c

```c
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/util.h>

K_THREAD_STACK_DEFINE(a_stack, 2048);
K_THREAD_STACK_DEFINE(b_stack, 2048);
static struct k_thread a_thread;
static struct k_thread b_thread;

static void cpu_load(void)
{
    /* Deliberate CPU occupation: this does not put the thread to sleep. */
    for (int i = 0; i < 100; ++i) {
        k_busy_wait(1000);
    }
}

static void a_entry(void *p1, void *p2, void *p3)
{
    ARG_UNUSED(p1); ARG_UNUSED(p2); ARG_UNUSED(p3);
    for (int i = 0; i < 3; ++i) {
        printk("%u ms: A begin %d\n", k_uptime_get_32(), i);
        cpu_load();
        if (CONFIG_TD_SCHED_CASE == 1) {
            k_yield(); /* B has lower priority: it still cannot take over. */
        } else if (CONFIG_TD_SCHED_CASE == 2) {
            k_msleep(20); /* A becomes unready, allowing B to run. */
        }
    }
    printk("%u ms: A done\n", k_uptime_get_32());
}

static void b_entry(void *p1, void *p2, void *p3)
{
    ARG_UNUSED(p1); ARG_UNUSED(p2); ARG_UNUSED(p3);
    for (int i = 0; i < 3; ++i) {
        printk("%u ms: B begin %d\n", k_uptime_get_32(), i);
        cpu_load();
    }
    printk("%u ms: B done\n", k_uptime_get_32());
}

int main(void)
{
    int pa = 2, pb = 5;
    const int mode = CONFIG_TD_SCHED_CASE;
    if (mode == 3 || mode == 4) { pa = 3; pb = 3; }
    if (mode == 5) { pa = -1; pb = -2; }
    printk("case=%d A=%d B=%d slicing=%d\n", mode, pa, pb,
           IS_ENABLED(CONFIG_TIMESLICING));

    /* B is created first. In case 5 it becomes ready after 50 ms. */
    k_tid_t b = k_thread_create(&b_thread, b_stack,
        K_THREAD_STACK_SIZEOF(b_stack), b_entry, NULL, NULL, NULL,
        pb, 0, mode == 5 ? K_MSEC(50) : K_FOREVER);
    k_tid_t a = k_thread_create(&a_thread, a_stack,
        K_THREAD_STACK_SIZEOF(a_stack), a_entry, NULL, NULL, NULL,
        pa, 0, K_FOREVER);
    (void)k_thread_name_set(a, "sched_A");
    (void)k_thread_name_set(b, "sched_B");
    if (mode != 5) { k_thread_start(b); }
    k_thread_start(a);
    /* Main is priority 0, so ordinary workers run when main blocks here. */
    int ra = k_thread_join(a, K_SECONDS(5));
    int rb = k_thread_join(b, K_SECONDS(5));
    printk("join A=%d B=%d\n", ra, rb);
    return 0;
}
```

### yield.conf

```ini
CONFIG_TD_SCHED_CASE=1
```

Build the base case with no extra fragment. Build other cases with one fragment at a time:

```bash
west build -p always -b qemu_cortex_m3 . -- -DEXTRA_CONF_FILE=yield.conf
west build -t run
```

| Case | Extra fragment | A / B priorities | Expected observation |
|---:|---|---|---|
| 0 | None | 2 / 5 | A's CPU-bound work completes before B obtains CPU |
| 1 | `yield.conf` | 2 / 5 | A's yields do not hand CPU to lower-priority B |
| 2 | `sleep.conf` | 2 / 5 | B runs during A's sleeps; A can resume when ready |
| 3 | `equal.conf` | 3 / 3 | With slicing disabled, one continuously ready worker can finish before its peer |
| 4 | `sliced.conf` | 3 / 3 | Eligible equal-priority workers share execution through time slicing |
| 5 | `cooperative.conf` | -1 / -2 | B becomes ready after 50 ms but ordinary cooperative A retains CPU until it finishes |

The load function uses 100 short busy waits to occupy approximately 100 ms per iteration. Interrupts and simulation time can change measured durations. Output lines occur only at iteration boundaries, so absence of a line does not prove the other thread never ran between prints. For case 4, compare elapsed start/done timestamps or use tracing for a finer timeline.

**Why main is priority 0:** In cases 0–4, it can prepare both workers before blocking on a join. That avoids accidental startup ordering from the controller itself being preempted during setup. In case 5, starting cooperative A allows it to take over immediately. B's delayed start becomes eligible while A runs.

**Questions:** Does enabling time slicing in case 0 make B run ahead of A? Does `k_yield()` lower A's priority? Why is case 5 not evidence that interrupts are disabled?

## 18. Lab 3: system workqueue delays and custom queue isolation

**Directory:** `03_system_custom_workqueues`  
**Objective:** Observe serialized handlers, coalesced submissions, and the effect of a custom queue.

### Kconfig

```kconfig
mainmenu "TechDhaba workqueue isolation"
source "Kconfig.zephyr"
config TD_ISOLATE_SLOW
    bool "Move slow work to a custom queue"
    default n
```

### isolated.conf

```ini
CONFIG_TD_ISOLATE_SLOW=y
```

### Additional prj.conf assignments

```ini
CONFIG_TD_ISOLATE_SLOW=n
```

### src/main.c

```c
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/util.h>

static struct k_work_q slow_queue;
K_THREAD_STACK_DEFINE(slow_stack, 2048);
static struct k_work_sync sync_state;

static void slow_handler(struct k_work *work)
{
    ARG_UNUSED(work);
    printk("%u ms: slow begins\n", k_uptime_get_32());
    /* Deliberately poor handler design, to demonstrate queue blocking. */
    k_msleep(350);
    printk("%u ms: slow ends\n", k_uptime_get_32());
}
static void fast_handler(struct k_work *work)
{
    ARG_UNUSED(work);
    printk("%u ms: fast runs\n", k_uptime_get_32());
}
static void notice_handler(struct k_work *work)
{
    ARG_UNUSED(work);
    printk("%u ms: notice runs once for a queued burst\n", k_uptime_get_32());
}
K_WORK_DEFINE(slow_work, slow_handler);
K_WORK_DEFINE(fast_work, fast_handler);
K_WORK_DEFINE(notice_work, notice_handler);

int main(void)
{
    int ret;
    if (IS_ENABLED(CONFIG_TD_ISOLATE_SLOW)) {
        /* A custom queue owns a separate thread and a separate stack. */
        k_work_queue_start(&slow_queue, slow_stack,
            K_THREAD_STACK_SIZEOF(slow_stack), 6, NULL);
        ret = k_work_submit_to_queue(&slow_queue, &slow_work);
    } else {
        ret = k_work_submit(&slow_work);
    }
    printk("slow submission=%d\n", ret);
    ret = k_work_submit(&fast_work);
    printk("fast submission=%d\n", ret);
    /* Main priority 0 outranks both queues, so the burst is deterministic
     * on the single-core targets used for these exercises. */
    for (int i = 0; i < 6; ++i) {
        ret = k_work_submit(&notice_work);
        printk("notice submission[%d]=%d\n", i, ret);
    }
    /* Wait in main, never from a handler on the queue being flushed. */
    (void)k_work_flush(&slow_work, &sync_state);
    (void)k_work_flush(&fast_work, &sync_state);
    (void)k_work_flush(&notice_work, &sync_state);
    printk("all submitted work completed\n");
    return 0;
}
```

Run the default configuration first. Slow work, fast work, and notice work are all submitted to the system queue. Slow work sleeps for 350 ms inside its handler. Fast work cannot run until that handler returns.

Main submits `notice_work` six times while it outranks the queue threads. On the assumed single CPU, the first submission queues it and the following ones see the queued item; the handler should run once for that burst. Observe each return value.

Now rebuild:

```bash
west build -p always -b qemu_cortex_m3 . -- -DEXTRA_CONF_FILE=isolated.conf
west build -t run
```

Slow work now belongs to a separate queue at priority 6. Fast and notice work can run on the system queue at priority 5 without waiting for the slow handler's sleep. Main's explicit flush waits for completion rather than guessing from a delay.

| Observation | Default queue arrangement | Isolated arrangement |
|---|---|---|
| Fast handler start | After the slow handler returns | Can occur before the slow handler finishes |
| Notice callbacks for queued burst | One | One |
| Extra custom queue stack | Reserved by this teaching source in either build | Used by the started custom queue |
| Does a second CPU appear? | No | No |

The source keeps the custom queue stack statically reserved even in the default case so the comparison stays simple. Production code can conditionally compile unused resources.

**Design discussion:** If slow work were CPU-bound at a priority higher than the fast queue, would a separate queue alone guarantee low latency? Explain the difference between queue isolation and CPU scheduling.

## 19. Lab 4: schedule versus reschedule

**Directory:** `04_delayable_schedule_reschedule`  
**Objective:** Compare the first outstanding timeout with the most recently requested timeout, then cancel another item synchronously.

### src/main.c

```c
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/util.h>

static struct k_work_sync cancel_sync;
static void first_handler(struct k_work *work)
{
    ARG_UNUSED(work);
    printk("%u ms: schedule handler (first pending deadline)\n",
           k_uptime_get_32());
}
static void quiet_handler(struct k_work *work)
{
    ARG_UNUSED(work);
    printk("%u ms: reschedule handler (latest pending deadline)\n",
           k_uptime_get_32());
}
static void cancelled_handler(struct k_work *work)
{
    ARG_UNUSED(work);
    printk("cancel demonstration handler ran\n");
}
K_WORK_DELAYABLE_DEFINE(first_work, first_handler);
K_WORK_DELAYABLE_DEFINE(quiet_work, quiet_handler);
K_WORK_DELAYABLE_DEFINE(cancelled_work, cancelled_handler);

int main(void)
{
    printk("Four synthetic edges, 50 ms apart, delay=200 ms\n");
    for (int i = 0; i < 4; ++i) {
        int a = k_work_schedule(&first_work, K_MSEC(200));
        int b = k_work_reschedule(&quiet_work, K_MSEC(200));
        printk("%u ms: edge=%d schedule=%d reschedule=%d\n",
               k_uptime_get_32(), i, a, b);
        if (a < 0 || b < 0) { return 0; }
        k_msleep(50);
    }
    /* Handler execution can be later than the timeout due to scheduling. */
    k_msleep(500);
    int ret = k_work_schedule(&cancelled_work, K_SECONDS(5));
    if (ret < 0) { printk("schedule failed=%d\n", ret); return 0; }
    /* No producer will submit this item after this cancellation. */
    bool was_pending = k_work_cancel_delayable_sync(&cancelled_work,
                                                   &cancel_sync);
    printk("synchronous cancel: was_pending=%d\n", was_pending);
    /* Also establish completion before main exits, even on a slow target. */
    (void)k_work_flush_delayable(&first_work, &cancel_sync);
    (void)k_work_flush_delayable(&quiet_work, &cancel_sync);
    return 0;
}
```

Expected behavior on an otherwise quiet system:

1. Four synthetic events appear about 50 ms apart.
2. The schedule handler is eligible around 200 ms after the first event.
3. The reschedule handler is eligible around 200 ms after the last event, roughly 350 ms after the first event.
4. The item scheduled five seconds ahead is cancelled before main exits.

Times are approximate; subtract the first-event timestamp to compare intervals. The final flushes establish completion even if a slow environment delayed earlier handling. Because flushing delayable work can accelerate an outstanding schedule, avoid interpreting a flush-triggered execution as evidence of its natural timeout.

**Modify:** Change events to occur 250 ms apart with a 200 ms delay. Explain why the earlier work can already have executed before the next event and why the simple first-versus-last table no longer describes the entire sequence.

**Extension for Day 5:** Replace synthetic events with a GPIO callback that submits work. Keep interrupt-side work short, read/validate the stable state in the deferred design, and handle new events racing with handler execution.

## 20. Lab 5: controlled priority inheritance preview

**Directory:** `05_priority_inheritance_preview`  
**Objective:** Observe an owner's effective priority change for a single contested mutex.

### src/main.c

```c
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/util.h>

/* Day 4 primitives used only to control this Day 3 scheduling experiment. */
K_MUTEX_DEFINE(resource);
K_SEM_DEFINE(low_has_lock, 0, 1);
K_THREAD_STACK_DEFINE(low_stack, 2048);
K_THREAD_STACK_DEFINE(high_stack, 2048);
K_THREAD_STACK_DEFINE(medium_stack, 2048);
static struct k_thread low_thread, high_thread, medium_thread;

static void low_entry(void *a, void *b, void *c)
{
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c);
    int ret = k_mutex_lock(&resource, K_FOREVER);
    if (ret != 0) { return; }
    printk("LOW acquired mutex, priority=%d\n",
           k_thread_priority_get(k_current_get()));
    k_sem_give(&low_has_lock); /* Wakes priority-0 main before this returns. */
    printk("LOW resumes, effective priority=%d\n",
           k_thread_priority_get(k_current_get()));
    k_busy_wait(30000);
    ret = k_mutex_unlock(&resource);
    printk("LOW unlock=%d restored priority=%d\n", ret,
           k_thread_priority_get(k_current_get()));
}
static void high_entry(void *a, void *b, void *c)
{
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c);
    printk("HIGH requests mutex\n");
    int ret = k_mutex_lock(&resource, K_FOREVER);
    printk("HIGH acquired mutex, result=%d\n", ret);
    if (ret == 0) { (void)k_mutex_unlock(&resource); }
}
static void medium_entry(void *a, void *b, void *c)
{
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c);
    printk("MEDIUM begins CPU work\n");
    k_busy_wait(30000);
    printk("MEDIUM done\n");
}
int main(void)
{
    k_tid_t low = k_thread_create(&low_thread, low_stack,
        K_THREAD_STACK_SIZEOF(low_stack), low_entry,
        NULL, NULL, NULL, 8, 0, K_NO_WAIT);
    int ret = k_sem_take(&low_has_lock, K_SECONDS(2));
    if (ret != 0) { printk("setup failed=%d\n", ret); return 0; }
    k_tid_t med = k_thread_create(&medium_thread, medium_stack,
        K_THREAD_STACK_SIZEOF(medium_stack), medium_entry,
        NULL, NULL, NULL, 4, 0, K_NO_WAIT);
    k_tid_t high = k_thread_create(&high_thread, high_stack,
        K_THREAD_STACK_SIZEOF(high_stack), high_entry,
        NULL, NULL, NULL, 1, 0, K_NO_WAIT);
    (void)k_thread_join(high, K_SECONDS(3));
    (void)k_thread_join(med, K_SECONDS(3));
    (void)k_thread_join(low, K_SECONDS(3));
    return 0;
}
```

The semaphore ensures L owns the mutex before main starts M and H. Main then blocks. H runs first, requests the already owned mutex, and blocks. L can inherit H's priority, so L's resumed print should show the elevated priority before M's independent CPU work begins.

After unlock, H can run immediately. Main can then resume and wait for M. L's “restored priority” print may occur later because restoring its low priority makes it eligible to be preempted. Do not require one exact console order after unlock; require the ownership/priority explanation.

**Discuss:** Why can inheritance help with M's interference but not make a slow peripheral transaction instantaneous? Why would replacing the resource mutex with a plain semaphore remove ownership-based inheritance?

## 21. Lab 6: synthetic sensor monitoring mini-project

**Directory:** `06_sensor_monitor_capstone`  
**Objective:** Combine a dedicated acquisition thread, a custom processing queue, immediate work, and delayable reporting.

```mermaid
flowchart TD
    S["Sensor thread: synthetic samples"] --> V["Atomic latest temperature"]
    S --> A["Alarm work notification"]
    S --> R["Reset quiet-period report"]
    A --> Q["Custom processing queue"]
    R --> Q
    Q --> H["Short handlers"]
    V --> H
```

### src/main.c

```c
#include <zephyr/kernel.h>
#include <zephyr/sys/atomic.h>
#include <zephyr/sys/printk.h>
#include <zephyr/sys/util.h>

/* Synthetic temperature source; there is no I2C/GPIO dependency today. */
static atomic_t latest_temp = ATOMIC_INIT(25);
static struct k_work_q processing_queue;
K_THREAD_STACK_DEFINE(processing_stack, 2048);
K_THREAD_STACK_DEFINE(sensor_stack, 2048);
static struct k_thread sensor_thread;
static struct k_work_sync completion_sync;

static void alarm_handler(struct k_work *work)
{
    ARG_UNUSED(work);
    /* This is latest-value processing, not one callback per sample. */
    int temp = (int)atomic_get(&latest_temp);
    printk("%u ms: alarm check temp=%d state=%s\n",
           k_uptime_get_32(), temp, temp >= 30 ? "HOT" : "NORMAL");
}
static void report_handler(struct k_work *work)
{
    ARG_UNUSED(work);
    printk("%u ms: quiet-period report latest=%d\n",
           k_uptime_get_32(), (int)atomic_get(&latest_temp));
}
K_WORK_DEFINE(alarm_work, alarm_handler);
K_WORK_DELAYABLE_DEFINE(report_work, report_handler);

static void sensor_entry(void *a, void *b, void *c)
{
    static const int samples[] = {25, 28, 33, 34, 29, 26};
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c);
    for (size_t i = 0; i < ARRAY_SIZE(samples); ++i) {
        atomic_set(&latest_temp, samples[i]);
        printk("%u ms: sample=%d\n", k_uptime_get_32(), samples[i]);
        int r1 = k_work_submit_to_queue(&processing_queue, &alarm_work);
        int r2 = k_work_reschedule_for_queue(&processing_queue,
                                             &report_work, K_MSEC(500));
        if (r1 < 0 || r2 < 0) {
            printk("submission error alarm=%d report=%d\n", r1, r2);
        }
        k_msleep(200);
    }
}
int main(void)
{
    /* Initialize the queue before allowing the sensor producer to run. */
    k_work_queue_start(&processing_queue, processing_stack,
        K_THREAD_STACK_SIZEOF(processing_stack), 5, NULL);
    k_tid_t tid = k_thread_create(&sensor_thread, sensor_stack,
        K_THREAD_STACK_SIZEOF(sensor_stack), sensor_entry,
        NULL, NULL, NULL, 2, 0, K_NO_WAIT);
    int ret = k_thread_join(tid, K_SECONDS(5));
    if (ret != 0) { printk("sensor join=%d\n", ret); return 0; }
    /* Allow the final report's original timeout to expire naturally. */
    k_msleep(600);
    (void)k_work_flush(&alarm_work, &completion_sync);
    (void)k_work_flush_delayable(&report_work, &completion_sync);
    printk("finite Day 3 sensor demonstration complete\n");
    return 0;
}
```

The source supplies six integer temperatures: 25, 28, 33, 34, 29, and 26 °C. Each arrives about 200 ms apart. Acquisition runs at priority 2, while processing uses a separate priority-5 thread.

| Component | Responsibility | Why this execution model? |
|---|---|---|
| Sensor thread | Produces a finite sample sequence and sleeps between samples | Independent periodic-style activity |
| Atomic temperature | Holds one current scalar | Avoid a plain concurrent scalar read/write |
| Alarm work | Reads current value and prints a threshold result | Short latest-state processing |
| Delayable report | Reports after about 500 ms without another sample | Quiet-period behavior |
| Main | Initializes, joins producer, and establishes final completion | Startup and orderly finite demonstration |

Expected result: samples appear, alarm checks identify values at/above 30 as HOT when those values are observed, and one quiet-period report normally follows the final sample. The final report should observe 26 after the producer has finished.

**Requirement limitation:** This intentionally uses latest-value semantics. Under backlog, a short hot excursion can be overwritten before a handler reads it. If every sample or every threshold crossing must be retained, this design does not satisfy that requirement. Store event/sample records and process them through a suitable bounded IPC design in Day 4.

The atomic variable also does not pair temperature with a matching timestamp. Extend the design with a sample record and appropriate ownership if those fields must remain consistent.

**Challenge:** Add a second processing activity that sleeps for 400 ms. Measure how it changes alarm queue wait and report timing. Then choose whether to split queues, use a dedicated thread, or redesign the slow operation into nonblocking stages.

## 22. Debugging and stack analysis

### 22.1 Diagnose before changing priority

| Symptom | Likely questions | Evidence to collect |
|---|---|---|
| Worker never prints | Started? Ready? Blocked? Higher-priority loop? | Entry breakpoint, state, active thread |
| Worker prints once | Sleeping? Waiting? Faulted? Loop condition? | Next breakpoint and fault output |
| Work submission returns 0 | Item already queued? | Submission return and handler count |
| Fast work is late | Earlier handler slow? Queue thread low priority? | Submit/start/end timestamps |
| Delayable work runs later than requested | Timeout expired but queue busy? | Event, timeout-related, and handler timestamps |
| Yield changes nothing | Only lower-priority peers available? | Actual priorities and readiness |
| Unexpected startup order | Immediate static thread or preempting runtime create? | Main priority and startup delays |
| Corruption after a function returns | Stack-local thread/work/context object? | Lifetime of all referenced objects |
| Crash in printing/deep call | Stack insufficient? | Fault address, stack usage, call depth |

### 22.2 Useful debugger observations

Set breakpoints in `main`, the relevant entry, and the work handler. Inspect the current call stack and `k_current_get()` where debugger function calls are supported and safe for the stopped target. Local debugging tools may require different methods to inspect kernel thread state.

Do not call sleep, mutex, or work submission functions from a debugger expression merely to discover state; those calls mutate the program. Symbol availability and stepping behavior depend on optimization and debug configuration.

On a typical embedded target, stopping the CPU also changes real-time behavior. Use timestamped observations or tracing to investigate timing that disappears under breakpoints.

### 22.3 Optional thread analyzer

Each application includes `analyzer.conf`:

```ini
CONFIG_THREAD_ANALYZER=y
CONFIG_THREAD_ANALYZER_USE_PRINTK=y
CONFIG_THREAD_ANALYZER_AUTO=y
CONFIG_THREAD_ANALYZER_AUTO_INTERVAL=2
CONFIG_THREAD_ANALYZER_AUTO_STACK_SIZE=2048
```

Example:

```bash
west build -p always -b qemu_cortex_m3 . -- -DEXTRA_CONF_FILE=analyzer.conf
west build -t run
```

This optional configuration starts an analysis thread. Some finite labs finish before a periodic analyzer report; for exploration, extend the application's observation interval after workers finish or call the analyzer on demand as documented. Avoid adding analyzer overhead to an experiment whose exact scheduling order you are trying to isolate.

Stack analysis reports observed usage under the exercised workload. It does not prove a worst-case bound. Test deep error paths, largest formatting operations, nested calls, and architecture-specific context needs before reducing stack sizes.

For a custom queue, size the stack for its deepest handler and call chain, because handlers on that queue share the worker stack. Keep ISR stack requirements separate and consult the selected architecture.

### 22.4 Timing instrumentation

Record these points for each work transaction:

| Timestamp | Meaning |
|---|---|
| `t_event` | Producer observes the event |
| `t_submit` | Producer requests work |
| `t_start` | Handler starts |
| `t_finish` | Handler returns |

Compute queue/scheduling wait as `t_start - t_submit` and handler elapsed time as `t_finish - t_start`, using a time representation and wrap strategy suitable for the observation interval. Printing affects the measured workload. For tighter timing, use suitable tracing or a verified GPIO measurement rather than adding more console text inside every iteration.

## 23. Exercises, assessment, and instructor answers

### 23.1 Hands-on worksheet

| Exercise | Learner action | Required evidence |
|---|---|---|
| A | Build Lab 1 and explain both workers | Five iterations for each and join results |
| B | Compare busy/yield/sleep cases | Prediction and observed ordering |
| C | Compare equal-priority cases with/without slicing | Final `.config` plus timing observation |
| D | Run cooperative case | Explain why B waits after becoming ready |
| E | Move slow work onto custom queue | Fast-handler latency before/after |
| F | Submit one item repeatedly | Return values and actual callback count |
| G | Compare schedule/reschedule | Event and handler timestamps |
| H | Review inheritance demo | Base versus effective priority explanation |
| I | Run sensor mini-project | Component/priority map and latest-value limitation |
| J | Audit object lifetime | Identify where every stack, work item, and parameter lives |

### 23.2 Knowledge check

| Question | Instructor answer |
|---|---|
| Must every thread entry be called from main? | No. Static definitions and runtime thread creation establish kernel-managed execution contexts. |
| Does `k_thread_create()` always allocate from a heap? | No. The caller can supply permanent stack and control-structure storage. |
| Which ordinary priority outranks the other: 2 or 5? | 2. |
| Is priority 0 cooperative? | It is in the ordinary preemptive range. Negative ordinary priorities are cooperative. |
| Can an ISR interrupt a cooperative thread? | Yes, if that interrupt is not masked. |
| Can ordinary higher-priority readiness force a running cooperative thread off CPU? | Not by itself under the normal cooperative model. |
| Will yield from priority 2 let a ready priority-5 thread run? | No, while the priority-2 thread remains the highest-priority ready choice. |
| Does sleep expiry imply immediate execution? | No. It establishes readiness, subject to scheduling. |
| Does time slicing share CPU across all priorities? | No. It concerns eligible equal-priority preemptive peers. |
| Does a slice ending restart the entry function? | No. The thread resumes saved execution later. |
| Is a work handler an ISR? | No. Its queue's thread invokes it. |
| Does each work item own a stack? | No. It uses the queue thread's stack. |
| Can a work handler sleep? | Thread APIs are available, but sleeping blocks progress of later items on that queue. |
| Do six submissions of an already queued item imply six callbacks? | No. Work submissions can coalesce. |
| Does a custom queue guarantee faster execution? | No. It isolates queue serialization; CPU scheduling and workload still matter. |
| Does reschedule remove work already queued? | No. It changes timeout scheduling without un-submitting an existing queued execution. |
| Is asynchronous cancellation enough before freeing the context? | Not if running work or concurrent producers can still use it. Establish shutdown and completion. |
| Can a stack-local work item outlive its function safely? | No, unless completion is established before its storage becomes invalid. |
| Does `volatile` make a shared increment atomic? | No. |
| Does mutex inheritance solve deadlock? | No. It addresses a scheduling dependency involving mutex ownership. |
| Does returning from main terminate Zephyr? | It ends main's thread; other active threads remain. |
| Can latest-value work lose a transient threshold crossing? | Yes. Preserve required event records if every crossing matters. |

### 23.3 Senior-level discussion scenarios

**Scenario 1:** A priority-2 acquisition loop continually polls a status flag and calls yield. Priority-5 reporting never runs.  
**Answer:** Acquisition stays ready and outranks reporting. Block on a real event when possible, or use a deliberate polling sleep with an acceptable response budget. Do not assume time slicing fixes different-priority starvation.

**Scenario 2:** A work item submitted by a button ISR runs 700 ms later, despite a 20 ms delay.  
**Answer:** Separate timeout scheduling from queue wait and CPU scheduling. Inspect earlier handlers, queue priority, continuously ready higher-priority work, and the actual event/submission/start timestamps. The ISR context of the producer does not give the handler interrupt priority.

**Scenario 3:** A handler submits a second item to its own queue and waits for it.  
**Answer:** The sole worker cannot enter the second handler until the first returns. Remove the cyclic dependency through staged processing or an appropriate independent execution model.

**Scenario 4:** A thread is aborted during a peripheral transaction. Another thread later hangs waiting for its resource.  
**Answer:** Termination does not supply an application resource-recovery protocol. Define ownership and cooperative shutdown, handle peripheral state, and confirm completion before reuse.

**Scenario 5:** The custom queue stack was reduced after a quiet demonstration. A rare error print now faults.  
**Answer:** Observed normal-path usage was not a worst-case bound. Include error paths and deep formatting/call chains, then choose a justified margin for the target.

**Completion rubric:** 40% working experiments and evidence, 30% scheduling explanations, 20% lifetime/queue design reasoning, 10% ability to identify configuration inputs and generated evidence. Full marks require explaining an unexpected result, not just reproducing one expected console trace.

## 24. CMake supplement: PRIVATE, PUBLIC, and INTERFACE

These CMake scope keywords determine how build requirements are applied to a target and propagated to targets that consume it. They do not implement C/C++ member visibility, kernel privilege, MPU rules, or access control for files.

A **target** is a named build object such as Zephyr's application target `app`, a compiled library, or an interface library. A **consumer** is a target that links to another target and thereby receives that target's published usage requirements.

| Scope | Used when building this target? | Published to its consumers? |
|---|---|---|
| `PRIVATE` | Yes | No |
| `PUBLIC` | Yes | Yes |
| `INTERFACE` | No | Yes |

This table describes the basic usage-requirement model. Apply it to the specific command: include paths, definitions, sources, and link dependencies are different kinds of requirements.

### 24.1 The common Zephyr line

```cmake
target_sources(app PRIVATE src/main.c)
```

`app` is the application target established by Zephyr's CMake integration. This line adds `main.c` to app's own implementation sources. `PRIVATE` avoids publishing `main.c` as a source requirement for consumer targets. It does not hide `main.c` at runtime or protect its functions.

Publishing implementation `.c` files with `PUBLIC`/`INTERFACE` can make consumers compile those files too. For a normal reusable library, keep implementation sources private and publish the API include directory instead.

### 24.2 PRIVATE include path

```cmake
target_include_directories(td_sensor PRIVATE sensor/internal)
```

The compiler receives this path when compiling td_sensor. A target linking td_sensor does not inherit it from td_sensor's interface. Another target could still explicitly add that filesystem path; PRIVATE is a build-organization rule, not a security boundary.

### 24.3 PUBLIC include path

```cmake
target_include_directories(td_sensor PUBLIC sensor/include)
```

Both td_sensor's own sources and its consumers receive the path. This is appropriate when td_sensor compiles against its API header and consumers must include that API header too.

### 24.4 INTERFACE requirements

```cmake
add_library(training_config INTERFACE)
target_include_directories(training_config INTERFACE config/include)
target_compile_definitions(training_config INTERFACE TD_TRAINING_BUILD=1)
```

This interface library groups requirements without compiling an implementation library of its own. A consumer linking to it receives the include path and definition. It is useful for header-only helpers or a named package of shared requirements.

The `INTERFACE` target type in `add_library` and the `INTERFACE` scope keyword are related but distinct uses of the word. A normal compiled library can also publish INTERFACE requirements that its own compilation does not need.

### 24.5 Why PRIVATE linking still gives app the public headers

```cmake
target_link_libraries(app PRIVATE td_sensor)
```

App consumes td_sensor and receives td_sensor's published usage requirements. `PRIVATE` on this line controls app's own onward interface. It does not prevent app from receiving the dependency's public include paths and definitions.

Similarly:

```cmake
target_link_libraries(td_sensor PUBLIC training_config)
```

Td_sensor consumes training_config's requirements and publishes that dependency for consumers such as app. If this were PRIVATE, td_sensor would receive its build requirements, while app would not inherit its compile requirements through td_sensor's public interface.

**Static-link nuance:** A static library's private dependency may still appear in a later executable's link operation to satisfy unresolved symbols. Do not interpret PRIVATE as a guarantee that the dependency disappears from every final link line. Distinguish compile usage propagation from the final link requirements.

### 24.6 Complete Zephyr example

**Directory:** `07_cmake_scopes`

| Path | Role |
|---|---|
| `src/main.c` | Zephyr app consuming the sensor API |
| `sensor/src/sensor.c` | Compiled sensor implementation |
| `sensor/include/sensor.h` | Public function declaration |
| `sensor/internal/sensor_internal.h` | Internal implementation constant |
| `config/include/training_config.h` | Shared header published by an interface target |

### CMakeLists.txt

```cmake
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_cmake_scopes)

# No .c files are compiled for this target; it carries usage requirements.
add_library(training_config INTERFACE)
target_include_directories(training_config INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/config/include)
target_compile_definitions(training_config INTERFACE TD_TRAINING_BUILD=1)

# Compile implementation files once, within this library.
add_library(td_sensor STATIC sensor/src/sensor.c)
# Zephyr's build requirements reach this library; do not re-export them here.
target_link_libraries(td_sensor PRIVATE zephyr_interface)
target_include_directories(td_sensor
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/sensor/include
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/sensor/internal)
# Both td_sensor and app need training_config's usage requirements.
target_link_libraries(td_sensor PUBLIC training_config)

target_sources(app PRIVATE src/main.c)
# app consumes td_sensor's public requirements even though this link is PRIVATE.
target_link_libraries(app PRIVATE td_sensor)
```

### config/include/training_config.h

```c
#pragma once
#define TD_TEMP_LIMIT 30
```

### prj.conf

```ini
CONFIG_PRINTK=y
CONFIG_CONSOLE=y
CONFIG_THREAD_NAME=y
CONFIG_MAIN_THREAD_PRIORITY=0
CONFIG_MAIN_STACK_SIZE=2048
CONFIG_SYSTEM_WORKQUEUE_STACK_SIZE=2048
CONFIG_SYSTEM_WORKQUEUE_PRIORITY=5
CONFIG_NUM_COOP_PRIORITIES=4
CONFIG_NUM_PREEMPT_PRIORITIES=16
CONFIG_ASSERT=y
CONFIG_TIMESLICING=n
```

### sensor/include/sensor.h

```c
#pragma once
int sensor_read_c(void);
```

### sensor/internal/sensor_internal.h

```c
#pragma once
#define SENSOR_INTERNAL_OFFSET 2
```

### sensor/src/sensor.c

```c
#include <sensor.h>
#include <sensor_internal.h>
#include <training_config.h>
int sensor_read_c(void) { return 25 + SENSOR_INTERNAL_OFFSET; }
```

### src/main.c

```c
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <sensor.h>
#include <training_config.h>

#ifdef SENSOR_INTERNAL_OFFSET
#error "The sensor's private header must not be included by main.c"
#endif
#ifndef TD_TRAINING_BUILD
#error "The INTERFACE target's definition did not reach app"
#endif
int main(void)
{
    printk("temperature=%d, limit=%d, build=%d\n",
           sensor_read_c(), TD_TEMP_LIMIT, TD_TRAINING_BUILD);
    return 0;
}
```

Expected console values are temperature 27, limit 30, and build 1. The sample is synthetic: 25 plus the private implementation offset 2. The point is to inspect which compilation receives which build requirements.

### 24.7 Controlled experiments

| Change | Expected consequence |
|---|---|
| Change td_sensor's API include scope from PUBLIC to PRIVATE | Sensor can find its header; app loses that inherited API path |
| Change that scope from PUBLIC to INTERFACE | App receives the path; sensor's own source loses it |
| Change `td_sensor PUBLIC training_config` to PRIVATE | Sensor still receives config requirements; app loses config header/definition through that path |
| Explicitly link app to training_config | App receives its requirements directly |
| Add `#include <sensor_internal.h>` to main | Fails with the supplied private-path arrangement, unless an unrelated path also exposes it |

Restore one experiment before attempting the next. A clean build directory prevents stale generated state from confusing the observation.

To inspect actual compiler commands:

```bash
west build -p always -b YOUR_BOARD . -- -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
```

Open `build/compile_commands.json` and compare the entries for `main.c` and `sensor.c`. The API and config include paths should reach both. The internal include path should reach sensor.c only. Look for `TD_TRAINING_BUILD=1` on both compile entries.

Zephyr's helper functions can publish requirements through common targets, which can intentionally make settings wider in scope. Use target-scoped CMake commands when the purpose is to keep an ordinary reusable library's API and implementation requirements explicit. This example links the compiled sensor library to `zephyr_interface` for Zephyr's compile requirements.

### 24.8 Command-specific cheat sheet

| Command | PRIVATE | PUBLIC | INTERFACE |
|---|---|---|---|
| `target_sources` | Compile these sources in target | Compile here and publish sources for consumers | Publish sources for consumers |
| `target_include_directories` | Target's include search paths | Target plus consumers' paths | Consumers' paths |
| `target_compile_definitions` | Target's `-D` definitions | Target plus consumers' definitions | Consumers' definitions |
| `target_link_libraries` | Target consumes dependency; no normal onward public compile interface | Target consumes and publishes dependency | Publish dependency for consumers |

For a typical application: `target_sources(app PRIVATE ...)` and application-local `target_include_directories(app PRIVATE ...)` are reasonable defaults. For a reusable compiled library: private `.c` sources, public API include path, private internal include path. For header-only/shared requirements: an interface target can group them.

## 25. Design worksheet and Day 4 handoff

Before writing an application, fill in the following table. Priorities should follow the latency and blocking requirements; they should not be chosen solely by which feature sounds important.

| Activity | Trigger | Execution context | Max useful CPU work | Can wait for I/O? | Required data semantics |
|---|---|---|---|---|---|
| Acquire sample | Release/event | Thread | Measure on target | Depends on driver mode | Every sample or latest? |
| Compute alarm | New data | Thread or short work | Bound and measure | Prefer no long wait | Every crossing or current state? |
| Persist state | Coalesced change | Suitable background context | Bound and measure | Flash may take time | Latest durable state? |
| Send report | Interval/event | Connectivity state machine | Bound and measure | Usually yes | Buffered records or snapshot? |

Next, identify every shared object, its owner, and its lifetime. For each wait, identify which context can satisfy it and whether that context is schedulable while the caller waits. For each queue, estimate both backlog and handler duration.

Day 4 will replace the mini-project's latest-value sharing with explicit synchronization and data passing where the requirements call for it. It will compare semaphores, mutexes, spinlocks, FIFO/LIFO, message queues, mailboxes, pipes, heaps, and memory slabs, then examine deadlock prevention and bounded storage.

## 26. Official references

Use documentation matching the actual workspace. The versioned Zephyr links below anchor this material to 4.2.0. CMake's latest command pages describe the general target scope model; the examples use established features available in Zephyr's CMake baseline.

- [Zephyr 4.2 scheduling](https://docs.zephyrproject.org/4.2.0/kernel/services/scheduling/index.html)
- [Zephyr 4.2 thread APIs](https://docs.zephyrproject.org/4.2.0/doxygen/html/group__thread__apis.html)
- [Zephyr 4.2 workqueue concepts](https://docs.zephyrproject.org/4.2.0/kernel/services/threads/workqueue.html)
- [Zephyr 4.2 workqueue APIs](https://docs.zephyrproject.org/4.2.0/doxygen/html/group__workqueue__apis.html)
- [Zephyr mutex implementation, v4.2.0](https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/kernel/mutex.c)
- [Zephyr thread analyzer documentation](https://docs.zephyrproject.org/latest/services/debugging/thread-analyzer.html)
- [Zephyr thread analyzer configuration, v4.2.0](https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/subsys/debug/thread_analyzer/Kconfig)
- [CMake target include directories](https://cmake.org/cmake/help/latest/command/target_include_directories.html)
- [CMake target source scope](https://cmake.org/cmake/help/latest/command/target_sources.html)
- [CMake target link libraries](https://cmake.org/cmake/help/latest/command/target_link_libraries.html)
- [CMake target compile definitions](https://cmake.org/cmake/help/latest/command/target_compile_definitions.html)

---

**TechDhaba — Prashant Soni**  
Class method: predict behavior, build the selected experiment, collect evidence, and explain the result through context, readiness, priority, queueing, and ownership.
