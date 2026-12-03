# Line 1: Build in an isolated directory using the selected board.
# Line 2: Continue the command with its board, path or search arguments.
# Line 3: Pass this exact overlay list to CMake.
# Line 4: Flash the image from this build directory.
west build -p always -d build/td_tmp102 \
  -b frdm_rw612/rw612 /path/to/td_tmp102_app -- \
  -DDTC_OVERLAY_FILE=/path/to/td_tmp102_app/app.overlay
west flash -d build/td_tmp102
