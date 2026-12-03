# Line 1: Build in an isolated directory using the selected board.
# Line 2: Flash the image from this build directory.
west build -p always -d build/uart -b frdm_rw612/rw612 ./uart_poll
west flash -d build/uart
