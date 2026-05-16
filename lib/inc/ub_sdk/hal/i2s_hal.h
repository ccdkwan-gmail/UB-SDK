#ifndef I2S_HAL_H
#define I2S_HAL_H

#include "ub_sdk/platform/common.h"

#include "ub_sdk/soc/i2s/i2s_caps.h"
#include "ub_sdk/soc/i2s/i2s_types.h"

/**
 * @brief              Init the I2S hal and set the I2S to the specified
 * configuration.
 * @note               This function should be called first before other hal
 * layer function is called
 * @param i2s_config   I2S configurations - see i2s_config_t struct
 * @return             error code
 */
int i2s_hal_init(i2s_config_t *i2s_config);

/**
 * @brief              Config I2S param
 * @param i2s_config   I2S configurations - see i2s_config_t struct
 * @return             error code
 */
int i2s_hal_config_param(i2s_config_t *i2s_config);

/**
 * @brief Construct a new i2s hal config dma object
 *
 * @param enable
 * @param config
 * @param addr
 * @param len
 */
void i2s_hal_config_dma(bool enable, void *config, void *addr, size_t len);

void i2s_hal_dmac_stop();

/**
 * @brief Start I2S clock
 *
 * @param cgen_en Enable CGEN
 */
void i2s_hal_start(bool cgen_en);

/**
 * @brief Enable CGEN clk
 *
 * @param clk
 */
void i2s_hal_master_clk_set(uint32_t clk);

/**
 * @brief              Stop I2S clock
 */
void i2s_hal_stop();

/**
 * @brief Clear TX FIFO
 *
 */
void i2s_hal_clear_tx_fifo();

/**
 * @brief Clear RX FIFO
 *
 */
void i2s_hal_clear_rx_fifo();

/**
 * @brief CLear all fifos
 *
 */
void i2s_hal_clear_fifos();

/**
 * @brief              Starts transmitting data
 */
void i2s_hal_start_tx(i2s_mode_t i2s_mode);

/**
 * @brief              Stops transmitting data
 */
void i2s_hal_stop_tx();

/**
 * @brief              Starts receiving data
 */
void i2s_hal_start_rx(i2s_mode_t i2s_mode);

/**
 * @brief              Stops receiving data
 */
void i2s_hal_stop_rx();

/**
 * @brief              Check if TX is done
 *
 * @return             true if TX FIFO is empty
 * @return             false otherwise
 */
bool i2s_hal_is_tx_done();

/**
 * @brief              Get TX FIFO fill
 * @return             number of words currently in the TD FIFO
 */
uint8_t i2s_hal_get_tx_fill();

/**
 * @brief              Write a word to I2S channel
 * @param  word        word to write using I2S
 * @param  channel     I2S channel (I2S_CHAN_*)
 */
void i2s_hal_write_word(i2s_word_t word, i2s_chan_t channel);

/**
 * @brief              Read word from I2S channel
 * @param  channel     I2S channel (I2S_CHAN_*)
 * @return             i2s_word_t
 */
i2s_word_t i2s_hal_read_word(i2s_chan_t channel);

/**
 * @brief              Transfer over I2S
 * @param  xaction     transaction structure
 * @return             error code
 */
int i2s_hal_transfer(i2s_xaction_t *xaction);

/**
 * @brief              Enable I2S interrupt
 *
 * @param  intr        interrupt number
 * @param  handler     interrupt handler callback
 */
void i2s_hal_intr_enable(i2s_intr_t intr, i2s_handler_fn handler);

/**
 * @brief              Disable I2S interrupt
 *
 * @param  intr        interrupt number
 */
void i2s_hal_intr_disable(i2s_intr_t intr);

/**
 * @brief              I2S main interrupt handler
 */
void i2s_interrupt_handler();

/**
 * @brief I2S DMAC intr clear
 *
 */
void i2s_hal_dmac_intr_clear();

/**
 * @brief              I2S DMAC interrupt handler
 */
void i2s_dmac_interrupt_handler();

#endif /* I2S_HAL_H */
