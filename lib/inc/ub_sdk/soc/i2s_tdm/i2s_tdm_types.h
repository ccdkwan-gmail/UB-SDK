/**
 * @file i2s_tdm_types.h
 * @author Mahmoud Mahdi (you@domain.com)
 * @brief
 * @version 0.1
 * @date 2023-12-11
 *
 * @copyright Copyright (c) 2023
 */

#ifndef I2S_TDM_TYPES_H
#define I2S_TDM_TYPES_H

#include "ub_sdk/platform/common.h"

typedef uint32_t i2s_tdm_word_t;
typedef uint32_t i2s_tdm_sample_rate_t;

/**
 * @brief I2S mode
 */
typedef enum {
	/** I2S slave mode */
	I2S_TDM_MODE_SLAVE = 0,
	/** I2S master mode */
	I2S_TDM_MODE_MASTER
} i2s_tdm_mode_t;

/**
 * @brief Bit clock polarity
 */
typedef enum {
	/** serial data aligned with the bclk positive edge */
	I2S_TDM_BCLK_POL_POSITIVE = 0,
	/** serial data aligned with the bclk negative edge */
	I2S_TDM_BCLK_POL_NEGATIVE
} i2s_tdm_bclk_pol_t;

/**
 * @brief Fsync polarity
 */
typedef enum {
	/** positive pulse */
	I2S_TDM_FSYNC_POL_POSITIVE = 0,
	/** negative pulse */
	I2S_TDM_FSYNC_POL_NEGATIVE
} i2s_tdm_fsync_pol_t;

/**
 * @brief
 */
typedef enum {
	/** data launch at second BCK */
	I2S_TDM_TMODE_I2S = 0,
	/** data launch at first BCK */
	I2S_TDM_TMODE_LEFT_JUSTIFIED,
} i2s_tdm_tmode_t;

/**
 * @brief I2S channel
 */
typedef enum {
	/** left channel */
	I2S_TDM_CHAN_LEFT = 0,
	/** right channel */
	I2S_TDM_CHAN_RIGHT
} i2s_tdm_chan_t;

/**
 * @brief I2S transfer direction
 */
typedef enum i2s_tdm_xfer_dir {
	/** transmition direction */
	I2S_TDM_XFER_DIR_TX = 0,
	/** reception direction */
	I2S_TDM_XFER_DIR_RX,
} i2s_tdm_xfer_dir_t;

/**
 * @brief i2s transaction mode
 */
typedef enum {
	/** use DMA for the transaction */
	I2S_TDM_XACTION_DMA = 0,
	/** SW-based with no DMA */
	I2S_TDM_XACTION_SW
} i2s_tdm_xaction_mode_t;

/**
 * @brief I2S interrupt enums
 */
typedef enum {
	/** TX overflow interrupt */
	I2S_TDM_INTR_TX_OVERFLOW = 0,
	/** TX threshold interrupt */
	I2S_TDM_INTR_TX_THRESHOLD,
	/** TX not full interrupt */
	I2S_TDM_INTR_TX_NOTFULL,
	/** TX full interrupt */
	I2S_TDM_INTR_TX_FULL,
	/** RX underflow interrupt */
	I2S_TDM_INTR_RX_UNDERFLOW,
	/** RX threshold interrupt */
	I2S_TDM_INTR_RX_THRESHOLD,
	/** RX not empty interrupt */
	I2S_TDM_INTR_RX_NOTEMPTY,
	/** RX empty interrupt */
	I2S_TDM_INTR_RX_EMPTY,
	/** DMA done interrupt */
	I2S_TDM_INTR_DMA_DONE,
	/** Number of I2S interrupts */
	I2S_TDM_INTR_NUM
} i2s_tdm_intr_t;

/**
 * @brief I2S bit width per sample
 */
typedef enum i2s_tdm_sample_size {
	/** 2-bits per sample */
	I2S_TDM_SAMPLE_SIZE_2BIT = 2,
	/** 8-bits per sample */
	I2S_TDM_SAMPLE_SIZE_8BIT = 8,
	/** 16-bits per sample */
	I2S_TDM_SAMPLE_SIZE_16BIT = 16,
	/** 20-bits per sample */
	I2S_TDM_SAMPLE_SIZE_20BIT = 20,
	/** 24-bits per sample */
	I2S_TDM_SAMPLE_SIZE_24BIT = 24,
	/** 32-bits per sample */
	I2S_TDM_SAMPLE_SIZE_32BIT = 32,
} i2s_tdm_sample_size_t;

/**
 * @brief 
 * 
 */
typedef enum {
	I2S_TDM_WRAP_MEM_RAW = 0,
	I2S_TDM_WRAP_MEM_WRAPPED,
} i2s_tdm_wrap_mem_t;

/**
 * @brief I2S transaction structure
 */
typedef struct i2s_tdm_xaction_s {
	/** pointer to the data to transfer */
	i2s_tdm_word_t *data_p;
	/** number of words to transfer */
	size_t words_to_xfer;
	/** how many words were really transfered */
	size_t *words_xfered;
	/** direction of the transfer (send or receive) */
	i2s_tdm_xfer_dir_t direction;
} i2s_tdm_xaction_t;

#endif /* I2S_TDM_TYPES_H */
