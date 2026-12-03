# Assessments and practical checkpoints

## 1. Introduction And Architecture
Does returning from main stop Zephyr?

Answer: No. Main is a thread; other active threads and interrupts can continue.

Practical: run the related project, deliberately introduce a relevant failure, then justify recovery using ownership, timing and return-value evidence.

## 2. Development Environment
Why can the same source fail after switching a board?

Answer: Cached board state, incompatible configuration or different devicetree hardware may be responsible; rebuild pristine and inspect the resolved configuration.

Practical: run the related project, deliberately introduce a relevant failure, then justify recovery using ownership, timing and return-value evidence.

## 3. Build System And Configuration
Why is select dangerous?

Answer: It can force a symbol without satisfying that symbol's dependencies. Prefer proper dependencies/defaults unless the selected symbol is designed for this use.

Practical: run the related project, deliberately introduce a relevant failure, then justify recovery using ownership, timing and return-value evidence.

## 4. Devicetree
Does status="okay" guarantee device_is_ready?

Answer: No. The driver may not be enabled or linked, or its initialization can fail.

Practical: run the related project, deliberately introduce a relevant failure, then justify recovery using ownership, timing and return-value evidence.

## 5. Boot And Initialization
Can an early init routine sleep?

Answer: Do not assume scheduling/blocking services are available there. Choose the documented initialization level and keep early setup bounded.

Practical: run the related project, deliberately introduce a relevant failure, then justify recovery using ownership, timing and return-value evidence.

## 6. Threads And Scheduling
Does time slicing solve starvation?

Answer: Not generally. It applies to eligible peers and does not make a low-priority thread run while a higher-priority thread remains ready.

Practical: run the related project, deliberately introduce a relevant failure, then justify recovery using ownership, timing and return-value evidence.

## 7. Synchronization
Why must a condition wait use a predicate loop?

Answer: The predicate can change before the waiter reacquires the mutex. Recheck state under the mutex rather than assuming notification guarantees it.

Practical: run the related project, deliberately introduce a relevant failure, then justify recovery using ownership, timing and return-value evidence.

## 8. Data Exchange And Shared Memory
What does a FIFO put copy?

Answer: It queues an item pointer using its reserved linkage word. It does not copy the application payload like a message queue.

Practical: run the related project, deliberately introduce a relevant failure, then justify recovery using ownership, timing and return-value evidence.

## 9. Timing And Deferred Execution
Does one k_work submit guarantee one future callback?

Answer: No. Submissions can coalesce while an item is already queued; use a queue/counter for multiplicity.

Practical: run the related project, deliberately introduce a relevant failure, then justify recovery using ownership, timing and return-value evidence.

## 10. Interrupts And Dma
Does a memory barrier fix DMA cache coherency?

Answer: No. Ordering is different from moving dirty or stale cache lines; perform the target's required cache maintenance and ownership transitions.

Practical: run the related project, deliberately introduce a relevant failure, then justify recovery using ownership, timing and return-value evidence.

## 11. Memory Management And Protection
Why is packed not a general MMIO solution?

Answer: Packed fields may be unaligned and access width/semantics may violate the hardware specification. Use correctly sized register accesses and defined layouts.

Practical: run the related project, deliberately introduce a relevant failure, then justify recovery using ownership, timing and return-value evidence.

## 12. Device Model And Driver Development
Why is a node present but its device symbol missing?

Answer: The node may be disabled, lack an enabled driver implementation, or the driver source may not be included in the build.

Practical: run the related project, deliberately introduce a relevant failure, then justify recovery using ownership, timing and return-value evidence.

## 13. Peripherals
Can a console UART also be used freely by an async application?

Answer: Not safely without an ownership plan. Competing console/shell/application callbacks and buffers can conflict; use a separate UART.

Practical: run the related project, deliberately introduce a relevant failure, then justify recovery using ownership, timing and return-value evidence.

## 14. Zbus And Application Architecture
Does a normal subscriber receive a copy of every message?

Answer: No. It receives channel notifications; later reads may see newer state. Message subscribers provide copies subject to resource limits.

Practical: run the related project, deliberately introduce a relevant failure, then justify recovery using ownership, timing and return-value evidence.

## 15. Bluetooth Low Energy
Does pairing mean application commands cannot be replayed?

Answer: No. Link security is not an application command deduplication protocol. Use sequence/transaction IDs where needed.

Practical: run the related project, deliberately introduce a relevant failure, then justify recovery using ownership, timing and return-value evidence.

## 16. Networking And Connectivity
Why does a successful socket creation not prove network connectivity?

Answer: It only creates a local socket object. Link, address, routing, DNS and remote service availability are separate conditions.

Practical: run the related project, deliberately introduce a relevant failure, then justify recovery using ownership, timing and return-value evidence.

## 17. Storage And Persistence
Does a successful normal reset test prove power-loss safety?

Answer: No. Power must be interrupted during relevant write/erase/metadata stages and records validated after restart.

Practical: run the related project, deliberately introduce a relevant failure, then justify recovery using ownership, timing and return-value evidence.

## 18. Mcuboot, Sysbuild, And Firmware Updates
Why did a test image disappear after the second reset?

Answer: If it was not confirmed, the selected boot strategy may roll it back. Inspect the image state and actual MCUboot logs.

Practical: run the related project, deliberately introduce a relevant failure, then justify recovery using ownership, timing and return-value evidence.

## 19. Power Management
Does CONFIG_PM=y guarantee low current?

Answer: No. It enables a framework; actual state selection, active devices, wake constraints and board current paths still matter.

Practical: run the related project, deliberately introduce a relevant failure, then justify recovery using ownership, timing and return-value evidence.

## 20. Debugging And Observability
Why can the bug vanish in a debug build?

Answer: Optimization, memory layout, instrumentation and timing differ. Use controlled comparisons and lightweight evidence.

Practical: run the related project, deliberately introduce a relevant failure, then justify recovery using ownership, timing and return-value evidence.

## 21. Testing And Quality
Does 100% code coverage prove correctness?

Answer: No. It does not prove all requirements, interleavings, invalid inputs or hardware behaviors were exercised.

Practical: run the related project, deliberately introduce a relevant failure, then justify recovery using ownership, timing and return-value evidence.

## 22. Board Porting And Modules
Should a new board duplicate an existing SoC implementation?

Answer: Usually reuse the SoC support and describe board wiring/defaults. Add SoC work only for missing silicon support.

Practical: run the related project, deliberately introduce a relevant failure, then justify recovery using ownership, timing and return-value evidence.

## 23. Advanced And Optional Integrations
Does a safe language automatically make C FFI safe?

Answer: No. Unsafe boundaries must uphold pointer validity, lifetimes, alignment, aliasing and concurrency invariants.

Practical: run the related project, deliberately introduce a relevant failure, then justify recovery using ownership, timing and return-value evidence.

## 24. Capstone Projects
When should the watchdog be fed?

Answer: After observing progress of critical components, not merely because a high-priority timer callback is still firing.

Practical: run the related project, deliberately introduce a relevant failure, then justify recovery using ownership, timing and return-value evidence.
