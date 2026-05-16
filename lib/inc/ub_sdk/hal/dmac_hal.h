#ifndef DMAC_HAL_H
#define DMAC_HAL_H

#include "ub_sdk/platform/common.h"

#include "ub_sdk/soc/dmac/dmac_caps.h"
#include "ub_sdk/soc/dmac/dmac_types.h"

void dmac_hal_init(bool intr_en);

/**
 * @brief              Determines whether I2S DMA transfer is done or not
 *
 * @return             true if I2S DMA transfer is done
 * @return             false otherwise
 */
bool dmac_hal_is_i2s_tx_done();

/**
 * @brief              Determines whether I2S TX DMA transfer is done or not
 *
 * @return             true if I2S TX DMA transfer is done
 * @return             false otherwise
 */
bool dmac_hal_is_i2s_rx_done();

/**
 * @brief 
 * 
 * @return true 
 * @return false 
 */
bool dmac_hal_is_i2s_done();

/**
 * @brief              Determines whether I2C DMA transfer is done or not
 *
 * @return             true if I2C DMA transfer is done
 * @return             false otherwise
 */
bool dmac_hal_is_i2c_done();

/**
 * @brief Set I2C done to clear the interrupt
 *
 */
void dmac_hal_i2c_done_set();

/**
 * @brief Enable & clear dma_en
 *
 * @param en Enable
 */
void dmac_hal_i2c_dma_en(bool en);

/**
 * @brief
 *
 * @param tx
 * @param rx
 */
void dmac_hal_i2s_done_set(bool tx, bool rx);

/**
 * @brief
 *
 */
void dmac_hal_i2s_tx_stop();

/**
 * @brief Determines if dma_en flag is high
 *
 * @return true if DMA enabled
 * @return false if not
 */
bool dmac_hal_i2c_is_dma_en();

/**
 * @brief Enable & clear dma_en
 *
 * @param en Enable
 */
void dmac_hal_i2c_intr_en(bool en, void (*handler)());

/**
 * @brief Determines if dma_en flag is high
 *
 * @return true if DMA enabled
 * @return false if not
 */
bool dmac_hal_i2s_tx_is_dma_en();

/**
 * @brief
 *
 * @return true
 * @return false
 */
bool dmac_hal_i2s_rx_is_dma_en();

/**
 * @brief Enable & clear dma_en
 *
 * @param en Enable
 */
void dmac_hal_i2s_tx_intr_en(bool en, void (*handler)());

/**
 * @brief Configure DMAC to use with I2S with the specified @p addr and @p len
 *
 * @param addr Address
 * @param len Length
 * @return True length that was really set in DMAC
 */
uint32_t dmac_hal_i2s_tx_config_addr_len(void *addr, size_t len);

/**
 * @brief
 *
 * @param en
 */
void dmac_hal_i2s_rx_dma_en(uint8_t en);

/**
 * @brief 
 * 
 * @param en 
 * @param handler 
 */
void dmac_hal_i2s_rx_intr_en(bool en, void (*handler)());

/**
 * @brief
 *
 * @param enable
 * @param config
 * @param addr
 * @param len
 */
uint32_t dmac_hal_i2s_config(bool enable, dmac_config_t *config, void *addr,
                                size_t len);

/**
 * @brief
 *
 * @param dma_enable
 * @param config
 * @param addr
 * @param len
 */
void dmac_hal_i2c_config(uint8_t const enable, uint8_t xfer_dir, void *addr,
                         size_t len);

#endif /* DMAC_HAL_H */
