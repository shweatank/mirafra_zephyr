# Line 1: Search the named source or generated artifact for evidence.
# Line 2: Continue the command with its board, path or search arguments.
# Line 3: Search the named source or generated artifact for evidence.
# Line 4: Continue the command with its board, path or search arguments.
# Line 5: Search the named source or generated artifact for evidence.
# Line 6: Continue the command with its board, path or search arguments.
rg -n 'ambient-temp|temperature@48|status' \
  build/temp/zephyr/zephyr.dts
rg -n 'ambient_temp|tmp102_training' \
  build/temp/zephyr/include/generated/zephyr/devicetree_generated.h
rg -n 'CONFIG_I2C|CONFIG_SENSOR|CONFIG_TD_TMP102' \
  build/temp/zephyr/.config
