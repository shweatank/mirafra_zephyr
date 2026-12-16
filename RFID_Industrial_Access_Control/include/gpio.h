#ifndef CUSTOM_GPIO_H
#define CUSTOM_GPIO_H

#include <stm32f4xx.h>
#include <stdint.h>


typedef enum
{
    CUSTOM_GPIO_MODE_INPUT = 0,
    CUSTOM_GPIO_MODE_OUTPUT,
    CUSTOM_GPIO_MODE_AF,
    CUSTOM_GPIO_MODE_ANALOG

} gpio_mode_t;


typedef enum
{
    CUSTOM_GPIO_PULL_NONE = 0,
    CUSTOM_GPIO_PULL_UP,
    CUSTOM_GPIO_PULL_DOWN

} gpio_pull_t;


typedef enum
{
    CUSTOM_GPIO_LOW = 0,
    CUSTOM_GPIO_HIGH

} gpio_state_t;


int gpio_port_init(GPIO_TypeDef *port);

int gpio_set_mode(GPIO_TypeDef *port, uint8_t pin,gpio_mode_t mode);

int gpio_pull_config(GPIO_TypeDef *port, uint8_t pin, gpio_pull_t pull);

int gpio_write(GPIO_TypeDef *port, uint8_t pin,gpio_state_t state);

int gpio_read(GPIO_TypeDef *port, uint8_t pin);

int gpio_set_af(GPIO_TypeDef *port, uint8_t pin,uint8_t af);

#endif
