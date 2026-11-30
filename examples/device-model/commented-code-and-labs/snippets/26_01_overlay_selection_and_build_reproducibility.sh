# Line 1: Build in an isolated directory using the selected board.
# Line 2: Continue the command with its board, path or search arguments.
# Line 3: Pass this exact overlay list to CMake.
west build -p always -d build/temp \
  -b frdm_rw612/rw612 /path/to/temp_app -- \
  -DDTC_OVERLAY_FILE=/path/to/temp_app/app.overlay
