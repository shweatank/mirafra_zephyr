# Power interruption during swap

Run commands from repository root. See root README for signing, provisioning and transport prerequisites.


Use a recoverable lab board with an external power relay that actually removes MCU power, including USB/debug power paths. Upload and mark App2 for Test **without resetting yet**. The helper resets, waits, cuts power, restores it, and leaves evidence collection to you.

```bash
# Plan only: replace executable names with your actual relay driver.
python3 tools/power_fault.py --off-command '["relayctl","off"]' --on-command '["relayctl","on"]' --delay-ms 100
# Append --arm only when the configured fixture is ready to execute the cut.
```

The off/on commands are JSON argument arrays, never evaluated as shell strings. Restore is attempted in a finally block even if the off command fails. Relay tools are hardware-specific and are not included. Delay starts after host reset returns; this is not cycle-accurate and might miss the swap. Use boot log/GPIO instrumentation to establish fault placement; repeat with different measured delays.

Acceptance: MCUboot resumes or recovers according to the selected algorithm and boots valid firmware; configuration remains readable. Record each result, including failed cuts. There is no universal power-loss guarantee for all flash drivers or modes.

## Evidence

Copy docs/EVIDENCE_TEMPLATE.md to an untracked evidence/ file; record actual observations.
