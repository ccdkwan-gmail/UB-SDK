#ifndef UB_PRINTF_H
#define UB_PRINTF_H

#include "ub_sdk/config/active_config.h"
#include "ub_sdk/uart.h"

#ifndef PRINTF_EN
#define PRINTF_EN true
#endif /* PRINTF_EN */

#if PRINTF_EN && !defined(U_RELEASE)
#define ubi_printf ub_tfp_printf
#else
#define ubi_printf(...) ((void)0)
#endif /* PRINTF_EN && !defined(U_RELEASE) */

#define PRINTF_UART_DEV (UART_LL_DEV_0)

extern bool printf_enabled;

extern uart_t *console_uart;

/**
 * @brief Initialize printf
 */
void ub_init_printf(void *uart);

/**
 * @brief Printf API
 *
 * @param fmt format
 * @param ... arguments
 */
void ub_tfp_printf(const char *fmt, ...);

/**
 * @brief Initialize debugging over UART
 * @param baud_rate UART baud rate
 * @details this function calls uart_init(baud_rate) then ub_init_printf()
 */
void debug_init(uint32_t baud_rate);

#define console_putc(c) uart_putc(console_uart, c)

#define console_puts(s) uart_puts(console_uart, s)

#define console_getc() uart_getc(console_uart)

#define console_gets(buff) uart_gets(console_uart, buff)

#define console_get_int() uart_get_int(console_uart)

#endif /* UB_PRINTF_H */
