# Day 8 validation record

Recorded **2 December 2026**. Baseline: Zephyr **v4.2.0**, commit
`413b789deb391d3a37d06b463288a5fe765ee57e`, Linux x86-64, host GCC,
`native_sim/native/64`.

## Executed checks

| Check | Actual result |
| --- | --- |
| All 12 default applications | Independently built and executed; all exited 0 at the configured simulator stop time. |
| Driver Ztest suite | 6 passed, 0 failed, 0 skipped; executed the native binary directly. |
| Policy Ztest suite | 6 passed, 0 failed, 0 skipped; executed the native binary directly. |
| Portable production helpers | Host GCC with `-std=c11 -Wall -Wextra -Werror -fsanitize=undefined`; assertions passed. |
| Manifest tool | Valid package verified; modified-file and unsafe-path checks rejected bad input. |
| Python and source map | Python syntax checked; all 31 code/command slide mappings resolve to files. |
| App 09 with `fatal.conf` | Built successfully; the explicit `k_panic()` path terminated native simulation with exit 1 and `Exiting due to fatal error` at `fault_site`. This is the intended fatal result. |
| Editable PowerPoint | 76 slides, 76 speaker-note parts and 19 native editable tables; ZIP/XML integrity passed. Every slide rendered and visually reviewed. |

Machine-readable build/run output is retained in
[validation/native-results.json](validation/native-results.json). The intentional
fatal result is separate from the 12 successful default application runs:
[validation/fatal-run.txt](validation/fatal-run.txt).

## Observed application behavior

| Application | Observed result |
| --- | --- |
| 01 custom driver | Two instances returned 42 and 17 independently. |
| 02 GPIO/deferred work | Ten injected edges retained; pending count zero after processing. |
| 03 slab/FIFO | Twelve items consumed; all four pool blocks free afterward. |
| 04 ring/parser | Fragmented frame decoded to length 2 and sample 42. |
| 05 configuration snapshot | Valid update accepted; invalid update returned `-EINVAL`; snapshot remained valid. |
| 06 retry policy | Two `-EIO` results followed by success on attempt 3. |
| 07 queue timing | Twenty samples collected; native cycle deltas were zero. This is not an MCU latency result. |
| 08 diagnostics | Named worker logs and successful stack query produced. The native stack value is not a target stack budget. |
| 09 safe default | Guidance printed; fatal injection disabled. |
| 10 runtime PM | Three reads returned 42; software device state reported suspended after each balanced operation. |
| 11 supervision | Feed decision changed to withheld after the synthetic worker stopped making progress. No physical watchdog was enabled. |
| 12 capstone | Ten readings delivered; final errors 0 and dropped 0. |

The driver tests also cover readiness, invalid output pointers, independent
instances, injected I2C error/output preservation, subsequent recovery, and PM
balance after a failed read. Policy tests cover fragmented frames, bad checksums,
oversized length, retry limits, heartbeat counter wrap, and invalid configuration.

## Reproduce

Follow [SETUP.md](SETUP.md) for the release-pinned workspace, dependencies and
exact commands. `tools/build_native.py --run` rebuilds all 12 applications and
both suites. `tools/run_host_checks.py` checks the portable helpers, manifest and
slide map. Returning from application `main()` leaves the kernel running; the
native `-stop_at=3` option provides a defined simulation endpoint.

The direct Ztest binaries were used for the recorded results. The Day 8 Twister
launcher was not run: this environment previously rejected Twister's local
multiprocessing socket. A Twister command and testcase definitions are supplied
for a normal development host. No Twister report is claimed here.

## Remaining target validation

No STM32F407 or FRDM-RW612 board was attached. No physical bus transaction,
interrupt latency, DMA/cache behavior, power-rail action, real watchdog reset,
probe/GDB session, or coredump capture/decoding was validated. The optional
thread-analyzer and coredump fragments need a supported target; Zephyr 4.2's
thread analyzer excludes `ARCH_POSIX`.

The register protocol and emulator are synthetic training devices. The PM callback
models software state without controlling a physical rail. Adapt the protocol,
bus, pinctrl, locking, power actions and failure policy to the real peripheral,
then collect the board evidence described in the labs. These are training
applications with a tested native route, not a product certification claim.
