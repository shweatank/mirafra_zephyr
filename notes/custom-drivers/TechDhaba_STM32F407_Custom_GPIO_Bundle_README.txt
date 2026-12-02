TechDhaba: Simple STM32F407 GPIO driver

1. Open TechDhaba_STM32F407_Custom_GPIO_Simple.pptx.
2. Read stm32f407_gpio/docs/QUICK_START.md.
3. Start with stm32f407_gpio/samples/blink/src/main.c.
4. Try stm32f407_gpio/samples/button_led/src/main.c.

The code targets Zephyr v4.2.0 and the stm32f4_disco board.
The green LED uses PD12. The user button uses PA0.
The complete examples include readiness and error checks.

Set TD_GPIO to the absolute path of the extracted stm32f407_gpio folder.
From an initialized west workspace with an Arm toolchain:

west build -p always -b stm32f4_disco "$TD_GPIO/samples/blink" -d build/td-gpio
west flash -d build/td-gpio

Both applications compile for STM32F407, and 12 native register-core tests pass.
Physical-board testing remains. See stm32f407_gpio/VALIDATION.md.

Repository: https://github.com/shweatank/mirafra_zephyr
Presenter: Prashant Soni
