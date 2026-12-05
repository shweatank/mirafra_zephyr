zephyr_library()
zephyr_library_sources_ifdef(CONFIG_TD_POLICY src/td_policy.c)
zephyr_include_directories(include)
