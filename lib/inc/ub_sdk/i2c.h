#ifndef I2C_H_
#define I2C_H_

#include "ub_sdk/platform/common.h"
#include "ub_sdk/hal/i2c_hal.h"

/**
 * @brief I2C mode of transfer
 */
enum i2c_rw {
	I2C_WRITE = 0, /*!< I2C write */
	I2C_READ       /*!< I2C read */
};

/**
 * @brief I2C ACK wait
 */
enum i2c_ack {
	I2C_ACK_DIS = 0, /*!< don't wait for ACK  */
	I2C_ACK_EN       /*!< wait for ACK  */
};

/**************************************
 *
 * 				I2C SLAVE
 *
 **************************************/

/**
 * @brief Initializes I2C slave with provided address
 *
 * @param addr I2C Slave Address
 * @param enable 1 enable, 0 disable
 * @param interrupt 1 enable, 0 disable
 * @param internal_addressing 1 enable, 0 disable
 */
void i2c_slave_init(uint16_t const addr, uint8_t const enable,
                    uint8_t const interrupt,
                    uint8_t const internal_addressing);

/**
 * @brief Enables/Disables I2C slave
 *
 * @param enable 1 enable, 0 disable
 */
void i2c_slave_enable(uint8_t const enable);

/**
 * @brief Writes one byte to specified register address
 *
 * @param reg internal register address
 * @param byte byte to write
 */
void i2c_slave_byte_write(uint8_t const reg, uint8_t const byte);

/**
 * @brief Reads one byte from specified register address @p reg
 *
 * @param reg internal register address
 * @param byte pointer to save read byte
 */
void i2c_slave_byte_read(uint8_t const reg, uint8_t *const byte);

/**
 * @brief Writes @p data into i2c slave memory starting @p start_addr
 *
 * @param start_addr starting memory address to write data
 * @param data pointer to data to write to memory
 * @param data_len length of data to write
 */
uint8_t i2c_slave_write(uint8_t const start_addr, uint8_t const *const data,
                        uint8_t const data_len);

/**
 * @brief Reads @p data_len bytes @p data from i2c slave memory starting @p
 * start_addr
 *
 * @param start_addr starting memory address to read data
 * @param data pointer to data to store read memory
 * @param data_len length of data to read
 */
uint8_t i2c_slave_read(uint8_t const start_addr, uint8_t const *const data,
                       uint8_t const data_len);

/*******************************************************************************
 *
 * 				I2C MASTER
 *
 ******************************************************************************/

/*******************************************************************************
 *  Operations APIs
 ******************************************************************************/

/**
 * @brief Checks if command FIFO is full
 *
 * @return 1 for full
 * @return 0 for not full
 */
uint8_t i2c_master_cmd_fifo_full();

/**
 * @brief Checks if read FIFO is not empty
 *
 * @return 1 for not empty
 * @return 0 for empty
 */
uint8_t i2c_master_read_fifo_not_empty();

/**
 * @brief Checks if there was any error
 *
 * @return 1 for error
 * @return 1 for no error
 */
uint8_t i2c_master_err();

/**
 * @brief Initializes I2C master with provided parameters
 *
 * @param enable 1 enable, 0 disable
 * @param clkdiv clock Divider
 * @param intr_bmp interrupt bitmap, check @p i2c_intr_t for values
 */
void i2c_master_init(uint8_t const enable, uint16_t const clkdiv,
                     uint8_t intr_bmp);

/**
 * @brief Enables/Disables I2C master
 *
 * @param enable 1 enable, 0 disable
 */
void i2c_master_enable(uint8_t const enable);

/**
 * @brief Sets Master watermark level
 *
 * @param wm watermark level
 */
void i2c_master_set_wm(uint16_t const wm);

/**
 * @brief Issues a read command
 *
 * @param last whether this is the last byte to read
 *
 * @details Buffer one byte from the slave into master's read data FIFO to pop
 * later
 */
uint8_t i2c_master_byte_buffer(uint8_t const last);

/**
 * @brief Pops one byte from the read data FIFO
 */
uint8_t i2c_master_byte_pop(void);

/**
 * @brief Issues a read command and pop
 *
 * @param byte pointer to byte variable to store read byte
 * @param last whether this is the last byte to read
 *
 * @details Similar to i2c_master_byte_buffer(), wait, then
 * i2c_master_byte_pop()
 */
uint8_t i2c_master_byte_read(uint8_t *const byte, uint8_t const last);

/**
 * @brief Writes one byte @p byte to the slave
 *
 * @param byte byte to write to slave
 * @param ack whether to wait for ACK or not
 */
uint8_t i2c_master_byte_write(uint8_t const byte, enum i2c_ack const ack);

/*******************************************************************************
 *  Transfer APIs
 ******************************************************************************/

/**
 * @brief Starts an I2C transfer to the specified slave address in read/write
 * mode
 *
 * @param address I2C slave address
 * @param ten_bit whether the I2C slave is 10-bit-addressed (NXP-compliant)
 * @param rw mode of transfer I2C_WRITE or I2C_READ
 *
 * @warning some chips use non-NXP compliant 10-bit addressing and therefore
 * any API that uses this API won't work with it
 */
uint8_t i2c_master_transfer_start(uint16_t const address, bool const ten_bit,
                                  enum i2c_rw const rw);

/**
 * @brief Stops an active I2C transfer
 *
 * @return 1 on success
 * @return 0 on fail
 *
 * @warning uses @p i2c_master_transfer_start()
 */
uint8_t i2c_master_transfer_stop();

/**
 * @brief Initiate a transfer and send one byte to the slave
 *
 * @param slave_addr I2C slave address
 * @param ten_bit whether the I2C slave is 10-bit-addressed (NXP-compliant)
 * @param reg_addr internal register address, (-1 if not needed)
 * @param byte byte to send to slave
 * @return 1 on success
 * @return 0 on fail
 *
 * @warning uses @p i2c_master_transfer_start()
 */
uint8_t i2c_master_byte_send(uint16_t const slave_addr, bool const ten_bit,
                             int8_t const reg_addr, uint8_t const byte);

/**
 * @brief Initiate a transfer and receive one byte from the slave
 *
 * @param slave_addr I2C slave address
 * @param ten_bit whether the I2C slave is 10-bit-addressed (NXP-compliant)
 * @param reg_addr internal register address, (-1 if not needed)
 * @param byte byte to send to slave
 * @return 1 on success
 * @return 0 on fail
 *
 * @warning uses @p i2c_master_transfer_start()
 */
uint8_t i2c_master_byte_recv(uint16_t const slave_addr, bool const ten_bit,
                             int8_t const reg_addr, uint8_t *const byte);

/**
 * @brief Initiate a transfer and send @p bytes_to_send bytes to the slave
 *
 * @param[in] slave_addr I2C slave address
 * @param[in] ten_bit whether the I2C slave is 10-bit-addressed (NXP-compliant)
 * @param[in] reg_addr internal register address, (-1 if not needed)
 * @param[in] tx_data pointer to data to send
 * @param[in] bytes_to_send number of bytes to send
 * @return 1 on success
 * @return 0 on fail
 *
 * @warning uses @p i2c_master_transfer_start()
 */
uint8_t i2c_master_send(uint16_t const slave_addr, bool const ten_bit,
                        int8_t const reg_addr, uint8_t *const tx_data,
                        uint8_t const bytes_to_send);

/**
 * @brief Initiate a transfer and receive @p bytes_to_recv byte from the slave
 *
 * @param[in] slave_addr I2C slave address
 * @param[in] ten_bit whether the I2C slave is 10-bit-addressed (NXP-compliant)
 * @param[in] reg_addr internal register address, (-1 if not needed)
 * @param[in] rx_data pointer to buffer to recv data into
 * @param[in] bytes_to_recv number of bytes to recv
 * @param[out] bytes_recvd number of bytes received
 * @return 1 on success
 * @return 0 on fail
 *
 * @warning uses @p i2c_master_transfer_start()
 */
uint8_t i2c_master_recv(uint16_t const slave_addr, bool const ten_bit,
                        int8_t const reg_addr, uint8_t *const rx_data,
                        uint8_t const  bytes_to_recv,
                        uint8_t *const bytes_recvd);

/**
 * @brief Send @p bytes_to_send bytes then receive @p bytes_to_recv bytes from
 * the slave whose address is @p slave_addr
 *
 * @param[in] slave_addr I2C slave address
 * @param[in] ten_bit whether the I2C slave is 10-bit-addressed (NXP-compliant)
 * @param[in] reg_addr internal register address, (-1 if not needed)
 * @param[in] tx_data pointer to data to send
 * @param[in] bytes_to_send number of bytes to send
 * @param[in] rx_data pointer to buffer to recv data into
 * @param[in] bytes_to_recv number of bytes to recv
 * @param[out] bytes_recvd number of bytes received
 * @return 1 on success
 * @return 0 on fail
 *
 * @warning uses @p i2c_master_transfer_start()
 */
uint8_t i2c_master_transfer(uint16_t const slave_addr, bool const ten_bit,
                            int8_t const reg_addr, uint8_t *const tx_data,
                            uint8_t const  bytes_to_send,
                            uint8_t *const rx_data,
                            uint8_t const  bytes_to_recv,
                            uint8_t *const bytes_recvd);

/**
 * @brief Initiate a transfer to receive @p num_bytes from the slave but
 * without actually popping the RX FIFO
 *
 * @param[in] slave_addr I2C slave address
 * @param[in] ten_bit whether the I2C slave is 10-bit-addressed (NXP-compliant)
 * @param[in] reg_addr internal register address, (-1 if not needed)
 * @param[in] num_bytes number of bytes to poll
 * @return 1 on success
 * @return 0 on fail
 *
 * @warning uses @p i2c_master_transfer_start()
 */
uint8_t i2c_master_poll(uint16_t const slave_addr, bool const ten_bit,
                        int8_t const reg_addr, uint8_t const num_bytes);

/*******************************************************************************
 *  DMA APIs
 ******************************************************************************/

/**
 * @brief Setup DMA controller to transfer data from memory to I2C
 *
 * @param enable enable/disable DMA
 * @param xfer_dir Transfer direction (TX/RX)
 * @param addr FMEM starting address
 * @param len Transfer length
 *
 * @note @p addr has to be allocated from frame memory using @p fmem_alloc()
 */
void i2c_dma_setup(uint8_t const enable, i2c_xfer_dir_t xfer_dir, void *addr,
                   size_t len);

/**
 * @brief Stops I2C dma
 */
void i2c_master_dma_stop();

#endif /* I2C_H_ */
