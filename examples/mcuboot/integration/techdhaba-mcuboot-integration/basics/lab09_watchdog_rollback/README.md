# 09 — Watchdog resets a hung trial

Requires a watchdog0 alias and driver supporting the requested window and reset mode. Test that the watchdog does not cause a reboot loop during MCUboot swap; persistent watchdogs require bootloader feeding or board-specific handling. This lab deliberately does not feed or disable the watchdog.
