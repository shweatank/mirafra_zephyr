# Run the test scenario with Twister

Ztest contains the actual assertions. Twister discovers the scenario, selects
the platform, builds it and orchestrates execution.

From an initialized v4.2.0 workspace, install the test dependencies described by
that release's testing guide. Set TD_REPO to this repository's absolute path.

```sh
west twister -T "$TD_REPO/training/37-testing/examples/practical" \
  -p native_sim/native/64 --inline-logs -O twister-out/td-policy
```

Alternatively invoke the release's script explicitly:

```sh
python "$ZEPHYR_BASE/scripts/twister" \
  -T "$TD_REPO/training/37-testing/examples/practical" \
  -p native_sim/native/64 --inline-logs -O twister-out/td-policy
```

Inspect the selected scenario, build logs, execution report and six assertions.
`testcase.yaml` in the practical project permits native_sim/native/64 and
qemu_cortex_m3. The minimal reused suite's original Twister selection permits
qemu_cortex_m3; its native binary was built and run directly in this delivery.

To test a solution, replace -T with its complete `reference/` path. To test a
learner project, use its `starter/` path after the intended changes.

The current delivery report distinguishes direct Ztest execution from Twister
orchestration. It does not claim the above Twister command was executed here.
