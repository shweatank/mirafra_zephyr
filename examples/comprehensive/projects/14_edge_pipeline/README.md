# Edge AI data pipeline - model-free starter

## Objective
Build a bounded synthetic sensor-to-feature-to-decision pipeline before adding a trained model.

## Target and prerequisites
QEMU. Reference: Zephyr v4.2.0. Hardware baseline: nRF52840 DK unless overridden. No physical execution was performed by the author.

## Concepts
- This starter is a deterministic classifier, not trained ML inference.
- Data acquisition, windowing, features and inference should have explicit interfaces.
- A real model needs training data, exported operators, tensor arena sizing and held-out evaluation.

## Build and run
Run from the extracted pack root inside an activated Zephyr workspace.
```sh
west build -p always -b qemu_cortex_m3 projects/14_edge_pipeline -d build/14_edge_pipeline
west build -d build/14_edge_pipeline -t run
```

The entire input is synthetic. No TFLM runtime, trained weights, microphones or accuracy claims are bundled. Replace only the decision stage after selecting and validating an actual inference integration.

## Expected behavior (not a captured result)
Alternating QUIET and ACTIVE decisions from known synthetic energy values.

## Experiment and acceptance criteria
Verify energy=4 and energy=400. Add a real model adapter, measure RAM/latency on the target and evaluate held-out data. Do not report rule accuracy as ML accuracy.

## Reference
https://docs.zephyrproject.org/4.2.0/samples/modules/tflite-micro/hello_world/README.html

## Native validation in this expanded edition
This project compiled and executed on native_sim/native/64 against v4.2.0. See ../../validation/14_edge_pipeline_console.txt for actual output. This does not certify its QEMU or physical-board behavior.

