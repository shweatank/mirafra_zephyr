#include <stm32f4xx.h>
#include <zephyr/kernel.h>
#include <zephyr/irq.h>
#include <zephyr/sys/atomic.h>
#include <stdint.h>
#include <errno.h>

#include "uart.h"
#include "gpio.h"
#include "debug_log.h"

#define UART_RX_BUFFER_SIZE 512U

/* UART diagnostic counters */

static volatile uint32_t uart6_error_sr = 0;
static volatile uint32_t uart6_ore_count = 0;
static volatile uint32_t uart6_fe_count = 0;
static volatile uint32_t uart6_ne_count = 0;
static volatile uint32_t uart6_pe_count = 0;
static volatile uint32_t uart6_overflow_count = 0;


/* UART receive ring buffer */

static uint8_t rx_buffer[UART_RX_BUFFER_SIZE];

static atomic_t rx_head;
static atomic_t rx_tail;
static atomic_t rx_error;


/* UART receive semaphore */

K_SEM_DEFINE(uart_rx_sem, 0, UART_RX_BUFFER_SIZE - 1);


/* USART6 interrupt handler */

static void uart6_isr(const void *arg)
{
    uint32_t sr;
    uint32_t head;
    uint32_t next;

    uint8_t data;

    ARG_UNUSED(arg);

    sr = USART6->SR;

    /* Check hardware errors */

    if (sr & 0x0FU)
    {
        uart6_error_sr = sr;

        if (sr & (1U << 3))
            uart6_ore_count++;

        if (sr & (1U << 2))
            uart6_ne_count++;

        if (sr & (1U << 1))
            uart6_fe_count++;

        if (sr & (1U << 0))
            uart6_pe_count++;

        /* Clear hardware error flags */

        (void)USART6->DR;

        atomic_set(&rx_error, 1);

        return;
    }

    /* Check RXNE flag */

    if (sr & (1U << 5))
    {
        data = (uint8_t)USART6->DR;

        head = atomic_get(&rx_head);

        next = (head + 1U) % UART_RX_BUFFER_SIZE;

        /* Check software buffer overflow */

        if (next == atomic_get(&rx_tail))
        {
            uart6_overflow_count++;

            atomic_set(&rx_error, 1);

            return;
        }

        rx_buffer[head] = data;

        atomic_set(&rx_head, next);

        k_sem_give(&uart_rx_sem);
    }
}


/* USART6 interrupt initialization */

void uart6_interrupt_init(void)
{
    uint32_t sr;

    irq_disable(USART6_IRQn);

    /* Disable RX interrupt */

    USART6->CR1 &= ~(1U << 5);

    /* Initialize ring buffer */

    atomic_set(&rx_head, 0);
    atomic_set(&rx_tail, 0);
    atomic_set(&rx_error, 0);

    k_sem_reset(&uart_rx_sem);

    /* Clear pending UART data and errors */

    sr = USART6->SR;

    if (sr & ((1U << 5) | 0x0FU))
        (void)USART6->DR;

    /* Register interrupt handler */

    IRQ_CONNECT(USART6_IRQn,
                2,
                uart6_isr,
                NULL,
                0);

    /* Clear pending NVIC interrupt */

    NVIC_ClearPendingIRQ(USART6_IRQn);

    /* Enable USART RXNE interrupt */

    USART6->CR1 |= (1U << 5);

    /* Enable NVIC interrupt */

    irq_enable(USART6_IRQn);
}


/* UART diagnostic report */

static void uart6_print_errors(void)
{
    uint32_t sr;
    uint32_t ore;
    uint32_t fe;
    uint32_t ne;
    uint32_t pe;
    uint32_t overflow;

    unsigned int key;

    /* Capture consistent diagnostic values */

    key = irq_lock();

    sr = uart6_error_sr;
    ore = uart6_ore_count;
    fe = uart6_fe_count;
    ne = uart6_ne_count;
    pe = uart6_pe_count;
    overflow = uart6_overflow_count;

    irq_unlock(key);

    /* Print complete report using console mutex */

    debug_log(
        "\n===== USART6 ERROR REPORT =====\n"
        "Error SR       : 0x%08X\n"
        "Overrun errors : %u\n"
        "Framing errors : %u\n"
        "Noise errors   : %u\n"
        "Parity errors  : %u\n"
        "Buffer overflow: %u\n"
        "===============================\n",

        (unsigned int)sr,
        (unsigned int)ore,
        (unsigned int)fe,
        (unsigned int)ne,
        (unsigned int)pe,
        (unsigned int)overflow
    );
}


/* Interrupt-based UART reception */

int uart6_receive_interrupt(uint8_t *data,
                            uint32_t timeout_ms)
{
    uint32_t tail;

    int ret;

    if (data == NULL)
        return -EINVAL;

    if (atomic_get(&rx_error))
    {
        uart6_print_errors();

        return -EIO;
    }

    ret = k_sem_take(&uart_rx_sem,
                     K_MSEC(timeout_ms));

    if (atomic_get(&rx_error))
    {
        uart6_print_errors();

        return -EIO;
    }

    if (ret < 0)
        return -ETIMEDOUT;

    tail = atomic_get(&rx_tail);

    *data = rx_buffer[tail];

    tail = (tail + 1U) % UART_RX_BUFFER_SIZE;

    atomic_set(&rx_tail, tail);

    return 0;
}


/* UART peripheral clock initialization */

static int uart_clock_init(const USART_TypeDef *uart)
{
    switch ((uintptr_t)uart)
    {
        case USART1_BASE:

            RCC->APB2ENR |= (1U << 4);

            break;

        case USART2_BASE:

            RCC->APB1ENR |= (1U << 17);

            break;

        case USART6_BASE:

            RCC->APB2ENR |= (1U << 5);

            break;

        default:

            return -EINVAL;
    }

    return 0;
}


/* UART GPIO initialization */

static int uart_gpio_init(const uart_config_t *config)
{
    int ret;

    if (config == NULL)
        return -EINVAL;

    if (config->tx_pin > 15 ||
        config->rx_pin > 15)
    {
        debug_log("Invalid pin\n");

        return -EINVAL;
    }

    if (config->tx_af > 15 ||
        config->rx_af > 15)
    {
        debug_log("Invalid AF pin\n");

        return -EINVAL;
    }

    /* Enable TX GPIO port clock */

    ret = gpio_port_init(config->tx_port);

    if (ret < 0)
    {
        debug_log("TX port initialization failed\n");

        return ret;
    }

    /* Enable RX GPIO port clock */

    if (config->tx_port != config->rx_port)
    {
        ret = gpio_port_init(config->rx_port);

        if (ret < 0)
        {
            debug_log("RX port initialization failed\n");

            return ret;
        }
    }

    /* Configure TX alternate function mode */

    ret = gpio_set_mode(config->tx_port,
                        config->tx_pin,
                        CUSTOM_GPIO_MODE_AF);

    if (ret < 0)
        return ret;

    /* Configure RX alternate function mode */

    ret = gpio_set_mode(config->rx_port,
                        config->rx_pin,
                        CUSTOM_GPIO_MODE_AF);

    if (ret < 0)
        return ret;

    /* Select TX alternate function */

    ret = gpio_set_af(config->tx_port,
                      config->tx_pin,
                      config->tx_af);

    if (ret < 0)
        return ret;

    /* Select RX alternate function */

    ret = gpio_set_af(config->rx_port,
                      config->rx_pin,
                      config->rx_af);

    if (ret < 0)
        return ret;

    return 0;
}


/* Configure UART baud rate */

static int uart_set_baudrate(USART_TypeDef *uart,
                             uint32_t baudrate)
{
    uint32_t brr;

    if (baudrate == 0)
    {
        debug_log("Baud rate is invalid\n");

        return -EINVAL;
    }

    brr = ((uint64_t)UART_PCLK_FREQ +
           baudrate / 2U) / baudrate;

    /* Configure oversampling by 16 */

    uart->CR1 &= ~USART_CR1_OVER8;

    /* Configure baud rate register */

    uart->BRR = brr;

    return 0;
}


/* UART initialization */

int uart_init(const uart_config_t *config)
{
    int ret;

    if (config == NULL || config->uart == NULL)
        return -EINVAL;

    /* Enable UART peripheral clock */

    ret = uart_clock_init(config->uart);

    if (ret < 0)
        return ret;

    /* Initialize UART GPIO pins */

    ret = uart_gpio_init(config);

    if (ret < 0)
        return ret;

    /* Configure baud rate */

    ret = uart_set_baudrate(config->uart,
                            config->baudrate);

    if (ret < 0)
        return ret;

    /* Enable transmitter */

    config->uart->CR1 |= (1U << 3);

    /* Enable receiver */

    config->uart->CR1 |= (1U << 2);

    /* Enable USART peripheral */

    config->uart->CR1 |= (1U << 13);

    /* Print selected UART register values */

    debug_log(
        "\n===== UART REGISTER REPORT =====\n"
        "UART Base : 0x%08X\n"
        "BRR       : 0x%08X\n"
        "CR1       : 0x%08X\n"
        "CR2       : 0x%08X\n"
        "CR3       : 0x%08X\n"
        "SR        : 0x%08X\n"
        "================================\n",

        (unsigned int)(uintptr_t)config->uart,
        (unsigned int)config->uart->BRR,
        (unsigned int)config->uart->CR1,
        (unsigned int)config->uart->CR2,
        (unsigned int)config->uart->CR3,
        (unsigned int)config->uart->SR
    );

    return 0;
}


/* UART software fault injection */

void uart6_inject_error(void)
{
    atomic_set(&rx_error, 1);
}


/* USART6 recovery mechanism */

void uart6_recover(void)
{
    uint32_t sr;

    /* Disable USART6 interrupt */

    irq_disable(USART6_IRQn);

    /* Disable RXNE interrupt */

    USART6->CR1 &= ~(1U << 5);

    /* Clear pending data and hardware errors */

    sr = USART6->SR;

    if (sr & ((1U << 5) | 0x0FU))
    {
        (void)USART6->DR;
    }

    /* Reset ring buffer */

    atomic_set(&rx_head, 0);
    atomic_set(&rx_tail, 0);

    /* Reset receive semaphore */

    k_sem_reset(&uart_rx_sem);

    /* Clear software error flag */

    atomic_set(&rx_error, 0);

    /* Clear pending NVIC interrupt */

    NVIC_ClearPendingIRQ(USART6_IRQn);

    /* Enable RXNE interrupt */

    USART6->CR1 |= (1U << 5);

    /* Enable USART6 interrupt */

    irq_enable(USART6_IRQn);
}


/* Polling-based UART transmission */

int uart_transmit(USART_TypeDef *uart,
                  const uint8_t *data,
                  size_t len)
{
    for (size_t i = 0; i < len; i++)
    {
        /* Wait until transmit register is empty */

        while (!(uart->SR & (1U << 7)))
        {
        }

        /* Write data into UART data register */

        uart->DR = data[i];
    }

    /* Wait until transmission is complete */

    while (!(uart->SR & (1U << 6)))
    {
    }

    return 0;
}


/* Polling-based UART reception */

int uart_receive(USART_TypeDef *uart,
                 uint8_t *data,
                 size_t len,
                 uint32_t timeout_ms)
{
    int64_t start_time = k_uptime_get();

    for (size_t i = 0; i < len; i++)
    {
        /* Wait until received data is available */

        while (!(uart->SR & (1U << 5)))
        {
            if ((k_uptime_get() - start_time) >=
                timeout_ms)
            {
                if (i == 0)
                    return -ETIMEDOUT;

                return (int)i;
            }
        }

        /* Read received data */

        data[i] = (uint8_t)uart->DR;
    }

    return (int)len;
}
