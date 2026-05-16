#ifndef I2S_TDM_HAL_H
#define I2S_TDM_HAL_H

#include "ub_sdk/platform/common.h"
#include "ub_sdk/soc/soc_blks.h"

#ifdef SOC_BLK_I2S_TDM

#include "ub_sdk/soc/i2s_tdm/i2s_tdm_caps.h"
#include "ub_sdk/soc/i2s_tdm/i2s_tdm_types.h"

/**
 * @brief I2S configuration structure
 */
typedef struct i2s_tdm_config_s {
	/** I2S mode from @ref i2s_mode_t */
	i2s_tdm_mode_t mode;

	/** I2S sample size (bits/sample) */
	i2s_tdm_sample_size_t sample_size;

	/** I2S sample rate (sample/second) */
	i2s_tdm_sample_rate_t sample_rate;

	/** FSYNC polarization */
	i2s_tdm_fsync_pol_t fsync_pol;

	/** BCLK polarization */
	i2s_tdm_bclk_pol_t bclk_pol;

	/** I2S transaction mode(DMA or SW) */
	i2s_tdm_xaction_mode_t xaction_mode;

	/** FIFO threshold value */
	uint8_t threshold;

	/** Number of channels */
	uint8_t n_chns;

	/** Delay */
	uint8_t delay;
} i2s_tdm_config_t;

/**
 * @brief Config I2S TDM param
 *
 * @param dir Direction @sa i2s_tdm_xfer_dir_t enum for values
 * @param rx_conf RX I2S configurations - @sa i2s_tdm_config_t
 *
 * @return true if @p dir and @p conf are sane
 * @return false otherwise
 */
bool i2s_tdm_hal_config_param(i2s_tdm_xfer_dir_t dir, i2s_tdm_config_t *conf);

/**
 * @brief
 *
 * @param sample_rate
 * @param sample_size
 */
void i2s_tdm_hal_clk_set(i2s_tdm_sample_rate_t sample_rate,
                         i2s_tdm_sample_size_t sample_size);

/**
 * @brief Soft reset
 *
 * @param tx reset tx
 * @param rx reset rx
 */
void i2s_tdm_hal_softreset(bool tx, bool rx);

/**
 * @brief Enable I2S TDM block
 *
 * @param dir Direction @sa i2s_tdm_xfer_dir_t enum for values
 * @param en 1 or true for enable, 0 or false for disable
 *
 * @return true if @p dir is correct
 * @return false otherwise
 */
bool i2s_tdm_hal_block_en(i2s_tdm_xfer_dir_t dir, bool en);

/**
 * @brief 
 * 
 * @param data 
 * @param length 
 */
void i2s_tdm_hal_tx(uint32_t *word_p, size_t length);

/**
 * @brief 
 * 
 * @param word_p 
 * @param length 
 */
void i2s_tdm_hal_rx(uint32_t *word_p, size_t length);

#else

#define i2s_tdm_hal_config_param(...) (false)
#define i2s_tdm_hal_block_en(...)     (false)

#endif /* SOC_BLK_I2S_TDM */

#endif /* I2S_TDM_HAL_H */
