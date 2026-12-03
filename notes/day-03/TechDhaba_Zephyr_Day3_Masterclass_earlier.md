# TechDhaba Zephyr RTOS — Day 3 Masterclass

## Kernel, Multithreading, Scheduling, and Workqueues

**Presenter:** Prashant Soni  
**Audience:** Embedded C developers and engineers moving from Linux or bare-metal systems to Zephyr  
**Source:** Day 3 of the supplied seven-day Zephyr training outline  
**Format:** Detailed lesson, complete commented lab sources, prediction exercises, troubleshooting, and answer key  
**Scope:** Zephyr 4.2-era APIs. Consult the documentation matching your checkout for release-specific changes.  
**Execution assumptions:** A single CPU, ordinary supervisor threads, no configured meta-IRQ threads, and the standard priority scheduler. The examples need no external sensor or LED.  
**Validation status:** The examples were prepared and reviewed against official API documentation. They have not been compiled or run on Zephyr hardware or an emulator in this session. Printed timestamps are illustrative observations to collect, not measured results reported here.

---

## Contents

1. Outcomes and workshop schedule
2. How threads execute without being called by main
3. Thread components, states, and context switches
4. Static definitions and runtime creation
5. Priority numbers and scheduling classes
6. Sleep, yield, busy waiting, and timing
7. Time slicing and starvation
8. Priority inversion and inheritance
9. Workqueue architecture and event preservation
10. Delayable work and cancellation
11. Shared project setup
12. Seven complete practical labs
13. Capstone design exercise
14. Debugging, assessment, and answer key
15. Official references

---

## 1. Outcomes and workshop schedule

By the end of Day 3, you should be able to explain how the scheduler reaches a thread entry function, create threads both statically and at runtime, predict which ready thread runs, and choose between a dedicated thread and a workqueue. You should also recognize starvation, demonstrate mutex priority inheritance, and implement a delayed-action policy without confusing scheduling with execution time.

| Session | Topic | Minutes |
|---|---|---:|
| 1 | Thread architecture and lifecycle | 30 |
| 2 | Static and runtime creation | 60 |
| 3 | Priorities, cooperative execution, sleep/yield | 60 |
| 4 | Equal-priority time slicing | 45 |
| 5 | Priority inversion and inheritance | 45 |
| 6 | System and custom workqueues | 60 |
| 7 | Delayable work and shutdown | 40 |
| 8 | Debugging and assessment | 20 |
| **Total** | **Teaching and exercises, excluding breaks** | **360** |

Prerequisites are Day 1's working workspace and Day 2's ability to edit `CMakeLists.txt` and `prj.conf`. Semaphores, mutexes, atomics, and a software timer appear as focused supporting examples. Day 4 covers synchronization in depth; Day 5 covers interrupts and timers in depth.

## 2. How threads execute without being called by main

In ordinary C code, calling a function transfers control on the calling thread's stack:

```c
int main(void)
{
    sensor_function(); /* Same execution context and stack as the caller. */
}
```

Creating a Zephyr thread registers an independently schedulable execution context. The kernel prepares its stack and saved context, places it in the appropriate scheduling state, and eventually transfers CPU execution to its entry function.

```c
K_THREAD_DEFINE(sensor_tid, 2048, sensor_entry,
                NULL, NULL, NULL, 2, 0, 0);
```

`main()` does not call `sensor_entry()`. The scheduler runs it when it is ready and eligible. Zephyr also executes application `main()` in a kernel-managed main thread. Returning from `main()` ends that thread's application work; other threads and workqueues can continue.

A static thread can run before application main has completed its initialization, depending on readiness and priority. If a worker depends on setup performed in main, use an explicit gate such as a semaphore or create it inactive and start it after setup. Do not use a guessed delay as a substitute for a dependency protocol.

**Application analogy:** Your sensor acquisition, communication, and diagnostics routines are separate execution contexts. The scheduler decides which context owns the CPU at a scheduling opportunity. A context switch later returns a paused thread to its own continuation.

## 3. Thread components, states, and context switches

| Component | Purpose |
|---|---|
| Entry function | First application function executed by the thread |
| Stack object | Call frames, local variables, saved context, and architecture-specific requirements |
| `struct k_thread` | Kernel bookkeeping and scheduling metadata |
| `k_tid_t` | Handle used by thread APIs |
| Priority | Scheduling urgency within the configured priority range |
| Arguments | Three pointer-sized entry parameters |
| Start policy | Immediate readiness, delayed readiness, or inactive until explicitly started |

The entry signature is:

```c
void worker_entry(void *p1, void *p2, void *p3);
```

Arguments must remain valid while the worker uses them. A pointer to a temporary local object becomes unsafe after that object's lifetime ends. File-scope objects and explicitly managed ownership are useful in teaching examples.

### 3.1 Conceptual states

| State | Meaning | Common transition |
|---|---|---|
| Inactive/not started | Created with `K_FOREVER` start delay | `k_thread_start()` makes it eligible |
| Ready | Eligible for CPU time | Scheduler chooses it |
| Running | Currently executing on this CPU | Blocks, yields, exits, or gets preempted |
| Pending/sleeping | Waiting for an event or timeout | Event or timeout removes that condition |
| Suspended | Explicitly prevented from running | `k_thread_resume()` removes suspension |
| Terminated | Entry returned or thread ended | Join can synchronize with completion |

These are teaching categories, not a claim that every category is a separate exclusive internal state flag. A thread may have several conditions preventing readiness. Resuming a suspended thread does not automatically satisfy a semaphore wait.

```mermaid
stateDiagram-v2
    [*] --> Inactive: create with K_FOREVER
    Inactive --> Ready: start
    Ready --> Running: selected
    Running --> Ready: preemption or yield
    Running --> Waiting: sleep or wait
    Waiting --> Ready: event or timeout
    Running --> Terminated: entry returns
    Terminated --> [*]
```

### 3.2 Context switches

A context switch preserves enough processor state to resume a thread and loads the state of the next thread. The exact registers, stack frames, exception paths, and switch implementation are architecture-specific. On Cortex-M, exception mechanisms support scheduling and context switching; do not assume identical internals on every Zephyr architecture.

Ready does not mean running. A sleeping thread whose timeout expires becomes ready and may still wait for a cooperative thread, higher-priority work, interrupts, or scheduler constraints.

## 4. Static definitions and runtime creation

### 4.1 Static thread definition

```c
K_THREAD_DEFINE(worker_tid, 2048, worker_entry,
                NULL, NULL, NULL, 2, 0, 0);
```

| Argument | Meaning |
|---|---|
| `worker_tid` | Generated thread identifier |
| `2048` | Requested stack size |
| `worker_entry` | Thread entry function |
| Three `NULL`s | Entry arguments |
| `2` | Preemptible priority |
| `0` options | No extra option flags |
| Final `0` | Immediate static-thread start delay |

The static macro's delay parameter is an integer duration in milliseconds in the 4.2 API. Runtime `k_thread_create()` instead takes a `k_timeout_t`, such as `K_NO_WAIT`, `K_MSEC(100)`, or `K_FOREVER`. Read each API signature instead of assuming the arguments are interchangeable.

### 4.2 Runtime creation with statically allocated memory

```c
K_THREAD_STACK_DEFINE(worker_stack, 2048);
static struct k_thread worker_tcb;

k_tid_t tid = k_thread_create(
    &worker_tcb, worker_stack,
    K_THREAD_STACK_SIZEOF(worker_stack),
    worker_entry, NULL, NULL, NULL,
    2, 0, K_FOREVER);

/* Finish required setup, then make the worker eligible. */
k_thread_start(tid);
```

**Runtime creation does not imply heap allocation.** This example allocates the stack and TCB at file scope and initializes the thread at runtime. Dynamic stack allocation exists as another option, with additional lifetime and configuration requirements.

Use the Zephyr stack-definition and size macros. Ordinary arrays and `sizeof(stack)` can violate stack alignment, reserved-space, or size requirements on some architectures.

### 4.3 Lifetime and orderly completion

- Returning from a thread entry ends that thread.
- Release resources before returning. The kernel does not automatically unlock every mutex or free application allocations.
- Use `k_thread_join()` to synchronize with actual termination before reusing its TCB or stack.
- A semaphore signalled just before returning is not proof that kernel termination processing has completed.
- Prefer a cooperative stop request and orderly return to aborting a resource-owning worker.
- Suspending a thread is not resource cleanup. Suspending a mutex owner may stall every waiter.

## 5. Priority numbers and scheduling classes

**A lower numerical value means higher scheduling priority.** For example, priority 1 outranks 4, and -1 outranks 1.

| Example priority | Class | Relative interpretation |
|---:|---|---|
| -2 | Cooperative | More urgent than -1 |
| -1 | Cooperative | Above ordinary non-negative priorities |
| 0 | Preemptible | Most urgent ordinary preemptible level |
| 2 | Preemptible | Above priority 5 |
| 5 | Preemptible | Lower urgency than priority 2 |

Valid ranges depend on `CONFIG_NUM_COOP_PRIORITIES` and `CONFIG_NUM_PREEMPT_PRIORITIES`. Idle uses a special lowest priority. These examples assume enough configured levels.

### 5.1 Preemptible threads

An ordinary preemptible thread can lose the CPU when a higher-priority thread becomes ready. Equal-priority sharing depends on yielding, blocking, and time-slicing configuration. A lower-priority thread does not automatically receive CPU time merely because it has waited a long time.

### 5.2 Cooperative threads

An ordinary running cooperative thread continues until it blocks, terminates, or explicitly yields to an eligible peer. Making another ordinary thread ready does not force preemption of the running cooperative thread, even if that ready thread has a more urgent ordinary priority.

Hardware interrupts can interrupt cooperative threads. Configured meta-IRQ threads are a specialized exception to ordinary cooperative scheduling and are outside these labs. Cooperative priority is therefore not a general replacement for interrupt masking, mutual exclusion, or SMP synchronization.

### 5.3 Scheduler locking

`k_sched_lock()` temporarily prevents ordinary thread preemption of the caller, with matching unlock calls. It does not disable interrupts and does not protect shared memory from execution on another CPU. Keep such regions short. If the caller blocks, the scheduler can run another thread. Do not hold scheduler locks as a substitute for an appropriate synchronization protocol.

## 6. Sleep, yield, busy waiting, and timing

| Operation | Caller becomes unready? | Intended effect |
|---|---|---|
| `k_msleep(20)` | Yes, for a nonzero delay | Allow other work while waiting |
| Blocking `k_sem_take()` | Yes, when no token is available | Wait for an event |
| `k_yield()` | Remains ready | Allow ready equal/higher-priority threads to run |
| `k_busy_wait(200)` | No | Consume CPU while delaying about 200 microseconds |

`k_yield()` does not guarantee service to a lower-priority thread. If the yielding thread still has the highest eligible priority, it may immediately run again. A cooperative thread at -1 does not make a preemptible thread at 0 eligible ahead of itself merely by calling yield.

Busy waiting does not voluntarily relinquish the CPU. A higher-priority thread can still preempt a preemptible caller, and hardware interrupts can still occur. Busy waiting is therefore not an interrupt lock or an exact wall-time guarantee.

`k_sleep()` specifies a timeout, not an execution appointment. Clock granularity, interrupt latency, ready work, and scheduling determine when application code actually resumes. Repeated work-then-relative-sleep loops also include the work duration in their period. For strict periodic deadlines, design around explicit release times and measure lateness.

## 7. Time slicing and starvation

| Configuration | Role |
|---|---|
| `CONFIG_TIMESLICING=y` | Enable automatic sharing among eligible equal-priority preemptible threads |
| `CONFIG_TIMESLICE_SIZE=20` | Requested global slice in milliseconds |
| `CONFIG_TIMESLICE_PRIORITY=3` | Apply slicing at priority 3 and numerically larger ordinary priorities |

The kernel accounts for slicing with clock ticks. A priority numerically smaller than the configured threshold is more urgent and is exempt from this equal-priority slicing policy.

Time slicing does not allow priority 5 to take CPU away from continuously ready priority 2. It also does not impose a cooperative thread's execution budget. Equal-priority time slicing is not a guarantee of equal useful work or precisely equal CPU time.

A CPU-bound worker that needs fairness should either use an appropriate scheduling design or explicitly wait when it has no useful work. Raising every priority makes diagnosis harder and cannot create more CPU capacity.

## 8. Priority inversion and inheritance

Imagine H at priority 1, M at priority 3, and L at priority 6. L owns a resource needed by H. H blocks for the resource. Without suitable inheritance, M can repeatedly preempt L, delaying the resource release H needs.

| Step | Event | Consequence |
|---|---|---|
| 1 | L acquires a resource | L owns it |
| 2 | H tries to acquire it | H blocks |
| 3 | M becomes ready | M can delay L |
| 4 | L eventually releases | H can progress |

With a Zephyr mutex, the owner can temporarily inherit the waiter's urgency, subject to `CONFIG_PRIORITY_CEILING` and release-specific behavior. That helps L run ahead of M and release the mutex. A binary semaphore does not provide mutex ownership and the same priority-inheritance semantics.

```c
K_MUTEX_DEFINE(resource_lock);

if (k_mutex_lock(&resource_lock, K_FOREVER) == 0) {
    /* Keep the real application's protected section short. */
    k_mutex_unlock(&resource_lock);
}
```

Priority inheritance does not resolve a circular-wait deadlock, make a sleeping owner runnable, or eliminate an inherently long resource hold time. Nested ownership and inheritance chains deserve version-specific review; do not assume all releases implement them identically. The demonstration uses one mutex and three ordinary preemptible threads.

## 9. Workqueue architecture and event preservation

A workqueue contains a queue and a worker thread. Submitted work items name handler functions. The worker calls a handler in thread context, then processes subsequent work. Handlers on the same queue execute serially even if the current handler sleeps.

| Choice | Appropriate when | Cost or tradeoff |
|---|---|---|
| Dedicated thread | Independent control loop or blocking protocol | Own stack and lifecycle |
| System workqueue | Short deferred actions compatible with shared users | Shared priority, stack, and queue delays |
| Custom workqueue | Work requires isolation or a distinct worker policy | Additional stack and thread |
| Delayable work | A deferred action should become eligible after a timeout | Execution may be later than expiry |

### 9.1 Basic system work

```c
static void report_handler(struct k_work *work)
{
    ARG_UNUSED(work);
    /* Execute a short bounded action in worker-thread context. */
}

K_WORK_DEFINE(report_work, report_handler);

/* Call after initialization from an allowed producer context. */
int ret = k_work_submit(&report_work);
if (ret < 0) {
    /* Handle rejected submission. Nonnegative values are API statuses. */
}
```

A work item has identity. Repeatedly submitting the same item while it is already queued does not append a distinct copy for every event. Submitting while it runs can request another pass under the API rules, so the behavior is more nuanced than "every busy submission is ignored."

**A work item is a request to perform work, not an event history.** Use a separately synchronized count when only event quantity matters. Use a message queue or ring buffer when each event's payload and ordering matter. `volatile` does not make a multi-context counter or payload protocol safe.

### 9.2 Payload ownership

Objects containing work and data must outlive every queued/running use. Do not queue work referencing a local object and then return. Do not reinitialize a busy work object. Protect shared payload access with a protocol appropriate to both producer and handler contexts. `CONTAINER_OF()` can retrieve a containing object; it does not solve lifetime or data races.

A handler may use thread-context APIs, but blocking it stops later items on that same queue. A handler waiting for another item on its own queue can deadlock. Custom queues isolate serial blocking, but cannot create extra CPU capacity on one core.

## 10. Delayable work and cancellation

```c
K_WORK_DELAYABLE_DEFINE(debounce_work, debounce_handler);
```

| API | Pending-delay policy | Typical use |
|---|---|---|
| `k_work_schedule()` | Keep an existing unexpired submission deadline | Act after the first event's waiting interval |
| `k_work_reschedule()` | Replace the pending timeout with a new delay | Act after quiet time since the latest event |

For events near 0, 30, 60, and 90 ms and a 150 ms delay:

| Policy | Illustrative eligibility time |
|---|---:|
| Keep first deadline | About 150 ms |
| Restart from last event | About 240 ms |

These are eligibility times, not guaranteed handler start times. A previously queued or already running handler is not magically rolled back by rescheduling. Production debounce should recheck the input and relevant generation/timestamp state before committing a decision.

### 10.1 Safe shutdown

Asynchronous cancel does not establish that the handler has finished. For orderly lifetime cleanup:

1. Stop or gate external producers so they cannot create fresh submissions.
2. Cancel pending delayed work or request handler completion using the appropriate API.
3. Synchronize from a suitable external thread with `k_work_cancel_sync()`, `k_work_cancel_delayable_sync()`, or an appropriate flush operation.
4. Release payload memory only after outstanding users are finished.

Use delayable-specific cancellation for delayable objects. A queue drain does not by itself neutralize every future delayed submission. A synchronous cancellation must not wait on the very handler executing that call. Snapshot tests such as `k_work_is_pending()` do not replace synchronization. The labs keep `k_work_sync` objects static, including for architectures requiring coherent storage.

## 11. Shared project setup

Create a separate application folder for each lab, or replace `src/main.c` one lab at a time. Do not concatenate the complete sources: each contains its own main function and objects.

```text
day3_lab/
├── CMakeLists.txt
├── prj.conf
├── timeslice.conf       # Used only for Lab 3
└── src/
    └── main.c
```

### CMakeLists.txt

```cmake
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(techdhaba_day3)
target_sources(app PRIVATE src/main.c)
```

### prj.conf

```ini
CONFIG_PRINTK=y
CONFIG_ASSERT=y
CONFIG_MAIN_STACK_SIZE=2048
CONFIG_MAIN_THREAD_PRIORITY=0
CONFIG_NUM_PREEMPT_PRIORITIES=8
CONFIG_NUM_COOP_PRIORITIES=2
CONFIG_THREAD_NAME=y
CONFIG_SYSTEM_WORKQUEUE_STACK_SIZE=2048
CONFIG_SYSTEM_WORKQUEUE_PRIORITY=4
```

The explicit priorities make main's initial orchestration more predictable. Other board services may still run. Stack values are teaching starting points; measure worst-case use on the real target rather than treating 2048 as a guarantee.

Use a single-core board for the scheduling experiments. `qemu_cortex_m3` is a useful example target when available in your workspace:

```bash
west build -p always -b qemu_cortex_m3 .
west build -t run
```

For physical hardware, use its real board target, then `west flash` and the board's serial-console instructions. No overlay is needed for these console-based examples. Stop an idle emulator using the runner's normal exit controls when required.

## 12. Seven complete practical labs

Each subsection below supplies a complete `src/main.c`. Use the shared files above plus any lab-specific fragment.

### Lab 1 — Static and runtime-created threads

Observe a statically defined worker and a runtime-created worker. Hold the static worker behind an initialization gate and create the runtime worker inactive. Both stacks and the runtime TCB have static storage duration.

```c
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

/* Neither worker can pass its start policy before main completes setup. */
K_SEM_DEFINE(static_gate, 0, 1);
K_THREAD_STACK_DEFINE(runtime_stack, 2048);
static struct k_thread runtime_tcb;

static void static_entry(void *a, void *b, void *c)
{
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c);
    k_sem_take(&static_gate, K_FOREVER);
    for (int i = 0; i < 3; ++i) {
        printk("static worker: iteration %d\n", i);
        k_msleep(100); /* Block instead of consuming idle CPU time. */
    }
}

static void runtime_entry(void *a, void *b, void *c)
{
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c);
    for (int i = 0; i < 3; ++i) {
        printk("runtime worker: iteration %d\n", i);
        k_msleep(140);
    }
}

/* Final argument is a static start delay in milliseconds. */
K_THREAD_DEFINE(static_tid, 2048, static_entry,
                NULL, NULL, NULL, 2, 0, 0);

int main(void)
{
    /* Runtime initialization uses an already allocated stack and TCB. */
    k_tid_t runtime_tid = k_thread_create(
        &runtime_tcb, runtime_stack,
        K_THREAD_STACK_SIZEOF(runtime_stack),
        runtime_entry, NULL, NULL, NULL,
        3, 0, K_FOREVER);
    k_thread_name_set(runtime_tid, "td_runtime");
    printk("main: setup complete\n");

    k_sem_give(&static_gate); /* Release the statically defined worker. */
    k_thread_start(runtime_tid); /* Make the inactive worker eligible. */

    /* Wait for actual termination rather than an application done flag. */
    int first = k_thread_join(static_tid, K_FOREVER);
    int second = k_thread_join(runtime_tid, K_FOREVER);
    printk("main: joins returned %d and %d\n", first, second);
    return 0;
}
```

**Expected observations:** Both worker functions run without direct calls from main. Their relative timing can vary, but each prints three iterations and both joins should succeed. Returning from either entry terminates only that worker.

**Exercise:** Explain which objects exist before main and which operation initializes the runtime thread. Change its priority from 3 to 1 and predict the scheduling effect after main blocks.

### Lab 2 — Cooperative execution, yield, and sleep

Observe how a running cooperative thread delays an ordinary preemptible observer. The observer tries to wake around 20 ms, while the cooperative worker begins its CPU-bound region around 10 ms.

```c
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

static void observer(void *a, void *b, void *c)
{
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c);
    uint32_t before = k_uptime_get_32();
    k_msleep(20);
    printk("observer: requested 20 ms, elapsed %u ms\n",
           k_uptime_get_32() - before);
}

static void cooperative(void *a, void *b, void *c)
{
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c);
    k_msleep(10); /* Let the observer start its initial timed wait. */
    printk("coop: beginning CPU-bound region\n");
    k_busy_wait(80000); /* Deliberate 80 ms teaching workload. */
    printk("coop: yielding while still priority -1\n");
    k_yield(); /* No guarantee of service for priority 1 below us. */
    printk("coop: still eligible, now sleeping\n");
    k_msleep(5); /* Become unready so ordinary ready work can run. */
    printk("coop: completed\n");
}

K_THREAD_DEFINE(observer_tid, 2048, observer,
                NULL, NULL, NULL, 1, 0, 0);
K_THREAD_DEFINE(coop_tid, 2048, cooperative,
                NULL, NULL, NULL, -1, 0, 0);

int main(void)
{
    /* Main at priority 0 waits rather than competing with the observer. */
    k_thread_join(observer_tid, K_FOREVER);
    k_thread_join(coop_tid, K_FOREVER);
    printk("main: cooperative experiment finished\n");
    return 0;
}
```

**Expected observations:** Under the stated single-core assumptions, the observer typically resumes well after its requested 20 ms because the cooperative worker is executing. Yield alone does not place lower-priority preemptible work ahead of a ready cooperative thread. Printing and tick granularity affect the measured numbers.

**Exercise:** Change the cooperative priority from -1 to 3. The observer at 1 can now preempt the worker when it becomes ready. Explain why k_busy_wait did not disable interrupts in either version.

### Lab 3 — Equal-priority time slicing

Compare two CPU-bound priority-3 workers sharing one wall-clock deadline. Avoid printing inside their hot loops. Use joins before reading their result slots.

```c
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

K_SEM_DEFINE(start_gate, 0, 2);
static uint32_t deadline;
static uint32_t results[2];
static int ids[2] = {0, 1};

static void count_work(void *arg, void *b, void *c)
{
    ARG_UNUSED(b); ARG_UNUSED(c);
    int id = *(int *)arg;
    uint32_t count = 0;
    k_sem_take(&start_gate, K_FOREVER);

    /* Signed modular difference is safe for this short interval. */
    while ((int32_t)(deadline - k_uptime_get_32()) > 0) {
        ++count;
    }
    results[id] = count; /* Only this worker writes its result slot. */
}

K_THREAD_DEFINE(a_tid, 2048, count_work,
                &ids[0], NULL, NULL, 3, 0, 0);
K_THREAD_DEFINE(b_tid, 2048, count_work,
                &ids[1], NULL, NULL, 3, 0, 0);

int main(void)
{
    deadline = k_uptime_get_32() + 600;
    k_sem_give(&start_gate);
    k_sem_give(&start_gate);
    k_thread_join(a_tid, K_FOREVER);
    k_thread_join(b_tid, K_FOREVER);
    printk("completed loop counts: A=%u, B=%u\n",
           results[0], results[1]);
    return 0;
}
```

**Expected observations:** With eligible equal-priority time slicing, both workers should normally make progress. With slicing disabled and no other source of equal-priority switching, one worker may consume nearly the whole interval and the other may record zero. Loop counts are comparative observations, not a calibrated CPU-time benchmark.

**Exercise:** Enable the fragment below and compare against a pristine no-slicing build. Then move B to priority 5 and explain why time slicing no longer guarantees it progress while A remains ready.

#### Lab 3 configuration variants

Create `timeslice.conf`:

```ini
CONFIG_TIMESLICING=y
CONFIG_TIMESLICE_SIZE=20
CONFIG_TIMESLICE_PRIORITY=3
```

Build the enabled variant:

```bash
west build -p always -b qemu_cortex_m3 . -- -DEXTRA_CONF_FILE=timeslice.conf
west build -t run
```

For the comparison, create `no_slice.conf` containing only `CONFIG_TIMESLICING=n`. A pristine build prevents the previous extra fragment from remaining selected:

```bash
west build -p always -b qemu_cortex_m3 . -- -DEXTRA_CONF_FILE=no_slice.conf
west build -t run
```

Do not include TIMESLICE_SIZE or TIMESLICE_PRIORITY requests in the no-slicing fragment while their feature is disabled. Inspect `build/zephyr/.config` in both builds.

### Lab 4 — Mutex priority inheritance

Create a controlled H/M/L ordering. Main first waits until the low-priority worker owns the mutex, then releases the medium and high workers together. The intentionally long protected workload exists only to expose scheduling behavior.

```c
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

K_MUTEX_DEFINE(resource_lock);
K_SEM_DEFINE(low_gate, 0, 1);
K_SEM_DEFINE(owner_ready, 0, 1);
K_SEM_DEFINE(medium_gate, 0, 1);
K_SEM_DEFINE(high_gate, 0, 1);

static void low_worker(void *a, void *b, void *c)
{
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c);
    k_sem_take(&low_gate, K_FOREVER);
    int ret = k_mutex_lock(&resource_lock, K_FOREVER);
    if (ret != 0) {
        printk("low: lock failed %d\n", ret);
        return;
    }
    k_sem_give(&owner_ready); /* Main at priority 0 can run now. */

    printk("low: effective priority while owning = %d\n",
           k_thread_priority_get(k_current_get()));
    k_busy_wait(60000); /* Deliberate long hold for the experiment. */
    k_mutex_unlock(&resource_lock);
    printk("low: priority after release = %d\n",
           k_thread_priority_get(k_current_get()));
}

static void medium_worker(void *a, void *b, void *c)
{
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c);
    k_sem_take(&medium_gate, K_FOREVER);
    printk("medium: starting CPU workload\n");
    k_busy_wait(60000);
    printk("medium: finished\n");
}

static void high_worker(void *a, void *b, void *c)
{
    ARG_UNUSED(a); ARG_UNUSED(b); ARG_UNUSED(c);
    k_sem_take(&high_gate, K_FOREVER);
    uint32_t start = k_uptime_get_32();
    printk("high: attempting resource\n");
    int ret = k_mutex_lock(&resource_lock, K_FOREVER);
    if (ret == 0) {
        printk("high: acquired after %u ms\n",
               k_uptime_get_32() - start);
        k_mutex_unlock(&resource_lock);
    } else {
        printk("high: lock failed %d\n", ret);
    }
}

K_THREAD_DEFINE(low_tid, 2048, low_worker,
                NULL, NULL, NULL, 6, 0, 0);
K_THREAD_DEFINE(medium_tid, 2048, medium_worker,
                NULL, NULL, NULL, 3, 0, 0);
K_THREAD_DEFINE(high_tid, 2048, high_worker,
                NULL, NULL, NULL, 1, 0, 0);

int main(void)
{
    k_sem_give(&low_gate);
    k_sem_take(&owner_ready, K_FOREVER);
    k_sem_give(&medium_gate);
    k_sem_give(&high_gate);

    /* Joining blocks main so the H/M/L scheduling can unfold. */
    k_thread_join(high_tid, K_FOREVER);
    k_thread_join(medium_tid, K_FOREVER);
    k_thread_join(low_tid, K_FOREVER);
    printk("main: inheritance experiment finished\n");
    return 0;
}
```

**Expected observations:** With inheritance allowed by the final configuration, H blocks and L should temporarily acquire H's urgency so it can run before M and release the mutex. After release L eventually prints its restored priority. Console output can alter delays; do not interpret a particular millisecond value as a guarantee.

**Exercise:** Predict the order with a binary semaphore used as the resource instead of the mutex, making a separate source variant. Explain why ownership and inheritance disappear. Do not apply a thread priority change during inheritance as a shortcut.

### Lab 5 — System workqueue with event counting

Preserve the quantity of ten synthetic events independently from the scheduling identity of one work item. This producer runs in thread context; Day 5 adapts the handoff to a real ISR.

```c
#include <zephyr/kernel.h>
#include <zephyr/sys/atomic.h>
#include <zephyr/sys/printk.h>

static atomic_t pending_events;
static atomic_t processed_events;
static struct k_work_sync report_sync;

static void report_handler(struct k_work *work)
{
    ARG_UNUSED(work);
    /* Atomically claim the count accumulated so far. */
    atomic_val_t batch = atomic_set(&pending_events, 0);
    if (batch > 0) {
        atomic_add(&processed_events, batch);
        printk("worker: handled batch of %ld events\n", (long)batch);
    }
}

K_WORK_DEFINE(report_work, report_handler);

int main(void)
{
    for (int i = 0; i < 10; ++i) {
        atomic_inc(&pending_events); /* Event count lives separately. */
        int ret = k_work_submit(&report_work);
        if (ret < 0) {
            printk("submission failed %d\n", ret);
            return 0;
        }
    }

    /* Producer is finished before synchronizing with the worker. */
    k_work_flush(&report_work, &report_sync);
    printk("total processed: %ld\n", (long)atomic_get(&processed_events));
    return 0;
}
```

**Expected observations:** With main at priority 0 and the configured system worker at 4, the ten events can accumulate before the worker runs. The count should reach ten although the handler need not run ten times. The counter preserves quantity only; distinct event payloads need a queue or ring buffer.

**Exercise:** Insert a 10 ms sleep after each submission. Compare batch sizes while keeping the final count. Explain why testing k_work_is_pending before every submit adds a race rather than preserving events.

### Lab 6 — Blocking and custom queue isolation

Observe a slow handler delaying another handler on its own queue, while a system-queue probe can run independently. The long sleep is a deliberate teaching fault, not recommended shared-queue design.

```c
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

K_THREAD_STACK_DEFINE(slow_queue_stack, 2048);
static struct k_work_q slow_queue;
K_SEM_DEFINE(slow_started, 0, 1);
static struct k_work_sync slow_sync;
static struct k_work_sync fast_sync;
static struct k_work_sync probe_sync;

static void slow_handler(struct k_work *work)
{
    ARG_UNUSED(work);
    printk("custom queue: slow handler starts\n");
    k_sem_give(&slow_started);
    k_msleep(200); /* Blocks this worker, including its later items. */
    printk("custom queue: slow handler ends\n");
}

static void fast_handler(struct k_work *work)
{
    ARG_UNUSED(work);
    printk("custom queue: fast handler finally executes\n");
}

static void probe_handler(struct k_work *work)
{
    ARG_UNUSED(work);
    printk("system queue: independent probe executes\n");
}

K_WORK_DEFINE(slow_work, slow_handler);
K_WORK_DEFINE(fast_work, fast_handler);
K_WORK_DEFINE(probe_work, probe_handler);

int main(void)
{
    k_work_queue_init(&slow_queue);
    k_work_queue_start(&slow_queue, slow_queue_stack,
                      K_THREAD_STACK_SIZEOF(slow_queue_stack), 4, NULL);
    int ret = k_work_submit_to_queue(&slow_queue, &slow_work);
    if (ret < 0) {
        printk("slow submission failed %d\n", ret);
        return 0;
    }
    k_sem_take(&slow_started, K_FOREVER);

    ret = k_work_submit_to_queue(&slow_queue, &fast_work);
    if (ret < 0) {
        printk("fast submission failed %d\n", ret);
        return 0;
    }
    ret = k_work_submit(&probe_work);
    if (ret < 0) {
        printk("probe submission failed %d\n", ret);
        return 0;
    }

    k_work_flush(&slow_work, &slow_sync);
    k_work_flush(&fast_work, &fast_sync);
    k_work_flush(&probe_work, &probe_sync);
    printk("main: both queues finished their demonstration\n");
    return 0;
}
```

**Expected observations:** The fast item on the custom queue executes after that queue's slow handler returns. The system-queue probe can execute while the custom worker sleeps. Work objects, stack, and queue remain valid after main returns because they have static storage duration.

**Exercise:** Move both fast_work and probe_work to the slow queue and predict their latency. Then replace the sleeping workload with bounded state-machine steps to improve queue responsiveness.

### Lab 7 — First-event scheduling and last-event debounce

Compare two 150 ms delayed actions during four synthetic events about 30 ms apart. One preserves the first pending deadline; the other restarts after every event.

```c
#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>

static uint32_t begin_ms;
static struct k_work_sync first_sync;
static struct k_work_sync last_sync;

static void first_handler(struct k_work *work)
{
    ARG_UNUSED(work);
    printk("first-event policy ran at about %u ms\n",
           k_uptime_get_32() - begin_ms);
}

static void last_handler(struct k_work *work)
{
    ARG_UNUSED(work);
    printk("last-event policy ran at about %u ms\n",
           k_uptime_get_32() - begin_ms);
}

K_WORK_DELAYABLE_DEFINE(first_work, first_handler);
K_WORK_DELAYABLE_DEFINE(last_work, last_handler);

int main(void)
{
    begin_ms = k_uptime_get_32();
    for (int i = 0; i < 4; ++i) {
        int first = k_work_schedule(&first_work, K_MSEC(150));
        int last = k_work_reschedule(&last_work, K_MSEC(150));
        if (first < 0 || last < 0) {
            printk("schedule failure: %d, %d\n", first, last);
            break;
        }
        k_msleep(30);
    }

    /* Observe both callbacks under a light teaching workload. */
    k_msleep(300);

    /* Producers have stopped. Synchronize before leaving the example. */
    k_work_cancel_delayable_sync(&first_work, &first_sync);
    k_work_cancel_delayable_sync(&last_work, &last_sync);
    printk("main: delayed actions are idle\n");
    return 0;
}
```

**Expected observations:** Under a lightly loaded system, expect first-policy eligibility near 150 ms and last-policy eligibility near 240 ms, with actual execution at or after eligibility. These are predictions, not timing measurements from this session.

**Exercise:** Add a long handler ahead of the delayed items and explain why their start time slips. For real debounce, propose a synchronized timestamp or generation check that rejects a stale decision when a new edge arrives.

## 13. Capstone design exercise

### Synthetic monitoring pipeline

Build a console-based monitoring application before connecting real hardware. The acquisition routine generates a monotonically increasing sample identifier and a synthetic value. A processing stage computes a threshold decision. A deferred report summarizes recent progress. Avoid putting blocking communications into a time-sensitive acquisition loop.

| Activity | Proposed context | Release policy | Design reason |
|---|---|---|---|
| Synthetic acquisition | Preemptible thread, priority 2 | About every 100 ms | Independent sampling loop |
| Sample processing | Preemptible thread, priority 3 | Wait for sample availability | Avoid polling when no input exists |
| Short report | Work item on a compatible queue | On accumulated report request | Reuse a worker for bounded deferred action |
| Configuration persistence | Delayable work | After configuration quiet time | Combine repeated updates |
| Health observation | Preemptible thread, priority 5 | About every 500 ms | Observe progress without dominating acquisition |

These priorities and intervals are design assumptions for the exercise, not a validated real-time schedule. A semaphore can signal availability, but a message queue or ring buffer is required when preserving every sample and its payload. Day 4 develops that transport in detail.

```mermaid
flowchart TD
    A["Synthetic acquisition thread"] --> Q["Bounded sample storage"]
    Q --> P["Processing thread"]
    P --> R["Deferred report"]
    C["Configuration updates"] --> D["Delayable persistence"]
    H["Health thread"] -. observes progress .-> A
    H -. observes progress .-> P
```

### Acceptance criteria

1. Acquisition and processing block or sleep appropriately rather than spinning while idle.
2. Each sample has an identifier, and the application detects gaps or queue-full conditions.
3. A deliberately slow report cannot stop acquisition merely because it shares a serial workqueue with it.
4. The application records requested release time and actual start time for a chosen activity.
5. Configuration persistence uses a documented first-event or last-event policy.
6. Shutdown stops producers before synchronizing and releasing worker-owned payloads.

**Design discussion:** If reports take longer than their arrival interval, priority changes alone do not solve overload. Choose bounded buffering, backpressure, aggregation, or dropping with explicit counters. Explain which information can be lost and why that policy is acceptable.

## 14. Debugging, assessment, and answer key

### 14.1 Diagnose the state before changing priority

| Symptom | Plausible cause | Useful evidence |
|---|---|---|
| Worker never prints | Never started, waiting gate, wrong entry, stack fault | Start policy, debugger, console, fault logs |
| Ready worker makes no progress | More urgent ready work or cooperative CPU hold | Priorities, timestamps, scheduler trace |
| Equal-priority worker starves | Time slicing off or exempt, no blocking/yield | Final TIMESLICING settings and hot loop |
| Worker wakes late | Ready is delayed by scheduling or interrupts | Requested and actual timestamps |
| Low owner delays urgent task | Resource hold and inversion | Mutex owner and waiter priorities |
| Ten submissions produce one callback | Same work identity remains queued | Separate event counter |
| Short item executes late | Earlier handler blocks the same queue | Handler start/end timestamps |
| Delayed action executes late | Queue backlog after expiry | Expiry versus handler start |
| Fault after work submission | Payload or work storage lifetime ended | Object owner and shutdown ordering |
| Race despite volatile | Missing atomic or lock protocol | Shared access paths and synchronization |

### 14.2 Configuration inspection

```bash
rg 'CONFIG_MAIN_THREAD_PRIORITY|CONFIG_NUM_.*PRIORITIES' build/zephyr/.config
rg 'CONFIG_TIMESLICING|CONFIG_TIMESLICE_' build/zephyr/.config
rg 'CONFIG_SYSTEM_WORKQUEUE_|CONFIG_PRIORITY_CEILING' build/zephyr/.config
```

Optional debugging features can include `CONFIG_THREAD_MONITOR`, `CONFIG_THREAD_STACK_INFO`, `CONFIG_INIT_STACKS`, and thread-analysis support, subject to architecture and release dependencies. Add only valid symbols for the selected checkout. Hardware stack protection, stack sentinels, and stack canaries are different mechanisms with different coverage and configuration constraints.

If using thread names, `CONFIG_THREAD_NAME=y` makes diagnostic naming useful. A name does not alter scheduling. Inspect final configuration rather than trusting a source assignment that dependencies might reject.

### 14.3 Common misconceptions

| Claim | Correction |
|---|---|
| Every worker must be called by main | The scheduler enters registered thread contexts |
| Runtime creation always uses malloc | Stack and TCB can be static |
| Priority 10 is more urgent than 2 | Lower numerical value is more urgent |
| Cooperative means interrupts cannot occur | Interrupts still execute |
| Yield lets every lower-priority thread run | Yield only offers service ahead of the caller to eligible equal/higher priorities |
| Time slicing fixes every starvation case | It applies to eligible equal-priority preemptible threads |
| Sleeping guarantees an exact resume instant | Timeout expiry makes the thread ready |
| Priority inheritance solves deadlock | It addresses a form of inversion, not circular wait |
| A work item is an event queue | Repeated submissions can coalesce |
| A sleeping handler allows the next item on its queue | The same worker must finish that handler first |
| Cancel means the handler is already gone | Async cancellation does not synchronize completion |
| Pending-state snapshots are synchronization | Their value can become stale immediately |

### 14.4 Knowledge check

1. Why can a static thread print before main finishes initialization?
2. Which memory does `k_thread_create()` require when its stack and TCB are statically allocated?
3. Which ordinary priority is more urgent: -1, 0, or 3?
4. Does a running cooperative thread at -1 immediately lose the CPU when an ordinary cooperative thread at -2 becomes ready?
5. Does `k_yield()` at priority 2 guarantee progress for a ready priority-5 worker?
6. Which workers are eligible when TIMESLICE_PRIORITY is 3: priorities 1, 3, or 5?
7. Can hardware interrupts occur during `k_busy_wait()`?
8. Why can priority inheritance help a high-priority waiter indirectly?
9. Why is a binary semaphore not identical to a mutex for this purpose?
10. Can ten submits of the same queued work object represent ten distinct messages?
11. What changes when a work handler sleeps for 200 ms?
12. Which API suits a quiet period measured from the latest event?
13. Does the delay guarantee immediate handler execution at expiry?
14. What must happen before freeing a payload shared with a cancelled work item?
15. Why should you join a thread before reusing its stack?

### 14.5 Answer key

| Question | Answer |
|---:|---|
| 1 | It is an independent ready context, and scheduling can select it before application initialization completes. Gate it explicitly. |
| 2 | A valid persistent stack object and a valid TCB, with the appropriate Zephyr stack size/alignment requirements. Heap allocation is not mandatory. |
| 3 | -1, under the ordinary priority classes used here. |
| 4 | No. Ordinary cooperative execution is not preempted merely by making another ordinary thread ready. Meta-IRQ is a specialized exception excluded here. |
| 5 | No. It remains more urgent than the priority-5 worker. |
| 6 | Priorities 3 and 5, when equal-priority peers are ready and other eligibility requirements hold. Priority 1 is exempt. |
| 7 | Yes, unless a separate mechanism has masked them. A preemptible busy waiter can also be preempted. |
| 8 | The lower-priority resource owner can inherit urgency and release the resource before medium-priority interference extends the wait. |
| 9 | A mutex tracks ownership and supports mutex priority inheritance. A semaphore is a different synchronization abstraction. |
| 10 | No. Preserve messages in a payload queue or use a count when only quantity matters. |
| 11 | Other CPU work can run, but later items on that same serial worker wait until the handler returns. |
| 12 | `k_work_reschedule()` for the pending timeout, plus appropriate state checks for real debounce races. |
| 13 | No. The item becomes eligible for submission, then waits for queue and scheduler service. |
| 14 | Stop/gate producers and synchronize with all outstanding users using the proper completion or cancellation operation. |
| 15 | An application-level done signal may precede actual kernel termination; join establishes the lifecycle boundary. |

### 14.6 Instructor completion rubric

| Skill | Evidence of understanding |
|---|---|
| Thread creation | Shows stack, TCB, entry, start policy, and valid argument lifetime |
| Scheduler reasoning | Predicts relative execution using readiness, class, and priority |
| Timing reasoning | Separates timeout expiry, ready state, and actual execution |
| Inheritance | Explains the H/M/L example without claiming deadlock prevention |
| Workqueue design | Separates deferred notification from stored event payloads |
| Shutdown | Stops producers and synchronizes before lifetime cleanup |

## 15. Official references

Use the documentation version matching your workspace. The latest pages can include behavior absent from Zephyr 4.2, particularly details of more advanced inheritance chains or thread features.

- [Zephyr 4.2 scheduling](https://docs.zephyrproject.org/4.2.0/kernel/services/scheduling/index.html)
- [Zephyr thread concepts](https://docs.zephyrproject.org/latest/kernel/services/threads/index.html)
- [Zephyr 4.2 thread APIs](https://docs.zephyrproject.org/4.2.0/doxygen/html/group__thread__apis.html)
- [Zephyr 4.2 workqueue concepts and best practices](https://docs.zephyrproject.org/4.2.0/kernel/services/threads/workqueue.html)
- [Zephyr 4.2 workqueue APIs](https://docs.zephyrproject.org/4.2.0/doxygen/html/group__workqueue__apis.html)
- [Mutex concepts and priority inheritance](https://docs.zephyrproject.org/latest/kernel/services/synchronization/mutexes.html)
- [Atomic services](https://docs.zephyrproject.org/latest/kernel/services/other/atomic.html)
- [Thread analyzer](https://docs.zephyrproject.org/latest/services/debugging/thread-analyzer.html)

---

**TechDhaba — Prashant Soni**  
Day 3 learning sequence: create an execution context, predict readiness and priority, observe scheduling, defer work safely, and verify the lifetime of every shared object.
