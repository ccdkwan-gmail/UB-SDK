#ifndef I2C_HAL_H
#define I2C_HAL_H

#include "ub_sdk/platform/common.h"

#include "ub_sdk/soc/i2c/i2c_slave_caps.h"
#include "ub_sdk/soc/i2c/i2c_slave_types.h"

#include "ub_sdk/soc/i2c/i2c_master_caps.h"
#include "ub_sdk/soc/i2c/i2c_master_types.h"

#include "ub_sdk/soc/i2c/i2c_types.h"

typedef void (*i2c_master_dmac_isr_handler_fn)();

/*******************************************************************************
 * I2C Slave
 ******************************************************************************/

/**
 * @brief Initializes I2C slave with provided address
 *
 * @param addr I2C Slave Address
 * @param enable 1 enable, 0 disable
 * @param interrupt 1 enable, 0 disable
 * @param internal_addressing 1 enable, 0 disable
 */
void i2c_hal_slave_init(uint16_t const addr, uint8_t const enable,
                        uint8_t const interrupt,
                        uint8_t const internal_addressing);

/**
 * @brief Enables/Disables I2C slave
 *
 * @param enable 1 enable, 0 disable
 */
void i2c_hal_slave_enable(uint8_t const enable);

/**
 * @brief Enable I2C slave interrupt
 *
 * @param enable 1 for enable
 */
void i2c_hal_slave_intr_enable(uint8_t const enable);

/**
 * @brief  Writes one byte to specified register address
 *
 * @param address internal register address
 * @param byte byte to write
 */
void i2c_hal_slave_write_byte_to(uint8_t const address, uint8_t const byte);

/**
 * @brief Reads one byte from specified register address @p address
 *
 * @param address internal register address
 * @param byte pointer to save read byte
 */
void i2c_hal_slave_read_byte_from(uint8_t const address, uint8_t *const byte);

/**
 * @brief Read I2C slave FIFO
 *
 * @param[out] addr transaction address
 * @param[out] data byte
 * @param[out] rw read (0) or write (1)
 * @return true when FIFO is not empty
 * @return false when FIFO is empty
 */
bool i2c_hal_slave_fifo_pop(uint8_t *addr, uint8_t *data, i2c_trans_t *rw);

/**
 * @brief Get FIFO size
 *
 * @return FIFO size
 */
uint8_t i2c_hal_slave_fifo_size(void);

/**
 * @brief Whether clock strectch is supported by the HW
 *
 * @return true
 * @return false
 */
bool i2c_hal_slave_clk_stretch_supp();

/**
 * @brief Clocok stretch
 *
 * @param enable 1 or 0
 */
void i2c_hal_slave_clock_stretch(bool enable);

/*******************************************************************************
 * I2C Master
 ******************************************************************************/

/**
 * @brief Check whether I2C master command FIFO is full
 *
 * @return 1 if full
 */
uint8_t i2c_hal_master_cmd_fifo_full();

/**
 * @brief Check whether I2C master read FIFO is not empty
 *
 * @return 1 if not empty
 */
uint8_t i2c_hal_master_read_fifo_not_empty();

/**
 * @brief Check if there is an ACK from the slave
 *
 * @return 1 if yes
 */
uint8_t i2c_hal_master_ack();

/**
 * @brief Check if there is any error
 *
 * @return 1 if yes
 */
uint8_t i2c_hal_master_err();

/**
 * @brief Wait for all commands to leave the command FIFO
 *
 * @return 1 for success
 * @return 0 for timeout
 */
uint8_t i2c_hal_master_tx_all_wait();

/**
 * @brief Wait for data to become available on the read data FIFO
 *
 * @return 1 for available
 * @return 0 for timeout
 */
uint8_t i2c_hal_master_rx_data_wait();

/**
 * @brief Pop a byte from the read data FIFO
 *
 * @return byte popped
 */
uint8_t i2c_hal_master_byte_pop();

/**
 * @brief Initialize I2C master
 *
 * @param enable 1 for enable
 * @param clkdiv clock divisor
 * @param intr_bmp interrupt bitmap
 */
void i2c_hal_master_init(uint8_t const enable, uint16_t const clkdiv,
                         uint8_t intr_bmp);

/**
 * @brief Enable I2C master
 *
 * @param enable 1 for enable
 */
void i2c_hal_master_enable(uint8_t const enable);

/**
 * @brief Enqueue command @p cmd into the command FIFO
 *
 * @param cmd command to enqueue
 * @return 1 for success
 * @return 0 for full
 */
uint8_t i2c_hal_master_cmd_enqueue(uint8_t const cmd);

/**
 * @brief Get read FIFO size
 *
 * @return size in bytes
 */
uint8_t i2c_hal_master_read_fifo_size(void);

/**
 * @brief Set watermark
 *
 * @param wm watermark value
 */
void i2c_hal_master_set_wm(uint16_t const wm);

/**
 * @brief Setup DMA Controller to be used with I2C master
 *
 * @param enable 1 for enable
 * @param xfer_dir transfer direction (check @p i2c_xfer_dir_t for values)
 * @param addr pointer to data
 * @param len length of data
 */
void i2c_hal_dma_setup(uint8_t const enable, i2c_xfer_dir_t xfer_dir,
                       void *addr, size_t len);

/**
 * @brief Configure DMA for I2C master
 *
 * @param enable 1 for enable
 * @param xfer_dir transfer direction
 * @param slave_addr slave address
 * @param ten_bit whether slave address is 10-bit
 * @param internal_addressing whether slave supports internal addressing
 * @param slave_internal_address slave's internal address (only if @p
 * internal_addressing is 1)
 */
void i2c_hal_master_dma_config(uint8_t const enable, uint8_t xfer_dir,
                               uint16_t const slave_addr, bool const ten_bit,
                               const uint8_t internal_addressing,
                               const uint8_t slave_internal_address);

/**
 * @brief Enable I2C master interrupt for DMA controller
 *
 * @param handler handler to call when interrupt is called
 *
 * @warning the interrupt is not cleared on its own and thus the @p handler
 * must call @p i2c_hal_master_dmac_intr_clear to clear it
 */
void i2c_hal_master_dmac_intr_enable(void (*handler)());

/**
 * @brief Clear DMA controller interrupt
 */
void i2c_hal_master_dmac_intr_clear();

/**
 * @brief Stop the DMA controller used with I2C master
 */
void i2c_hal_master_dma_stop();

#endif /* I2C_HAL_H */
