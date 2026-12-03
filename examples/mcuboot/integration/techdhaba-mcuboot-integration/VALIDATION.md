# Validation — 5 November 2026

Executed in the authoring environment:

- `python3 -m unittest discover -s tests -v`: **12 tests passed**.
- `python3 -m compileall -q tools multi_image`: passed.
- `tools/labctl.py --dry-run activate` with a syntactically valid fixture hash: printed TEST then RESET; no device calls performed.
- Experiment directory count: **10**.
- Python source syntax and absence of PEM files in source tree: passed.
- Zephyr 4.2.0 source inspected for shell SMP, MCUboot modes/signing version, image manager dependencies, settings backend, flash writer and image-check structures.

Not executed:

- Zephyr configuration/build/link: CMake, west, ARM Zephyr SDK and a Zephyr checkout are absent.
- Hardware upload, signature rejection, Bluetooth discovery, swap/revert, NVS persistence, relay operation or dual-image boot.
- GitHub Actions: workflow is provided; it has not run remotely.

Reference board is nRF52840 DK, not an unspecified NXP board. Experiments 06 and 10 require user hardware/platform integration. Custom downloader is restricted to the reference MOVE-swap geometry. Multi-image module deliberately reports partial states and leaves recovery reconciliation to the platform; it is not a finished atomic update transaction.
