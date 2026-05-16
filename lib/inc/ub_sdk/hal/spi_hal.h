#ifndef SPI_HAL_H
#define SPI_HAL_H

#include "ub_sdk/platform/common.h"

#include "ub_sdk/soc/uspi/uspi_caps.h"
#include "ub_sdk/soc/uspi/uspi_types.h"

#include "ub_sdk/soc/pinmux/pinmux_caps.h"
#include "ub_sdk/soc/pinmux/pinmux_types.h"

typedef struct spi_hal_device spi_hal_dev_t;

typedef void (*spi_isr_handler_fn)(spi_hal_dev_t *, spi_ll_intr_t, void *);

struct spi_hal_device {
	spi_ll_dev_t       dev;
	spi_isr_handler_fn app_cb;
	void			  *app_arg;
	void			  *user_arg;
};

/**
 * @brief
 *
 * @param id
 * @return spi_hal_dev_t*
 */
spi_hal_dev_t *spi_hal_device_get(spi_ll_dev_id_t id);

/**
 * @brief
 *
 * @param me
 */
void spi_hal_cpu_intr_enable(spi_hal_dev_t *me);

/**
 * @brief
 *
 * @param me
 */
void spi_hal_cpu_intr_disable(spi_hal_dev_t *me);

/**
 * @brief
 *
 * @param me
 */
bool spi_hal_cpu_intr_is_enabled(spi_hal_dev_t *me);

/**
 * @brief
 *
 * @param me
 * @param conf
 */
void spi_hal_configure(spi_hal_dev_t *me, spi_ll_conf_t *conf,
                       spi_isr_handler_fn app_cb, void *app_arg);

/**
 * @brief
 *
 * @param me
 * @param isr_handler
 * @param isr_handler_arg
 */
void spi_hal_isr_handler_set(spi_hal_dev_t *me, spi_isr_handler_fn isr_handler,
                             void *isr_handler_arg);

/**
 * @brief Initialize the SPI Hardware Abstraction Layer
 *
 * @details
 * This takes care of:
 * - Initializing the `spi_hal_devices` with correct addresses
 * - Setting the default interrupt handler (common regardless of app)
 * - Any board-specific initialization (like FPGA)
 *
 * @note This shall be called once per the life of the application
 */
void spi_hal_init();

/**
 * @brief Sets mode (master/slave).
 *
 */
void spi_hal_mode_set(spi_hal_dev_t *me, spi_ll_mode_t mode);

/**
 * @brief Sets word size.
 *
 * @param wordsize SPI word size.
 */
void spi_hal_wordsize_set(spi_hal_dev_t *me, spi_ll_wordsize_t wordsize);

/**
 * @brief Retrieves word size.
 *
 * @return SPI word size.
 */
spi_ll_wordsize_t spi_hal_wordsize_get(spi_hal_dev_t *me);

/**
 * @brief Sets transfer mode (single/dual/quad).
 *
 * @param mode SPI transfer mode.
 */
void spi_hal_xfer_mode_set(spi_hal_dev_t *me, spi_ll_xfer_mode_t mode);

/**
 * @brief Sets transfer direction (Rx/Tx) in case of half-duplex communication.
 *
 * @param dir Transfer direction.
 */
void spi_hal_xfer_dir_set(spi_hal_dev_t *me, spi_ll_xfer_dir_t dir);

/**
 * @brief Sets duplexity mode (half/full).
 *
 * @param duplexity Duplexity mode.
 */
void spi_hal_duplex_set(spi_hal_dev_t *me, spi_ll_duplex_t duplexity);

/**
 * @brief Returns if SPI is half-duplex or not.
 *
 * @return true if SPI is half-duplex.
 * @return false if SPI is not half-duplex (full-duplex).
 */
bool spi_hal_is_half_duplex(spi_hal_dev_t *me);

/**
 * @brief Sets clock mode.
 *
 * @param div Clock divisor.
 * @param pol Clock polarity.
 * @param pha Clock phase.
 */
void spi_hal_clk_set(spi_hal_dev_t *me, uint16_t div, uint8_t pol,
                     uint8_t pha);

/**
 * @brief Sets slave select polarity.
 *
 * @param ss_pol Slave select polarity.
 *   0: Slave select will be set to active low.
 *   1: Slave select will be set to active high.
 */
void spi_hal_ss_pol_set(spi_hal_dev_t *me, uint8_t ss_pol);

/**
 * @brief Enables/disables external slave select driver.
 *
 * @param ss_mux Slave select driver mode (internal/external).
 */
void spi_hal_ss_mux_set(spi_hal_dev_t *me, spi_ll_ss_mux_t ss_mux);

/**
 * @brief External slave select driver.
 *
 * @param ss_gpio Slave select state (low/high).
 */
void spi_hal_ss_gpio_set(spi_hal_dev_t *me, spi_ll_ss_gpio_t ss_gpio);

/**
 * @brief Asserts slave select line.
 *
 */
void spi_hal_ss_assert(spi_hal_dev_t *me);

/**
 * @brief De-asserts slave select line.
 *
 */
void spi_hal_ss_deassert(spi_hal_dev_t *me);

/**
 * @brief Sets the delay between the slave select and the clock.
 *
 * If SS2CLK is set to 0 and SSMUX is set to 0 (SS is driven internally by HW),
 * slave select will be prior enabled and post disabled by 1 system clock.
 * If SS2CLK > 0 and SSMUX is set to 0, slave select will be delayed by (1 +
 * SS2CLK) system clocks.
 * If SSMUX is set to 1 (SS is driven externally by SW), then this API has no
 * effect.
 */
void spi_hal_delay_ss2clk_set(spi_hal_dev_t *me, uint8_t ss2clk);

/**
 * @brief Sets the bit endianess of SPI bytes.
 *
 */
void spi_hal_bit_endian_set(spi_hal_dev_t *me, spi_ll_bit_endian_t endian);

/**
 * @brief Sets the byte endianess of SPI words.
 *
 */
void spi_hal_byte_endian_set(spi_hal_dev_t *me, spi_ll_byte_endian_t endian);

/**
 * @brief Sets number of ignore bytes (master only).
 *
 * @param ignore_bytes Number of ignore bytes at the beginning of the
 * transaction.
 *
 * @note Not supported in Titan.
 */
void spi_hal_ignore_bytes_set(spi_hal_dev_t *me, uint8_t ignore_bytes);

/**
 * @brief Sets Rx/Tx watermarks.
 *
 * @param wm_tx Tx watermark.
 * @param wm_rx Rx watermark.
 */
void spi_hal_wm_set(spi_hal_dev_t *me, uint8_t wm_tx, uint8_t wm_rx);

/**
 * @brief Enables an SPI interrupt and assigns a callback.
 *
 * @param intr A specific SPI interrupt (one of SPI_LL_INTR_*).
 */
void spi_hal_intr_enable(spi_hal_dev_t *me, spi_ll_intr_t intr);

/**
 * @brief Disables an SPI interrupt.
 *
 * @param intr A specific SPI interrupt (one of SPI_LL_INTR_*).
 */
void spi_hal_intr_disable(spi_hal_dev_t *me, spi_ll_intr_t intr);

/**
 * @brief Clears an SPI interrupt.
 *
 * @param intr A specific SPI interrupt (one of SPI_LL_INTR_*).
 */
void spi_hal_intr_clear(spi_hal_dev_t *me, spi_ll_intr_t intr);

/**
 * @brief Checks whether Rx-empty interrupt bit is set or not.
 *
 */
bool spi_hal_is_intr_rx_empty_set(spi_hal_dev_t *me);

/**
 * @brief Checks whether Rx-half interrupt bit is set or not.
 *
 */
bool spi_hal_is_intr_rx_half_set(spi_hal_dev_t *me);

/**
 * @brief Checks whether Rx-full interrupt bit is set or not.
 *
 */
bool spi_hal_is_intr_rx_full_set(spi_hal_dev_t *me);

/**
 * @brief Checks whether Tx-empty interrupt bit is set or not.
 *
 */
bool spi_hal_is_intr_tx_empty_set(spi_hal_dev_t *me);

/**
 * @brief Checks whether Tx-half interrupt bit is set or not.
 *
 */
bool spi_hal_is_intr_tx_half_set(spi_hal_dev_t *me);

/**
 * @brief Checks whether Tx-full interrupt bit is set or not.
 *
 */
bool spi_hal_is_intr_tx_full_set(spi_hal_dev_t *me);

/**
 * @brief Checks whether DMA done bit is set or not.
 *
 * @return true if set, false if not.
 */
bool spi_hal_is_intr_dma_done_set(spi_hal_dev_t *me);

/**
 * @brief Retreives SPI FIFO size (Rx and Tx FIFOs have the same size).
 *
 * @return FIFO size (in words).
 */
uint8_t spi_hal_fifo_size(spi_hal_dev_t *me);

/**
 * @brief
 *
 * @param me
 * @return true
 * @return false
 */
bool spi_hal_rx_ready(spi_hal_dev_t *me);

/**
 * @brief Retrieves Rx FIFO level.
 *
 * @return Rx FIFO level (number of words available in Rx-FIFO).
 */
uint32_t spi_hal_rx_fifo_level(spi_hal_dev_t *me);

/**
 * @brief Retrieves Tx FIFO level.
 *
 * @return Tx FIFO level (number of words in Tx-FIFO).
 */
uint32_t spi_hal_tx_fifo_level(spi_hal_dev_t *me);

/**
 * @brief Retrieves size of data available in Rx-FIFO.
 *
 * @param me
 * @return Size of data available in Rx-FIFO in bytes.
 */
uint32_t spi_hal_rx_fifo_data_size_get(spi_hal_dev_t *me);

/**
 * @brief Pushes a word onto the Tx FIFO.
 *
 * @note If Tx FIFO is full, the function will return immediately.
 */
void spi_hal_tx_word(spi_hal_dev_t *me, uint32_t word);

/**
 * @brief Pushes a word onto the Tx FIFO without checking the Tx FIFO level.
 *
 * @warning If Tx FIFO is full, unexpected behavior may happen.
 */
void spi_hal_tx_word_unprotected(spi_hal_dev_t *me, uint32_t word);

/**
 * @brief Pops and reteives a word from Rx FIFO.
 *
 * @return A word from Rx FIFO.
 *
 * @note If Rx FIFO is empty, the function will returns 0.
 */
uint32_t spi_hal_rx_word(spi_hal_dev_t *me);

/**
 * @brief Pops and reteives a word from Rx FIFO without checking the Rx FIFO
 * level.
 *
 * @return A word from Rx FIFO.
 *
 * @warning If Rx FIFO is empty, unexpected behavior may happen.
 */
uint32_t spi_hal_rx_word_unprotected(spi_hal_dev_t *me);

/**
 * @brief Determines the maximum appropriate word size based on the given
 * starting address and transaction size. The starting address should be
 * aligned to the word size, and the transaction size should be a multiple of
 * the word size.
 *
 * @param start_addr Start address of the transaction buffer
 * @param trans_size Transaction size in bytes
 * @return Maximum appropriate LL word size
 */
uint8_t spi_hal_appropriate_wordsize_max_get(spi_hal_dev_t *me,
                                             uint32_t       start_addr,
                                             size_t         trans_size);

/**
 * @brief Enqueues words to SPI Tx FIFO.
 *
 * @param buf Pointer to the buffer which includes the data.
 * @param size Number of bytes to write.
 *
 * @note The size should be less than or equals to Tx FIFO size and muliple of
 * word size.
 */
void spi_hal_tx_words(spi_hal_dev_t *me, uint8_t *buf, uint8_t size);

/**
 * @brief Dequeues words from SPI Rx FIFO.
 *
 * @param buf Pointer to a buffer to be including the data.
 * @param size Number of bytes to read.
 *
 * @note The size should be less than or equals to Tx FIFO size and muliple of
 * word size.
 */
void spi_hal_rx_words(spi_hal_dev_t *me, uint8_t *buf, uint8_t size);

/**
 * @brief Clears SPI Rx FIFO.
 *
 */
void spi_hal_rx_fifo_clear(spi_hal_dev_t *me);

/**
 * @brief Clears SPI Tx FIFO.
 *
 */
void spi_hal_tx_fifo_clear(spi_hal_dev_t *me);

/**
 * @brief Checks whether Rx FIFO is empty or not.
 *
 */
bool spi_hal_is_rx_fifo_empty(spi_hal_dev_t *me);

/**
 * @brief Checks whether Tx FIFO is empty or not.
 *
 */
bool spi_hal_is_tx_fifo_empty(spi_hal_dev_t *me);

/**
 * @brief Checks whether Tx FIFO is full or not.
 *
 */
bool spi_hal_is_tx_fifo_full(spi_hal_dev_t *me);

/**
 * @brief Checks if transfer is in-progress.
 *
 * @param me
 * @return true
 * @return false
 *
 * @note Master only in Titan, master/slave in Zoro and Nami.
 */
bool spi_hal_xfer_in_progress(spi_hal_dev_t *me);

/**
 * @brief Checks if transfer is done.
 *
 * @param me
 * @return true
 * @return false
 *
 * @note Master only in Titan, master/slave in Zoro and Nami.
 */
bool spi_hal_xfer_done(spi_hal_dev_t *me);

/**
 * @brief Resets SPI module.
 *
 */
void spi_hal_reset(spi_hal_dev_t *me);

/**
 * @brief Initializes SPI DMA.
 *
 */
int spi_hal_dma_init(spi_hal_dev_t *me);

/**
 * @brief Setups an SPI DMA transfer.
 *
 * @param addr Start address (frame memory address).
 * @param len Length of the transaction (in bytes).
 * @param dir Direction of the transfer (Rx/Tx).
 *
 * @note The start-address should be allocated using fmem_alloc() and aligned
 * with respect to the word size.
 */
int spi_hal_dma_setup(spi_hal_dev_t *me, uint32_t addr, size_t len,
                      spi_ll_dma_dir_t dir);

/**
 * @brief Starts SPI DMA.
 *
 * @note Prequisite: Setup an SPI DMA transfer.
 */
int spi_hal_dma_start(spi_hal_dev_t *me);

/**
 * @brief This function is doing all the work required for a DMA transfer.
 *   1. Initializes the SPI DMA.
 *   2. Setups an SPI DMA transfer.
 *   3. Starts the SPI DMA.
 *
 * @param addr Start address (frame memory address).
 * @param len Length of the transaction (in bytes).
 * @param dir Direction of the transfer (Rx/Tx).
 *
 * @note The start-address should be allocated using fmem_alloc() and aligned
 * with respect to the word size.
 */
int spi_hal_dma_transfer(spi_hal_dev_t *me, uint32_t addr, size_t len,
                         spi_ll_dma_dir_t dir);

/**
 * @brief Checks whether the DMA transfer is done or not.
 *
 * @return true If the transfer is done.
 * @return false If the transfer is not done.
 */
bool spi_hal_is_dma_done(spi_hal_dev_t *me);

/**
 * @brief Get the checksum calculated after DMA transfer is done (Rx only).
 *
 * @return Checksum of the data received by the DMA.
 */
uint32_t spi_hal_dma_checksum_get(spi_hal_dev_t *me);

/**
 * @brief Resets SPI DMA.
 *
 * @note SPI DMA should be reset after every transfer.
 */
void spi_hal_dma_reset(spi_hal_dev_t *me);

/**
 * @brief Returns number of transferred words by the DMA.
 *
 */
int spi_hal_dma_xfrd_words_get(spi_hal_dev_t *me);

/**
 * @brief Activates/Deactivates 80M mode.
 *
 * @param master80 1: Activate.
 *                 0: Deactivate.
 */
void spi_hal_master80_set(spi_hal_dev_t *me, uint8_t master80);

/**
 * @brief
 *
 * @param me
 * @return true
 * @return false
 */
bool spi_hal_tx_not_full(spi_hal_dev_t *me);

#endif /* SPI_HAL_H */
