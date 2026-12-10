# ZAudio — Multi-stream audio processing on Zephyr RTOS

Three mono PCM16 streams at 48 kHz, 480 frames per period, mixed with independent gain ramps and master gain, then duplicated to stereo. STM32F407 Discovery uses the stock I2S/DMA and CS43L22 drivers; QEMU x86 uses the simulated backend.

Current sources: stream 0 = 440 Hz tone, stream 1 = looping Flash voice, stream 2 = 860 Hz tone. Music assets are retained for future integration; SD/WAV and custom drivers are not implemented.

## Build and run

From an initialized Zephyr 4.4 workspace, in this application directory:

```sh
west build -p always -b stm32f4_disco -d build
west flash -d build -r openocd
west build -p always -b qemu_x86 -d build_qemu
west build -d build_qemu -t run
```

Shell: `audio start`, `audio gain 1 50`, `audio master 30`, `audio pause 1`, `audio resume 1`, `audio status`, `audio stop`.

## Structure

- `src/core/audio_engine.c`: initialization, lifecycle, worker creation/join and cleanup.
- `src/core/audio_engine_sources.c`: source dispatch and source-specific configuration.
- `src/core/audio_{reader,mixer,playback}_thread.c`: worker entry points and owner-specific control handling.
- `src/core/audio_engine_internal.h`: private cross-file interface.
- `src/core/`: PCM, buffer, stream and mixer primitives.
- `src/sources/`, `src/backends/`, `src/ctl/`, `src/shell/`: source implementations, output backends, command queues and shell.
- `assets/`, `scripts/`, `src/assets/`: original audio, generation tools and compiled voice asset.
- `tests/`: existing standalone validation entry points, not Ztest suites.
- `docs/`: original project specification and design notes (historical; may describe deferred features).

## Validation entry points

Use a separate build directory and select the test instead of editing main.c:

```sh
west build -p always -b qemu_x86 -d build_unit -- -DZAUDIO_ENTRY=tests/validation_main.c
west build -d build_unit -t run
west build -p always -b qemu_x86 -d build_integration -- -DZAUDIO_ENTRY=tests/engine_integration_validation.c
west build -d build_integration -t run
west build -p always -b stm32f4_disco -d build_hwtest -- -DZAUDIO_ENTRY=tests/runtime_control_validation.c
west flash -d build_hwtest -r openocd
```

The other entry points are `tests/simulated_backend_validation.c` (QEMU) and `tests/hardware_playback_validation.c` (STM32 or QEMU). Tests were retained, and the old buffer API in validation_main.c was migrated; rerun them before relying on results. The refactored firmware has not been built or flashed in the delivery environment.

## Refactor notes

Worker code moved out of engine; shared logging module retained. Removed unused Q15, WAV/DSP placeholders, empty driver directories, generated builds, dead comments and unused application Kconfig options (fixed format remains in headers). Removed unimplemented SOURCE_WAV and empty engine pause/resume stubs; stream pause/resume remains supported. Restored stopped-state master gain setter (main requests 0.3, previously ignored), corrected maximum stream ID to 2, preserved unexpected reader errors during shutdown, and moved control queue purge after successful joins. No stock driver modifications. Known DMA burst fallback warnings remain deferred. Lifecycle calls still require serialization; full error recovery and profiling are future work.
