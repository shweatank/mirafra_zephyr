# Zephyr examples with comments on every C line

Open ../Zephyr_Commented_Code_Guide.md in the archive for the complete walkthrough.
Each numbered folder contains one independent application and its own README.
Use Zephyr v4.5.0, SDK 1.0.1 and the environment from the course presentation.
Each nonblank C source line is commented. Configuration comments sit above
their settings, and CMake comments follow each statement.

Examples 02, 04 and 06 require STM32F407 hardware. The other examples use
qemu_cortex_m3 by default. Example 10 also supports the board with an optional
LED. Example 06 needs an external TMP117 breakout wired as its README describes.

Commands were reviewed and checked for shell syntax. No application was
cross-compiled, run in QEMU or tested on a physical board in this session.
