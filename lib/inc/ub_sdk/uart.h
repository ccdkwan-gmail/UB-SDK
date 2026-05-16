#ifndef UART_H_
#define UART_H_

#include "ub_sdk/platform/common.h"
#include "ub_sdk/ascii.h"
#include "ub_sdk/hal/uart_hal.h"

typedef struct uart_s {
	uart_hal_dev_t *hal_dev;
} uart_t;

/**
 * @brief Just a common macro for whoever wants to create a buffer to use when
 * the function @p uart_gets is called
 */
#define UART_BUFFER_SIZE (256)

/**
 * @brief 
 * 
 * @param me 
 * @param id 
 */
void uart_ctor(uart_t *me, uart_ll_dev_id_t id);

/**
 * @brief Initialize UART provided @p baud_rate
 * @param baud_rate baud rate up to 500000
 */
void uart_init(uart_t *me, uint32_t baud_rate);

/**
 * @brief Get UART input and buffer in buff for a max of @p len bytes
 */
size_t uart_ngets(uart_t *me, char *buff, size_t len);

/**
 * @brief Get UART input and buffer in buff
 *
 * @note @p buff should be an array and not a pointer. Should use uart_ngets()
 * in case of pointer.
 */
#define uart_gets(me, buff) uart_ngets(me, buff, sizeof(buff))

/**
 * @brief Put a character into the UART out FIFO with no extra carriage return
 * @param c character to put
 */
void uart_putc_nocr(uart_t *me, char c);

/**
 * @brief Write @p c to UART TX
 * @param c character to write
 */
void uart_putc(uart_t *me, char c);

/**
 * @brief Write c to UART TX immediately without checking FIFO status
 * @param c character to write
 */
void uart_putc_unprotected(uart_t *me, char c);

/**
 * @brief Put @p len characters starting @p msg to UART TX FIFO
 * @param msg start pointer
 * @param len length
 */
void uart_nputs(uart_t *me, const char *msg, size_t len);

/**
 * @brief Get a character from UART RX
 * @return character read
 */
char uart_getc(uart_t *me);

/**
 * @brief Get a character from UART RX immediately
 * @return character read
 */
char uart_getc_unprotected(uart_t *me);

/**
 * @brief Write msg string to UART TX
 */
void uart_puts(uart_t *me, const char *msg);

/**
 * @brief Reads an integer from UART input.
 *
 * This function reads characters from UART until a newline character is
 * received. Then it converts the received string into an integer using
 * `utils_atoi` function. If the received number is too long, it warns and
 * truncates the input.
 *
 * @return The integer read from UART.
 */
int uart_get_int(uart_t *me);

/**
 * @brief Enable UART interrupts specified
 *
 * @param intr single interrupt reg
 * @param cb callback function to be called when UART interrupt triggered
 */
void uart_interrupt_enable(uart_t *me, uart_ll_intr_t intr,
                           uart_isr_handler_fn cb);

/**
 * @brief Return whether data is ready in UART RX
 * @return 1 for ready
 * @return 0 for not ready
 */
uint8_t uart_data_ready(uart_t *me);

/**
 * @brief Disable UART interrupt
 *
 * @param intr single interrupt reg
 */
void uart_interrupt_disable(uart_t *me, uart_ll_intr_t intr);

/**
 * uart_xfer_err
 *
 * Return whether there is any tranfer error in UART
 */
uint8_t uart_tx_empty(uart_t *me);

/**
 * @brief Return whether there is any tranfer error in UART
 * @return 1 for error
 * @return 0 for no error
 */
uint8_t uart_xfer_err(uart_t *me);

/**
 * @brief Reset UART Rx/Tx FIFOs
 */
void uart_fifo_reset(uart_t *me);

/**
 * @brief Read data within a timeout
 * 
 * @param me 
 * @param data 
 * @param timeout 
 * @return true 
 * @return false 
 */
bool uart_read_char_timeout(uart_t *me, char *data, uint32_t timeout);

#endif /* _UART_H_ */
