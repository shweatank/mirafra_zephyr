#include <stm32f4xx.h>
#include <zephyr/kernel.h>
#include <zephyr/irq.h>
#include <stdint.h>
#include <errno.h>

#include "uart.h"
#include "gpio.h"

#define UART_RX_BUFFER_SIZE 512U

#define UART_ERRORS (USART_SR_ORE | USART_SR_FE | \
                     USART_SR_NE  | USART_SR_PE)


/* UART runtime data */

typedef struct
{
    USART_TypeDef *uart;

    IRQn_Type irq;

    uint8_t rx_buffer[UART_RX_BUFFER_SIZE];

    volatile uint32_t rx_head;
    volatile uint32_t rx_tail;
    volatile uint8_t rx_error;

    struct k_sem rx_sem;

    uint8_t initialized;

} uart_data_t;


/* Independent UART instances */

static uart_data_t uart1_data = {
    .uart = USART1,
    .irq = USART1_IRQn
};

static uart_data_t uart2_data = {
    .uart = USART2,
    .irq = USART2_IRQn
};

static uart_data_t uart6_data = {
    .uart = USART6,
    .irq = USART6_IRQn
};


/* Get corresponding UART instance */

static uart_data_t *uart_get_data(USART_TypeDef *uart)
{
    if (uart == USART1)
        return &uart1_data;

    if (uart == USART2)
        return &uart2_data;

    if (uart == USART6)
        return &uart6_data;

    return NULL;
}


/* Common UART interrupt handler */

static void uart_interrupt_handler(const void *arg)
{
    uart_data_t *dev = (uart_data_t *)arg;

    USART_TypeDef *uart = dev->uart;

    uint32_t sr = uart->SR;

    /* Error handling */

    if (sr & UART_ERRORS)
    {
        (void)uart->DR;

        dev->rx_error = 1;

        k_sem_give(&dev->rx_sem);

        return;
    }

    /* Reception */

    if ((sr & USART_SR_RXNE) &&
        (uart->CR1 & USART_CR1_RXNEIE))
    {
        uint8_t data = (uint8_t)uart->DR;

        uint32_t next =
            (dev->rx_head + 1U) % UART_RX_BUFFER_SIZE;

        if (next == dev->rx_tail)
        {
            dev->rx_error = 1;

            k_sem_give(&dev->rx_sem);

            return;
        }

        dev->rx_buffer[dev->rx_head] = data;

        dev->rx_head = next;

        k_sem_give(&dev->rx_sem);
    }
}


/* UART initialization */

int uart_init(const uart_config_t *config)
{
    int ret;

    if (!config || !config->uart || !config->baudrate)
	    return -EINVAL;

    if (config->tx_pin > 15 || config->rx_pin > 15 || config->tx_af > 15 || config->rx_af > 15)
        		return -EINVAL;

    USART_TypeDef *uart = config->uart;

    uart_data_t *dev = uart_get_data(uart);

    if (!dev)
        return -EINVAL;

    if (dev->initialized)
        return -EALREADY;

    uint32_t brr = ((uint64_t)UART_PCLK_FREQ + config->baudrate / 2U) / config->baudrate;

    if (brr < 16U || brr > 0xFFFFU)
        return -EINVAL;

    /* Enable peripheral clock */

    if (uart == USART1)
        RCC->APB2ENR |= RCC_APB2ENR_USART1EN;

    else if (uart == USART2)
        RCC->APB1ENR |= RCC_APB1ENR_USART2EN;

    else if (uart == USART6)
        RCC->APB2ENR |= RCC_APB2ENR_USART6EN;

    (void)RCC->APB1ENR;
    (void)RCC->APB2ENR;

    /* GPIO initialization */

    ret = gpio_port_init(config->tx_port);

    if (ret < 0)
        return ret;

    ret = gpio_port_init(config->rx_port);

    if (ret < 0)
        return ret;

    ret = gpio_set_mode(config->tx_port,config->tx_pin,CUSTOM_GPIO_MODE_AF);

    if (ret < 0)
        return ret;

    ret = gpio_set_mode(config->rx_port,config->rx_pin,CUSTOM_GPIO_MODE_AF);

    if (ret < 0)
        return ret;

    ret = gpio_set_af(config->tx_port,config->tx_pin,config->tx_af);

    if (ret < 0)
        return ret;

    ret = gpio_set_af(config->rx_port,config->rx_pin,config->rx_af);

    if (ret < 0)
        return ret;

    /* Disable UART interrupt during configuration */

    irq_disable(dev->irq);

    /* Configure 8N1 and oversampling by 16 */

    uart->CR1 = 0;
    uart->CR2 = 0;
    uart->CR3 = 0;

    uart->BRR = brr;

    /* Initialize receive buffer */

    dev->rx_head = 0;
    dev->rx_tail = 0;
    dev->rx_error = 0;

    k_sem_init(&dev->rx_sem,0,UART_RX_BUFFER_SIZE - 1);

    /* Connect common interrupt handler */

    if (uart == USART1)
    {
        IRQ_CONNECT(USART1_IRQn, 2,uart_interrupt_handler,&uart1_data, 0);
    }
    else if (uart == USART2)
    {
        IRQ_CONNECT(USART2_IRQn, 2,uart_interrupt_handler,&uart2_data, 0);
    }
    else if (uart == USART6)
    {
        IRQ_CONNECT(USART6_IRQn, 2,uart_interrupt_handler,&uart6_data, 0);
    }

    /* Enable UART, transmitter and receiver */

    uart->CR1 = (1U << 13) | (1U << 3) | (1U << 2);

    /* Clear pending data and errors */

    (void)uart->SR;
    (void)uart->DR;

    NVIC_ClearPendingIRQ(dev->irq);

    dev->initialized = 1;

    /* Enable receive interrupt */

    uart->CR1 |= (1U << 5);

    irq_enable(dev->irq);

    return 0;
}


/* Polling-based UART transmission */

int uart_transmit(USART_TypeDef *uart,const uint8_t *data,size_t len)
{
    uart_data_t *dev = uart_get_data(uart);

    if (!dev || !data)
        return -EINVAL;

    if (!dev->initialized)
        return -ENODEV;

    if (len == 0)
        return 0;

    for (size_t i = 0; i < len; i++)
    {
        while (!(uart->SR & USART_SR_TXE))
        {
        }

        uart->DR = data[i];
    }

    while (!(uart->SR & USART_SR_TC))
    {
    }

    return 0;
}


/* Interrupt-based UART reception */

int uart_receive(USART_TypeDef *uart,uint8_t *data,uint32_t timeout_ms)
{
    uart_data_t *dev = uart_get_data(uart);

    if (!dev || !data)
        return -EINVAL;

    if (!dev->initialized)
        return -ENODEV;

    if (dev->rx_error)
        return -EIO;

    int ret = k_sem_take(&dev->rx_sem,K_MSEC(timeout_ms));

    unsigned int key = irq_lock();

    if (dev->rx_error)
    {
        irq_unlock(key);
        return -EIO;
    }

    if (ret < 0)
    {
        irq_unlock(key);
        return -ETIMEDOUT;
    }

    *data = dev->rx_buffer[dev->rx_tail];

    dev->rx_tail =(dev->rx_tail + 1U) % UART_RX_BUFFER_SIZE;

    irq_unlock(key);

    return 0;
}


/* UART fault recovery */

void uart_recover(USART_TypeDef *uart)
{
    uart_data_t *dev = uart_get_data(uart);

    if (!dev || !dev->initialized)
        return;

    irq_disable(dev->irq);

    uart->CR1 &= ~(1U << 5);

    /* Clear hardware errors and pending data */

    (void)uart->SR;
    (void)uart->DR;

    /* Reset receive buffer */

    dev->rx_head = 0;
    dev->rx_tail = 0;
    dev->rx_error = 0;

    k_sem_reset(&dev->rx_sem);

    NVIC_ClearPendingIRQ(dev->irq);

    uart->CR1 |= USART_CR1_RXNEIE;

    irq_enable(dev->irq);
}
