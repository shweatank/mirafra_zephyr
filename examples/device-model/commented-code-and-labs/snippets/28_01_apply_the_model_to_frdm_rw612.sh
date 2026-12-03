# Line 1: Search the named source or generated artifact for evidence.
# Line 2: Continue the command with its board, path or search arguments.
# Line 3: Search the named source or generated artifact for evidence.
# Line 4: Continue the command with its board, path or search arguments.
rg -n 'aliases|chosen|led0|sw0|uart|i2c' \
  boards/nxp/frdm_rw612
rg -n 'gpio|pinctrl|flexcomm' \
  boards/nxp/frdm_rw612
