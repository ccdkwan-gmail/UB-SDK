#ifndef UART_TYPES_H
#define UART_TYPES_H

#include "ub_sdk/platform/common.h"

typedef enum {
	UART_LL_RX_TRIGGER_LEVEL_1B = 0, /**< 1 bytes  */
	UART_LL_RX_TRIGGER_LEVEL_4B,     /**< 4 bytes */
	UART_LL_RX_TRIGGER_LEVEL_8B,     /**< 8 bytes */
	UART_LL_RX_TRIGGER_LEVEL_14B,    /**< 14 bytes */
} uart_ll_rx_fifo_trigger_lvl_t;

typedef enum {
	UART_LL_WORDLEN_5b = 0, /**< 5 bits */
	UART_LL_WORDLEN_6b,     /**< 6 bits */
	UART_LL_WORDLEN_7b,     /**< 7 bits */
	UART_LL_WORDLEN_8b,     /**< 8 bits */
} uart_ll_lcr_wordlen_lvl_t;

typedef enum {
	UART_LL_INTR_RDI = 0, /* receiver data interrupt */
	UART_LL_INTR_THRI,    /* Transmitter holding register int. */
	UART_LL_INTR_RLSI,    /* receiver line status interrupt */
	UART_LL_INTR_MSI,     /* Modem status interrupt */

	UART_LL_INTR_NUM
} uart_ll_intr_t;

typedef enum {
	UART_LL_DEV_0 = 0,
} uart_ll_dev_id_t;

typedef struct uart_device {
	/**
	 * FCR register value
	 * this register is write only and we need to preserve set bits when
	 * writing new ones */
	uint32_t reg_fcr;
} uart_dev_t;

#endif /* UART_TYPES_H */
