# Line 1: Search the named source or generated artifact for evidence.
# Line 2: Search the named source or generated artifact for evidence.
# Line 3: Search the named source or generated artifact for evidence.
rg -n 'techdhaba,tmp102-training' build/td_tmp102/zephyr/zephyr.dts
rg -n 'CONFIG_TD_TMP102=y' build/td_tmp102/zephyr/.config
rg -n 'td_tmp102.c' build/td_tmp102/compile_commands.json
