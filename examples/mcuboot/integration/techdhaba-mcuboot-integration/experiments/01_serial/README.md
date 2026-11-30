# Serial test, acceptance and revert

Run commands from repository root. See root README for signing, provisioning and transport prerequisites.


Build baseline App1 and manual-confirm App2 from the root quick start. Provision App1 once. With Go mcumgr configured for `dev`:

```bash
python3 tools/labctl.py upload build-app2/firmware/zephyr/zephyr.signed.bin
python3 tools/labctl.py list
python3 tools/labctl.py activate ACTUAL_APP2_HASH
```

`activate` performs test then reset, stopping if the test command fails. It does not upload. After reset inspect `lab status`. Expect App2 and unconfirmed state. First demonstrate rollback with `lab reset`. Re-upload, activate again, inspect health and issue `lab confirm`; another reset must keep App2. Reprovision the baseline only if preparing an independent experiment and preserving configuration is not under test.

Acceptance: App2 trial boots; reset without confirmation returns App1; confirmed App2 survives reset. The `fail` profile automates rejection after eight seconds. Observe actual MCUboot logs, not just a successful host command.

## Evidence

Copy docs/EVIDENCE_TEMPLATE.md to an untracked evidence/ file; record actual observations.
