/**
 * @file uart_sw.h
 * @author Mahmoud Mahdi (mmahdi@ubilite.com)
 * @brief
 * @version 0.1
 * @date 2022-03-23
 *
 * @copyright Copyright (C) 2005-2022, Ubilite Inc. All Rights Reserved.
 */

//   Example use: Print Using emulated UART on GPIO pin with TX SW queue

//   Below are the set of variables and callbacks required:

//   - TX FIFO descriptor
//   - buffer for the TX FIFO
//   - UART SW descriptor
//   - putc callback

//   #define UART_SW_TX_FIFO_SIZE (512)
//   #define UART_SW_BAUD_RATE    (115200)
//   #define UART_SW_GPIO_PIN     (11)
//   static struct fifo_descriptor uart_sw_tx_fifo;
//   static fifo_t                 uart_sw_tx_fifo_p = &uart_sw_tx_fifo;
//   static char                   uart_sw_tx_fifo_buff[UART_SW_TX_FIFO_SIZE];
//   static uart_sw_t              uart_sw;

//   void myprintf_init()
//   {
//       if (fifo_create_static(uart_sw_tx_fifo_p, uart_sw_tx_fifo_buff,
//                              UART_SW_TX_FIFO_SIZE, sizeof(char))) {
//           uart_sw_init(&uart_sw, UART_SW_GPIO_PIN,
//   					UART_SW_BAUD_RATE, uart_sw_tx_fifo_p);
//       }
//   }

//   void myprintf_enq(void *p, char c)
//   {
//       uart_sw_enq(&uart_sw, c);
//   }

//   void myprintf_pop()
//   {
//       uart_sw_tx_pop(&uart_sw);
//   }

//   Where:

//   - myprintf_init() can be called from debug_init()
//   - myprintf_enq() can be provided ub_init_printf()
//   - myprintf_pop() can be called from the idle loop

#ifndef UART_SW_H
#define UART_SW_H

#include "ub_sdk/platform/common.h"
#include "ub_sdk/FIFO_TH.h"

/**
 * @brief SW-emulated UART descriptor type
 */
typedef struct {
	uint8_t    gpio_pin; /*!< GPIO pin to use */
	uint16_t   bit_time; /*!< Bit time in microseconds */
	uint16_t   bit_cycles; /*!< Bit time in cycles */
	fifo_th_t *tx_fifo;  /*!< Pointer to TX FIFO */
} uart_sw_t;

/**
 * @brief
 *
 * @param uart SW-emulated UART descriptor instance
 * @param gpio_pin GPIO pin to use
 * @param baud_rate baud rate
 * @param tx_fifo pointer to TX FIFO instance, can be NULL
 *
 * @warning
 *  if @p tx_fifo is NULL, only uart_sw_putc() should be used
 *      in contrast with uart_sw_enq() then uart_sw_tx_pop()
 */
void uart_sw_init(uart_sw_t *uart, uint8_t gpio_pin, uint32_t baud_rate,
                  fifo_th_t *tx_fifo);

/**
 * @brief Writes 1 character @p c to the UART SW
 *
 * @param uart SW-emulated UART descriptor instance
 * @param c character to enqueue
 */
void uart_sw_putc(uart_sw_t *uart, char c);

/**
 * @brief Writes 1 character @p c to the UART SW with implicit carriage return
 *
 * @param uart SW-emulated UART descriptor instance
 * @param c character to enqueue
 */
void uart_sw_putc_cr(uart_sw_t *uart, char c);

/**
 * @brief Enqueues 1 character @p c to the UART SW TX FIFO
 *
 * @param uart SW-emulated UART descriptor instance
 * @param c character to enqueue
 */
void uart_sw_enq(uart_sw_t *uart, char c);

/**
 * @brief Pop and transmit 1 chacter from UART SW TX FIFO using sw-emulated
 * UART over GPIO
 *
 * @param uart SW-emulated UART descriptor instance
 */
void uart_sw_tx_pop(uart_sw_t *uart);

/**
 * @brief Flushes all buffered characters out
 *
 * @param uart SW-emulated UART descriptor instance
 */
void uart_sw_flush(uart_sw_t *uart);

#endif /* UART_SW_H */
