# Line 1: Build in an isolated directory using the selected board.
# Line 2: Continue the command with its board, path or search arguments.
# Line 3: Pass this exact overlay list to CMake.
west build -p always -d build/lab \
  -b frdm_rw612/rw612 /path/to/app -- \
  '-DDTC_OVERLAY_FILE=base.overlay;lab.overlay'
