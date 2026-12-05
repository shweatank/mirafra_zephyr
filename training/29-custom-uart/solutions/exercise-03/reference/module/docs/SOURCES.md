# Primary references

The implementation was checked against the Zephyr **v4.2.0** source and ST's
STM32F407 reference manual. Follow the release-pinned source when comparing API
names. These sources describe hardware/framework contracts; the TechDhaba
driver is independently written training code.

| Source | Used for |
| --- | --- |
| [ST RM0090](https://www.st.com/resource/en/reference_manual/dm00031020-stm32f405-415-stm32f407-417-stm32f427-437-and-stm32f429-439-advanced-arm-based-32-bit-mcus-stmicroelectronics.pdf) | USART chapter: register offsets, baud division, TXE/TC, RXNE, SR/DR error clearing and ORE semantics. |
| [Zephyr F4 Discovery board](https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/boards/st/stm32f4_disco/stm32f4_disco.dts) | Clock tree, enabled USART2, PA2/PA3 pinctrl and chosen console. |
| [Official board guide](https://docs.zephyrproject.org/4.2.0/boards/st/stm32f4_disco/doc/index.html) | Wiring assumptions, board capabilities and flashing/debugging. |
| [STM32F4 SoC DTS](https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/dts/arm/st/f4/stm32f4.dtsi) | USART2 base, APB1 gate/reset and IRQ 38. |
| [Device definition API](https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/device.h) | `DEVICE_DT_INST_DEFINE`, device config/data/API and readiness. |
| [STM32 clock descriptors](https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/clock_control/stm32_clock_control.h) | `struct stm32_pclken`, `STM32_CLOCK_INFO`. |
| [Clock control API](https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/clock_control.h) | Clock gating and rate query. |
| [Pinctrl API](https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/pinctrl.h) | Instance definition and default state application. |
| [Reset API](https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/drivers/reset.h) | Reset descriptor and toggle. |
| [Kernel API](https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/include/zephyr/kernel.h) | Mutex/message-queue contracts and timeout errors. |
| [Module integration](https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/modules.rst) | External module CMake/Kconfig/binding registration. |
| [Ztest](https://github.com/zephyrproject-rtos/zephyr/blob/v4.2.0/doc/develop/test/ztest.rst) | Native register-core test structure. |

The local core does not call the stock STM32 UART driver. That upstream source
is useful for comparing the wider UART subsystem contract, which this smaller
custom device does not claim to implement.
