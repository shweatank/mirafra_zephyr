#include "gpio.h"
#include <stdint.h>
#include <errno.h>


int gpio_port_init(GPIO_TypeDef *port)
{
    switch ((uintptr_t)port)
    {
        case GPIOA_BASE:
            RCC->AHB1ENR |= (1U << 0);
            break;

        case GPIOB_BASE:
            RCC->AHB1ENR |= (1U << 1);
            break;

        case GPIOC_BASE:
            RCC->AHB1ENR |= (1U << 2);
            break;

        default:
            return -EINVAL;
    }

    (void)RCC->AHB1ENR;

    return 0;
}


int gpio_set_mode(GPIO_TypeDef *port, uint8_t pin,gpio_mode_t mode)
{
    int ret;

    if (pin > 15 || (uint32_t)mode > 3U)
    {
        return -EINVAL;
    }

    ret = gpio_port_init(port);

    if (ret < 0)
    {
        return ret;
    }

    port->MODER &= ~(3U << (pin * 2U));

    port->MODER |= ((uint32_t)mode << (pin * 2U));

    return 0;
}


int gpio_pull_config(GPIO_TypeDef *port, uint8_t pin,
                     gpio_pull_t pull)
{
    int ret;

    if (pin > 15 || (uint32_t)pull > 2U)
    {
        return -EINVAL;
    }

    ret = gpio_port_init(port);

    if (ret < 0)
    {
        return ret;
    }

    port->PUPDR &= ~(3U << (pin * 2U));

    port->PUPDR |= ((uint32_t)pull << (pin * 2U));

    return 0;
}


int gpio_write(GPIO_TypeDef *port, uint8_t pin,gpio_state_t state)
{
    int ret;

    if (pin > 15 || (uint32_t)state > 1U)
    {
        return -EINVAL;
    }

    ret = gpio_port_init(port);

    if (ret < 0)
    {
        return ret;
    }

    if (state == CUSTOM_GPIO_HIGH)
    {
        port->ODR |= (1U << pin);
    }
    else
    {
        port->ODR &= ~(1U << pin);
    }

    return 0;
}


int gpio_read(GPIO_TypeDef *port, uint8_t pin)
{
    int ret;

    if (pin > 15)
    {
        return -EINVAL;
    }

    ret = gpio_port_init(port);

    if (ret < 0)
    {
        return ret;
    }

    return ((port->IDR >> pin) & 1U);
}


int gpio_set_af(GPIO_TypeDef *port, uint8_t pin,uint8_t af)
{
    int ret;
    uint32_t index, shift;

    if (pin > 15 || af > 15)
    {
        return -EINVAL;
    }

    ret = gpio_port_init(port);

    if (ret < 0)
    {
        return ret;
    }

    index = pin / 8U;

    shift = (pin % 8U) * 4U;

    port->AFR[index] &= ~(0xFU << shift);

    port->AFR[index] |= ((uint32_t)af << shift);

    return 0;
}
