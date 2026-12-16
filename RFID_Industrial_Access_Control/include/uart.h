#ifndef CUSTOM_UART_H
#define CUSTOM_UART_H

#include <stm32f4xx.h>
#include <stdint.h>
#include <stddef.h>

#define UART_PCLK_FREQ 16000000U

/* UART configuration structure */

typedef struct
{
    USART_TypeDef *uart;

    GPIO_TypeDef *tx_port;
    GPIO_TypeDef *rx_port;

    uint8_t tx_pin;
    uint8_t rx_pin;

    uint8_t tx_af;
    uint8_t rx_af;

    uint32_t baudrate;

} uart_config_t;


/* UART initialization */

int uart_init(const uart_config_t *config);


/* Polling-based transmission */

int uart_transmit(USART_TypeDef *uart,
                  const uint8_t *data,
                  size_t len);


/* Interrupt-based reception */

int uart_receive(USART_TypeDef *uart,
                 uint8_t *data,
                 uint32_t timeout_ms);


/* UART fault recovery */

void uart_recover(USART_TypeDef *uart);


#endif /* CUSTOM_UART_H */
