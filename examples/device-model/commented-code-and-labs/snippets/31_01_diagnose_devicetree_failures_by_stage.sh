# Line 1: Search the named source or generated artifact for evidence.
# Line 2: Search the named source or generated artifact for evidence.
# Line 3: Search the named source or generated artifact for evidence.
rg -n 'ambient-temp|temperature@48' build/temp/zephyr/zephyr.dts
rg -n 'CONFIG_I2C|CONFIG_SENSOR' build/temp/zephyr/.config
rg -n 'td_tmp102.c' build/temp/compile_commands.json
