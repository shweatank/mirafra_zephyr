# Line 1: Print the root of the active Zephyr workspace.
# Line 2: Find the board targets provided by this checkout.
# Line 3: Build in an isolated directory using the selected board.
# Line 4: Continue the command with its board, path or search arguments.
# Line 5: Flash the image from this build directory.
west topdir
west boards | rg frdm_rw612
west build -p always -d build/hello \
  -b frdm_rw612/rw612 samples/hello_world
west flash -d build/hello
