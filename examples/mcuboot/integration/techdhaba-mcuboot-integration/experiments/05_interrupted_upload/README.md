# Interrupt and restart an upload

Run commands from repository root. See root README for signing, provisioning and transport prerequisites.


Start on a confirmed App1, with no pending upgrade and no unconfirmed trial. Choose an App2 transfer long enough to interrupt:

```bash
python3 tools/labctl.py interrupt build-app2/firmware/zephyr/zephyr.signed.bin --after 0.5
python3 tools/labctl.py reset
python3 tools/labctl.py list
```

The script terminates the host uploader, never sends test or confirmation, and reports failure to demonstrate interruption if the process exits before the deadline. Verify the server has quiesced after cancellation before issuing reset. Reset must leave App1 active. Then re-upload from the start and complete normal test/accept flow. MCUmgr may support resume; this experiment does not pretend the host-process offset is a persistent resume checkpoint.

Acceptance: incomplete transfer is never activated and a fresh complete upload can succeed. For deterministic byte-count interruption use experiment 09 custom uploader with `--stop-after 1024`, then `lab reset`. Timing alone does not establish exactly how many bytes reached flash.

## Evidence

Copy docs/EVIDENCE_TEMPLATE.md to an untracked evidence/ file; record actual observations.
