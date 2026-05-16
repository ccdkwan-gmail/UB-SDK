#ifndef USPI_TYPES_H
#define USPI_TYPES_H

#include "ub_sdk/platform/common.h"

typedef enum {
	SPI_LL_MODE_SLAVE = 0,
	SPI_LL_MODE_MASTER
} spi_ll_mode_t;

typedef enum {
	SPI_LL_XFER_MODE_SINGLE = 0,
	SPI_LL_XFER_MODE_DOUBLE = 1,
	SPI_LL_XFER_MODE_QUAD   = 2,
	SPI_LL_XFER_MODE_OCTA   = 3
} spi_ll_xfer_mode_t;

typedef enum {
	SPI_LL_WORDSIZE_1B, /**< 1 Byte  */
	SPI_LL_WORDSIZE_2B, /**< 2 Bytes */
	SPI_LL_WORDSIZE_4B, /**< 3 Bytes */
	SPI_LL_WORDSIZE_8B, /**< 4 Bytes */
} spi_ll_wordsize_t;

typedef enum {
	SPI_LL_DMA_DIR_RX = 0,
	SPI_LL_DMA_DIR_TX,
} spi_ll_dma_dir_t;

typedef enum {
	SPI_LL_DUPLEX_FULL = 0,
	SPI_LL_DUPLEX_HALF,
} spi_ll_duplex_t;

typedef enum {
	SPI_LL_XFER_DIR_TX = 0,
	SPI_LL_XFER_DIR_RX
} spi_ll_xfer_dir_t;

typedef enum {
	SPI_LL_BIT_ENDIAN_BIG = 0,
	SPI_LL_BIT_ENDIAN_LITTLE
} spi_ll_bit_endian_t;

typedef enum {
	SPI_LL_BYTE_ENDIAN_BIG = 0,
	SPI_LL_BYTE_ENDIAN_LITTLE
} spi_ll_byte_endian_t;

typedef enum {
	SPI_LL_SS_MUX_INTERNAL = 0,
	SPI_LL_SS_MUX_EXTERNAL,
} spi_ll_ss_mux_t;

typedef enum {
	SPI_LL_SS_GPIO_LOW = 0,
	SPI_LL_SS_GPIO_HIGH,
} spi_ll_ss_gpio_t;

typedef enum {
	SPI_LL_DEV_SPI0 = 0,
} spi_ll_dev_id_t;

/** Triggered when the number of words in Tx-FIFO falls and reaches Tx
 * watermark */
#define SPI_LL_INTR_TXFF_LVL_FALL (0)
/** Triggered when the number of words in Tx-FIFO rises and reaches Tx
 * watermark */
#define SPI_LL_INTR_TXFF_LVL_RISE (1)
/** Triggered when Tx-FIFO was full and then becames not full */
#define SPI_LL_INTR_TXFF_NOT_FULL (2)
/** Triggered when Tx-FIFO was not full and then becames full */
#define SPI_LL_INTR_TXFF_FULL (3)
/** Triggered when Tx-FIFO was empty and then becames not empty */
#define SPI_LL_INTR_TXFF_NOT_EMPTY (4)
/** Triggered when Tx-FIFO was not empty and then becames empty */
#define SPI_LL_INTR_TXFF_EMPTY (5)
/** Triggered when the number of words in TR-FIFO falls and reaches Rx
 * watermark */
#define SPI_LL_INTR_RXFF_LVL_FALL (6)
/** Triggered when the number of words in Rx-FIFO rises and reaches Rx
 * watermark */
#define SPI_LL_INTR_RXFF_LVL_RISE (7)
/** Triggered when Rx-FIFO was full and then becames not full */
#define SPI_LL_INTR_RXFF_NOT_FULL (8)
/** Triggered when Rx-FIFO was not full and then becames full */
#define SPI_LL_INTR_RXFF_FULL (9)
/** Triggered when Rx-FIFO was empty and then becames not empty */
#define SPI_LL_INTR_RXFF_NOT_EMPTY (10)
/** Triggered when Rx-FIFO was not empty and then becames empty */
#define SPI_LL_INTR_RXFF_EMPTY (11)
/** Triggered when the DMA completes the transaction */
#define SPI_LL_INTR_UDMA_FMEM_DONE (12)
/** Triggered when the transfer completes (in master mode) */
#define SPI_LL_INTR_XFER_DONE (13)
#define SPI_LL_INTR_NUM       (14)
#define SPI_LL_INTR_NONE      (0xFF)

typedef uint8_t  spi_ll_intr_t;
typedef uint16_t spi_ll_intr_bmp_t;

typedef struct spi_ll_configuration {
	/** SPI mode (slave/master) */
	spi_ll_mode_t mode;
	/** Transfer direction */
	spi_ll_xfer_dir_t xfer_dir;
	/** Transfer mode (single/dual/quad) */
	spi_ll_xfer_mode_t xfer_mode;
	/** SPI wordsize (in bytes) */
	spi_ll_wordsize_t wordsize;
	/** Bit endianess */
	spi_ll_bit_endian_t bit_endian;
	/** Byte endianess */
	spi_ll_byte_endian_t byte_endian;
	/** Full or half duplex */
	spi_ll_duplex_t duplex;
	/** SPI clock divisor */
	uint16_t clk_div;
	/** Clock polarity */
	uint8_t clk_pol;
	/** Clock phase */
	uint8_t clk_pha;
	/** Delay between slave select and clock (in system clocks) */
	uint8_t dly_ss2clk;
	/** Slave select source */
	spi_ll_ss_mux_t ss_mux;
	/** External slave select signal driver */
	spi_ll_ss_gpio_t ss_gpio;
	/** Watermark on SPI Tx-FIFO */
	uint8_t wm_tx;
	/** Watermark on SPI Rx-FIFO */
	uint8_t wm_rx;
} spi_ll_conf_t;

typedef struct spi_ll_device {
	spi_ll_dev_id_t id;
	uint32_t        base_addr;
} spi_ll_dev_t;

#endif /* USPI_TYPES_H */
