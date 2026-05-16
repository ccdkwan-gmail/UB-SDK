#ifndef I2S_TYPES_H
#define I2S_TYPES_H

#include "ub_sdk/platform/common.h"

typedef uint32_t i2s_word_t;
typedef uint32_t i2s_sample_rate_t;
typedef bool     i2s_ws_invert_t;

typedef enum {
	I2S_MODE_SLAVE = 0,
	I2S_MODE_MASTER
} i2s_mode_t;

/**
 * @brief
 * @param I2S_TMODE_I2S            data launch at second BCK
 * @param I2S_TMODE_LEFT_JUSTIFIED data launch at first BCK
 */
typedef enum {
	I2S_TMODE_I2S = 0,
	I2S_TMODE_LEFT_JUSTIFIED,
} i2s_tmode_t;

/**
 * @brief                              I2S channel
 * @param I2S_CHAN_LEFT                left channel
 * @param I2S_CHAN_RIGHT               right channel
 */
typedef enum {
	I2S_CHAN_LEFT = 0,
	I2S_CHAN_RIGHT
} i2s_chan_t;

/**
 * @brief                              I2S transfer direction
 * @param I2S_XFER_DIR_TX              transmit
 * @param I2S_XFER_DIR_RX              receive
 */
typedef enum {
	I2S_XFER_DIR_TX = 0,
	I2S_XFER_DIR_RX,
} i2s_xfer_dir_t;

typedef enum {
	I2S_XACTION_DMA = 0,
	I2S_XACTION_SW
} i2s_xaction_mode_t;

/**
 * @brief              I2S interrupt enums
 *
 * @param I2S_INTR_TX_OVERFLOW
 * @param I2S_INTR_TX_THRESHOLD
 * @param I2S_INTR_TX_NOTFULL
 * @param I2S_INTR_TX_FULL
 * @param I2S_INTR_RX_UNDERFLOW
 * @param I2S_INTR_RX_THRESHOLD
 * @param I2S_INTR_RX_NOTEMPTY
 * @param I2S_INTR_RX_EMPTY
 * @param I2S_INTR_DMA_DONE
 */
typedef enum {
	I2S_INTR_MIN         = 0,
	I2S_INTR_TX_OVERFLOW = I2S_INTR_MIN,
	I2S_INTR_TX_THRESHOLD,
	I2S_INTR_TX_NOTFULL,
	I2S_INTR_TX_FULL,
	I2S_INTR_RX_UNDERFLOW,
	I2S_INTR_RX_THRESHOLD,
	I2S_INTR_RX_NOTEMPTY,
	I2S_INTR_RX_EMPTY,
	I2S_INTR_DMA_DONE,

	I2S_INTR_MAX
} i2s_intr_t;

/**
 * @brief                              I2S bit width per sample
 * @param I2S_SAMPLE_SIZE_8BIT         8-bits per sample
 * @param I2S_SAMPLE_SIZE_16BIT        16-bits per sample
 * @param I2S_SAMPLE_SIZE_20BIT        20-bits per sample
 * @param I2S_SAMPLE_SIZE_24BIT        24-bits per sample
 * @param I2S_SAMPLE_SIZE_32BIT        32-bits per sample
 */
typedef enum {
	I2S_SAMPLE_SIZE_8BIT  = 8,
	I2S_SAMPLE_SIZE_16BIT = 16,
	I2S_SAMPLE_SIZE_20BIT = 20,
	I2S_SAMPLE_SIZE_24BIT = 24,
	I2S_SAMPLE_SIZE_32BIT = 32,
} i2s_sample_size_t;

/**
 * @brief                              I2S transaction structure
 * @param data_p                       pointer to the data to transfer
 * @param words_to_xfer                number of words to transfer
 * @param words_xfered                 how many words were really transfered
 * @param direction                    direction of the transfer (send or
 * receive)
 *
 */
typedef struct i2s_xaction_s {
	i2s_word_t    *data_p;
	size_t         words_to_xfer;
	size_t        *words_xfered;
	i2s_xfer_dir_t direction;
} i2s_xaction_t;

/**
 * @brief                              I2S configuration structure
 * @param mode                         I2S mode from I2S_MODE_*
 * @param lsb_first                    I2S LSB FIRST
 * @param tmode                        I2S transmission mode from I2S_TMODE_*
 * @param sample_size                  I2S sample size (bits/sample)
 * @param sample_rate                  I2S sample rate (sample/second)
 * @param ws_invert                    I2S invert word select
 * @param xaction_mode                 I2S transaction mode(DMA or SW)
 */
typedef struct i2s_config_s {
	i2s_mode_t         mode;
	bool               lsb_first;
	i2s_tmode_t        tmode;
	i2s_sample_size_t  sample_size;
	i2s_sample_rate_t  sample_rate;
	i2s_ws_invert_t    ws_invert;
	i2s_xaction_mode_t xaction_mode;
	bool               dma_align;
	bool               sclk_inv;
	bool               pcm_en;
	bool               delay1bit;
	uint8_t            tx_thr;
	uint8_t            rx_thr;
	uint32_t           cgen_clk;
} i2s_config_t;

typedef void (*i2s_handler_fn)();

#endif /* I2S_TYPES_H */
