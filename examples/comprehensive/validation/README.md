# What was actually validated
Zephyr tag v4.2.0 resolves to 413b789deb391d3a37d06b463288a5fe765ee57e.
22 projects configured and compiled using host GCC and native_sim/native/64. 21 produced expected normal outputs; the deliberate debug assertion produced its expected fatal exit. All three alarm ztest cases passed. Native build/console logs and output checks are included.
No QEMU run or physical hardware, radio, flash, signed update, power, Rust or final combined hardware capstone was executed. The other 9 C projects have source/package checks, not build/run certification. Upstream lab paths and API identifiers were verified in the pinned source; their target builds were not performed.
Coverage_Audit.csv maps all 235 entries to explanation, illustrative example, related implementation and presentation slide. Coverage of written material is not runtime test coverage.
