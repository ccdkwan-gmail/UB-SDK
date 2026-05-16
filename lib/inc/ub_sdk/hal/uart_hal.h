#ifndef UART_HAL_H
#define UART_HAL_H

#include "ub_sdk/platform/common.h"

#include "ub_sdk/soc/uart/uart_caps.h"
#include "ub_sdk/soc/uart/uart_types.h"

typedef struct uart_hal_device uart_hal_dev_t;

typedef void (*uart_isr_handler_fn)(uart_hal_dev_t *);

struct uart_hal_device {
	uart_dev_t          dev;
	uart_isr_handler_fn app_cb[UART_LL_INTR_NUM];
};

/**
 * @brief 
 * 
 */
void uart_hal_init();

/**
 * @brief Initialize UART
 *
 * @param baud_rate the UART baud rate
 */
void uart_hal_configure(uart_hal_dev_t *me, uint32_t clock, uint32_t baud_rate);

/**
 * @brief
 *
 * @param id
 * @return uart_hal_dev_t*
 */
uart_hal_dev_t *uart_hal_device_get(uart_ll_dev_id_t id);

/**
 * @brief Reset UART FIFO
 */
void uart_hal_fifo_reset(uart_hal_dev_t *me);

/**
 * @brief Return whether UART transfer error exists
 */
uint8_t uart_hal_xfer_err(uart_hal_dev_t *me);

/**
 * @brief Return whether data is ready at UART RX
 */
uint8_t uart_hal_data_ready(uart_hal_dev_t *me);

/**
 * @brief Return whether UART TX FIFO is empty
 */
uint8_t uart_hal_tx_empty(uart_hal_dev_t *me);

/**
 * @brief Enable UART interrupt specified
 *
 * @param intr specified interrupt
 * @param cb function to call when @p intr occurs
 */
void uart_hal_intr_enable(uart_hal_dev_t *me, uint8_t intr,
                          uart_isr_handler_fn cb);

/**
 * @brief Disable UART interrupt specified
 *
 * @param intr specified interrupt
 */
void uart_hal_intr_disable(uart_hal_dev_t *me, uint8_t intr);

/**
 * @brief Disable all UART interrupts
 */
void uart_hal_intr_disable_all(uart_hal_dev_t *me);

/**
 * @brief Wait until TX FIFO becomes fully dequeued
 */
void uart_hal_wait_for_thre(uart_hal_dev_t *me);

/**
 * @brief Wait until data is available to receive
 */
void uart_hal_wait_for_data(uart_hal_dev_t *me);

/**
 * @brief Put character c in UART TX FIFO
 */
void uart_hal_putc(uart_hal_dev_t *me, char c);

/**
 * @brief Get a character from UART RX FIFO
 */
char uart_hal_getc(uart_hal_dev_t *me);


/**
 * @brief
 * 
 * @param me
 */
void uart_hal_cpu_intr_enable(uart_hal_dev_t *me);

/**
 * @brief
 * 
 * @param me
 */
void uart_hal_cpu_intr_disable(uart_hal_dev_t *me);


#endif /* UART_HAL_H */
