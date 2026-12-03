# Compile and export this library only when its feature is selected.
if(CONFIG_TD_UTILS)
  # Create a Zephyr-managed library target.
  zephyr_library()
  # Add the implementation to that library.
  zephyr_library_sources(src/td_utils.c)
  # Publish the interface to all Zephyr targets.
  zephyr_include_directories(include)
endif()
