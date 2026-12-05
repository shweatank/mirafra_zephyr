# Sources

These primary references support the code and presentation:

- [ST RM0090, GPIO chapter](https://www.st.com/resource/en/reference_manual/rm0090-stm32f407-advanced-armbased-32bit-mcus-stmicroelectronics.pdf): register layout and GPIO behavior.
- [Zephyr v4.2.0 GPIO API](https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/gpio.h): standard API calls, common config/data and driver callbacks.
- [GPIO utilities](https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/gpio/gpio_utils.h): allowed pin-mask construction.
- [STM32F4 Discovery DTS](https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts): LED/button aliases and board mapping.
- [STM32F4 SoC DTS](https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/dts/arm/st/f4/stm32f4.dtsi): controller addresses and clock gates.
- [STM32 clock descriptors](https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/clock_control/stm32_clock_control.h): clock gate descriptor macros.
- [Zephyr modules](https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/modules.rst): out-of-tree module integration.

The PowerPoint uses the dark palette, Arial typography and code-panel layout
from the [TechDhaba Day 8 presentation](https://chatgpt.com/space/page_ee92fe39904081918bff798db78dbc3c).
The GPIO content and diagrams are newly authored. Each slide has speaker notes
with its own code/source references.
