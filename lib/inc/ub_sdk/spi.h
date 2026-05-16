/**
 * @file spi.h
 * @author Zakaria Abu Ailah (zabuailah@ubilite.com)
 * @brief SPI driver interface.
 *
 * This header file defines the structures and function prototypes for the SPI
 * driver. It provides functionality for initializing SPI handles, transmitting
 * and receiving data, and handling DMA operations.
 *
 * @version 0.1
 * @date 2024-07-30
 *
 * @copyright Copyright (c) 2024
 */

#ifndef SPI_H
#define SPI_H

#include "ub_sdk/hal/spi_hal.h"

/**
 * @brief SPI device identifier type.
 *
 * This typedef represents the SPI device identifier used to specify a
 * particular SPI device.
 */
typedef spi_ll_dev_id_t spi_dev_id_t;

/**
 * @brief SPI master configuration structure.
 *
 * Configuration settings specific to SPI master mode, including transfer mode,
 * bit ordering, clock settings, and timing.
 */
typedef struct spi_master_configuration {
	/** Transfer mode (single/dual/quad) */
	spi_ll_xfer_mode_t xfer_mode;

	/** Word size */
	spi_ll_wordsize_t wordsize;

	/** Bit order within a byte (MSB first or LSB first) */
	spi_ll_bit_endian_t bit_endian;

	/** Byte order within a word (MSB first or LSB first) */
	spi_ll_byte_endian_t byte_endian;

	/** SPI clock divisor */
	uint16_t clk_div;

	/** Clock polarity */
	uint8_t clk_pol;

	/** Clock phase */
	uint8_t clk_pha;

	/** Delay between slave select and clock (in clocks) */
	uint8_t dly_ss2clk;
} spi_master_conf_t;

/**
 * @brief SPI slave configuration structure.
 *
 * Configuration settings specific to SPI slave mode, including transfer mode,
 * bit ordering, and clock settings.
 */
typedef struct spi_slave_configuration {
	/** Transfer mode (single/dual/quad) */
	spi_ll_xfer_mode_t xfer_mode;

	/** Word size */
	spi_ll_wordsize_t wordsize;

	/** Bit order within a byte (MSB first or LSB first) */
	spi_ll_bit_endian_t bit_endian;

	/** Byte order within a word (MSB first or LSB first) */
	spi_ll_byte_endian_t byte_endian;

    /** Full or half duplex */
    spi_ll_duplex_t duplex;      

	/** Clock polarity */
	uint8_t clk_pol;

	/** Clock phase */
	uint8_t clk_pha;
} spi_slave_conf_t;

/**
 * @brief SPI configuration structure.
 *
 * Encapsulates the settings for an SPI peripheral, supporting both master and
 * slave modes.
 */
typedef struct spi_configuration {
	/** SPI operating mode (slave/master) */
	spi_ll_mode_t mode;

	union {
		/** Master configuration */
		spi_master_conf_t master;

		/** Slave configuration */
		spi_slave_conf_t slave;
	};
} spi_conf_t;

/**
 * @brief SPI handle type.
 *
 * This typedef represents a handle to an SPI device, used to interact with the
 * device.
 */
typedef struct spi_handle spi_handle_t;

/**
 * @brief SPI transaction type.
 *
 * This typedef represents a structure that holds the data and settings for a
 * single SPI transaction.
 */
typedef struct spi_transaction spi_transaction_t;

/**
 * @brief SPI timeout type.
 *
 * This typedef represents a timeout value in milliseconds for SPI operations.
 */
typedef uint32_t spi_timeout_t;

/**
 * @brief Constant for waiting indefinitely in SPI operations.
 *
 * This constant can be used to indicate that an SPI operation should wait
 * indefinitely.
 */
#define SPI_WAIT_FOREVER (0xFFFFFFFFUL)

/**
 * @brief SPI pin-muxing configuration function.
 */
typedef void (*spi_pmux_conf_fn_t)(void);

/**
 * @brief SPI handle structure.
 *
 * This structure holds the SPI hardware device and configuration.
 */
struct spi_handle {
	/** Pointer to the underlying SPI hardware device */
	spi_hal_dev_t *hal_dev;

	/** SPI LL configuration */
	spi_ll_conf_t conf;

	/** SPI pin-muxing configuration function */
	spi_pmux_conf_fn_t pmux_conf_fn;

	/** Pointer to the currently ongoing transaction */
	spi_transaction_t *trans;
};

/**
 * @brief SPI transaction structure.
 *
 * This structure contains the data and settings for a single SPI transaction.
 * It includes pointers to transmit and receive buffers, the length of the data
 * to be transferred, and callback functions for operations before and after
 * the transaction. Additionally, it includes internal variables used by the
 * driver that should not be modified by application code.
 */
struct spi_transaction {
	/**
	 * @brief Pointer to the buffer containing the control bytes.
	 *
	 * This buffer holds the control bytes that will be transmitted before the
	 * main data in the transaction. If no control data is required, this
	 * pointer should be set to NULL.
	 *
	 * @note This feature is supported only in master mode.
	 */
	uint8_t *tx_ctrl_buf;

	/**
	 * @brief Length of the header or control bytes buffer.
	 *
	 * This specifies the number of bytes in the control buffer that will be
	 * transmitted before the main data. If no control data is required, this
	 * length should be set to 0.
	 *
	 * @note This feature is supported only in master mode.
	 */
	size_t tx_ctrl_len;

	/**
	 * @brief Pointer to the Tx data buffer.
	 *
	 * This buffer holds the data to be transmitted over SPI.
	 */
	uint8_t *tx_buf;

	/**
	 * @brief Pointer to the Rx data buffer.
	 *
	 * This buffer holds the data received over SPI.
	 */
	uint8_t *rx_buf;

	/**
	 * @brief Length of data to be transferred.
	 *
	 * This specifies the number of bytes to be transmitted and received during
	 * the transaction.
	 */
	size_t len;

	/**
	 * @brief Length of received bytes.
	 *
	 * This is an output variable that indicates the actual number of bytes
	 * received during the transaction.
	 */
	size_t rx_len;

	/**
	 * @brief User argument.
	 */
	void *arg;

	/**
	 * @brief Callback function called before starting the transaction.
	 *
	 * This function is invoked before the SPI transaction begins. It can be
	 * used to prepare data or perform other pre-transaction tasks.
	 *
	 * @param trans_p Pointer to the SPI transaction structure.
	 */
	void (*pre_cb)(struct spi_transaction *trans_p);

	/**
	 * @brief Callback function called when the transaction completes.
	 *
	 * This function is invoked after the SPI transaction has completed. It
	 * can be used to process received data or perform other post-transaction
	 * tasks.
	 *
	 * @param trans_p Pointer to the SPI transaction structure.
	 */
	void (*post_cb)(struct spi_transaction *trans_p);

	/**
	 * @brief Error status of the transaction.
	 *
	 * This variable indicates the result of the transaction. It can be checked
	 * in the post callback function to determine if the transaction was
	 * successful or if an error occurred.
	 */
	ub_err_t err;

	/**
	 * @brief Internal variables used by the driver.
	 *
	 * This nested structure contains internal flags and handles used by the
	 * SPI driver to manage the transaction. These fields should not be
	 * modified by user code.
	 */
	struct {
		/** User handle */
		spi_handle_t *handle;

		/** Transaction type */
		uint8_t type;

		/** Transaction status */
		volatile uint8_t status;

		/** Flag indicates if slave-select asserted externally */
		uint8_t ss_asserted;

		/** Flag indicates if SPI was already acquired */
		uint8_t was_acquired;

		/** Enabled interrupt */
		spi_ll_intr_t intr;
	} _internal;
};

/**
 * @brief Initializes the SPI driver.
 *
 * This function initializes the SPI driver if it has not been initialized yet.
 * It sets up the necessary hardware configurations.
 *
 * @return UB_ERR_OK on success or if already initialized.
 */
ub_err_t spi_driver_init(void);

/**
 * @brief Initializes an SPI handle.
 *
 * This function sets up an SPI handle based on the provided device ID and
 * configuration. It verifies that the driver is initialized and that the
 * provided parameters are valid.
 *
 * @param[out] handle Pointer to the SPI handle structure to initialize.
 * @param[in] id The SPI device ID.
 * @param[in] conf Pointer to the SPI configuration structure.
 * @param[in] pmux_conf_fn SPI pin-muxing configuration function.
 */
ub_err_t spi_handle_init(spi_handle_t *handle, spi_dev_id_t id,
                         spi_conf_t *conf, spi_pmux_conf_fn_t pmux_conf_fn);

/**
 * @brief Transmits data over SPI in blocking mode.
 *
 * This function transmits data over SPI using the provided SPI handle and
 * blocks until the transmission is complete or a timeout occurs. It handles
 * both master and slave SPI modes and invokes pre- and post-callbacks if
 * provided.
 *
 * @param[in] handle Pointer to the SPI handle structure.
 * @param[in] trans Pointer to the SPI transaction structure containing data to
 * be transmitted.
 * @param[in] timeout Timeout value in milliseconds. If set to 0 or
 * SPI_WAIT_FOREVER, the function will wait indefinitely until the transmission
 * completes.
 *
 * @return ub_err_t
 *         - UB_ERR_OK: Transmission completed successfully.
 *         - UB_ERR_NOT_ALLOWED: SPI device could not be acquired.
 *         - UB_ERR_TIMEOUT: Transmission timed out before completion.
 *         - UB_ERR_INVALID_PARAM: One or more parameters were null.
 *
 * @note The data should fit within the SPI-Tx-FIFO; the data size in bytes
 * must be less than or equal to USPI_LL_FIFO_SIZE * word-size. Otherwise, use
 * the spi_transmit_dma() function.
 */
ub_err_t spi_transmit_blocking(spi_handle_t *handle, spi_transaction_t *trans,
                               spi_timeout_t timeout);

/**
 * @brief Receives data over SPI in blocking mode.
 *
 * This function receives data over SPI using the provided SPI handle and
 * blocks until the reception is complete or a timeout occurs. It handles both
 * master and slave SPI modes and invokes pre- and post-callbacks if provided.
 *
 * @param[in] handle Pointer to the SPI handle structure.
 * @param[in, out] trans Pointer to the SPI transaction structure containing
 * the buffer to store received data.
 * @param[in] timeout Timeout value in milliseconds. If set to 0 or
 * SPI_WAIT_FOREVER, the function will wait indefinitely until the reception
 * completes.
 *
 * @return ub_err_t
 *         - UB_ERR_OK: Reception completed successfully.
 *         - UB_ERR_NOT_ALLOWED: SPI device could not be acquired.
 *         - UB_ERR_TIMEOUT: Reception timed out before completion.
 *         - UB_ERR_INVALID_PARAM: One or more parameters were null.
 *
 * @note The data should fit within the SPI-Rx-FIFO; the data size in bytes
 * must be less than or equal to USPI_LL_FIFO_SIZE * word-size. Otherwise, use
 * the spi_receive_dma() function.
 */
ub_err_t spi_receive_blocking(spi_handle_t *handle, spi_transaction_t *trans,
                              spi_timeout_t timeout);

/**
 * @brief Transmits and receives data over SPI in blocking mode.
 *
 * This function transmits data and simultaneously receives data over SPI,
 * blocking until the transfer is complete or a timeout occurs. It handles both
 * master and slave SPI modes and invokes pre- and post-callbacks if provided.
 *
 * @param[in] handle Pointer to the SPI handle structure.
 * @param[in, out] trans Pointer to the SPI transaction structure containing
 * the buffers for transmitting and receiving data.
 * @param[in] timeout Timeout value in milliseconds. If set to 0 or
 * SPI_WAIT_FOREVER, the function will wait indefinitely until the transmission
 * and reception complete.
 *
 * @return ub_err_t
 *         - UB_ERR_OK: Transmission and reception completed successfully.
 *         - UB_ERR_NOT_ALLOWED: SPI device could not be acquired.
 *         - UB_ERR_TIMEOUT: Transmission or reception timed out before
 * completion.
 *         - UB_ERR_INVALID_PARAM: One or more parameters were null.
 *
 * @note The data should fit within the SPI-Tx-FIFO and SPI-Rx-FIFO; the data
 * size in bytes must be less than or equal to USPI_LL_FIFO_SIZE * word-size.
 * Otherwise, use the half-duplex DMA functions spi_transmit_dma() and
 * spi_receive_dma() to transfer data.
 */
ub_err_t spi_transmit_receive_blocking(spi_handle_t      *handle,
                                       spi_transaction_t *trans,
                                       spi_timeout_t      timeout);

/**
 * @brief Transmits data over SPI in non-blocking mode.
 *
 * This function transmits data over SPI using the provided SPI handle and
 * transaction structure in a non-blocking manner. It returns immediately after
 * starting the transmission, allowing the application to continue processing
 * other tasks while the transmission completes asynchronously.
 *
 * If a timeout is provided (non-zero and not SPI_WAIT_FOREVER), a timer is
 * allocated and started to track the transaction duration. If the timer
 * expires before the transmission completes, the transaction is considered
 * failed due to a timeout.
 *
 * The function sets up the necessary SPI interrupts and FIFO management,
 * invokes the pre-transaction callback (if provided), and initiates the
 * transmission. The post-transaction callback (if provided) will be invoked
 * in the ISR handler upon completion of the transmission.
 *
 * The function returns immediately after starting the transmission. The
 * actual data transfer and completion are handled asynchronously through
 * interrupts.
 *
 * @param[in] handle Pointer to the SPI handle structure.
 * @param[in] trans Pointer to the SPI transaction structure containing the
 * data to transmit.
 * @param[in] timeout Timeout value in milliseconds. If set to 0 or
 * SPI_WAIT_FOREVER, no timeout is applied. Otherwise, the transaction will
 * timeout if it exceeds the specified duration.
 *
 * @return ub_err_t
 *         - UB_ERR_OK: Transmission initiated successfully.
 *         - UB_ERR_NOT_FOUND: Timer could not be allocated (if timeout is
 * set).
 *         - UB_ERR_NOT_ALLOWED: SPI device could not be acquired.
 *         - UB_ERR_INVALID_PARAM: One or more parameters were null.
 *
 * @note The data should fit within the SPI-Tx-FIFO; the data size in bytes
 * must be less than or equal to USPI_LL_FIFO_SIZE * word-size. Otherwise, use
 * the spi_transmit_dma() function.
 */
ub_err_t spi_transmit_nonblocking(spi_handle_t      *handle,
                                  spi_transaction_t *trans,
                                  spi_timeout_t      timeout);

/**
 * @brief Receives data over SPI in non-blocking mode.
 *
 * This function initiates the reception of data over SPI using the provided
 * SPI handle and transaction structure in a non-blocking manner. It returns
 * immediately after starting the reception, allowing the application to
 * continue processing other tasks while the reception completes
 * asynchronously.
 *
 * If a timeout is provided (non-zero and not SPI_WAIT_FOREVER), a timer is
 * allocated and started to track the transaction duration. If the timer
 * expires before the reception completes, the transaction is considered failed
 * due to a timeout.
 *
 * The function sets up the necessary SPI interrupts and FIFO management,
 * invokes the pre-transaction callback (if provided), and initiates the
 * reception. The received data is processed in the ISR handler, where the
 * post-transaction callback (if provided) will also be invoked upon
 * completion.
 *
 * The function returns immediately after starting the reception. The
 * actual data reception and completion are handled asynchronously through
 * interrupts.
 *
 * @param[in] handle Pointer to the SPI handle structure.
 * @param[in] trans Pointer to the SPI transaction structure that will receive
 * the data.
 * @param[in] timeout Timeout value in milliseconds. If set to 0 or
 * SPI_WAIT_FOREVER, no timeout is applied. Otherwise, the transaction will
 * timeout if it exceeds the specified duration.
 *
 * @return ub_err_t
 *         - UB_ERR_OK: Reception initiated successfully.
 *         - UB_ERR_NOT_FOUND: Timer could not be allocated (if timeout is
 * set).
 *         - UB_ERR_NOT_ALLOWED: SPI device could not be acquired.
 *         - UB_ERR_INVALID_PARAM: One or more parameters were null.
 *
 * @note The data should fit within the SPI-Tx-FIFO; the data size in bytes
 * must be less than or equal to USPI_LL_FIFO_SIZE * word-size. Otherwise, use
 * the spi_transmit_dma() function.
 */
ub_err_t spi_receive_nonblocking(spi_handle_t      *handle,
                                 spi_transaction_t *trans,
                                 spi_timeout_t      timeout);

/**
 * @brief Transmits and receives data over SPI in non-blocking mode.
 *
 * This function initiates the simultaneous transmission and reception of data
 * over SPI using the provided SPI handle and transaction structure in a
 * non-blocking manner. It returns immediately after starting the operation,
 * allowing the application to continue processing other tasks while the SPI
 * transaction completes asynchronously.
 *
 * If a timeout is provided (non-zero and not SPI_WAIT_FOREVER), a timer is
 * allocated and started to track the transaction duration. If the timer
 * expires before the transaction completes, the transaction is considered
 * failed due to a timeout.
 *
 * The function sets up the necessary SPI interrupts and FIFO management,
 * invokes the pre-transaction callback (if provided), and initiates the
 * transmission and reception. The received data is processed in the ISR
 * handler, where the post-transaction callback (if provided) will also be
 * invoked upon completion.
 *
 * The function returns immediately after starting the transmission and
 * reception. The actual data handling and transaction completion are handled
 * asynchronously through interrupts.
 *
 * @param[in] handle Pointer to the SPI handle structure.
 * @param[in] trans Pointer to the SPI transaction structure that will manage
 * the data transmission and reception.
 * @param[in] timeout Timeout value in milliseconds. If set to 0 or
 * SPI_WAIT_FOREVER, no timeout is applied. Otherwise, the transaction will
 * timeout if it exceeds the specified duration.
 *
 * @return ub_err_t
 *         - UB_ERR_OK: Transmission and reception initiated successfully.
 *         - UB_ERR_NOT_FOUND: Timer could not be allocated (if timeout is
 * set).
 *         - UB_ERR_NOT_ALLOWED: SPI device could not be acquired.
 *         - UB_ERR_INVALID_PARAM: One or more parameters were null.
 *
 * @note The data should fit within the SPI-Tx-FIFO and SPI-Rx-FIFO; the data
 * size in bytes must be less than or equal to USPI_LL_FIFO_SIZE * word-size.
 * Otherwise, use the spi_transmit_dma() function.
 */
ub_err_t spi_transmit_receive_nonblocking(spi_handle_t      *handle,
                                          spi_transaction_t *trans,
                                          spi_timeout_t      timeout);

/**
 * @brief Transmits data over SPI using DMA in non-blocking mode.
 *
 * This function initiates a DMA-based transmission of data over SPI using
 * the provided SPI handle and transaction structure in a non-blocking
 * manner. It returns immediately after starting the operation, allowing the
 * application to continue processing other tasks while the SPI transaction
 * completes asynchronously.
 *
 * If a timeout is provided (non-zero and not SPI_WAIT_FOREVER), a timer is
 * allocated and started to track the transaction duration. If the timer
 * expires before the transaction completes, the transaction is considered
 * failed due to a timeout.
 *
 * The function sets up the necessary SPI interrupts and DMA transfer,
 * invokes the pre-transaction callback (if provided), and initiates the
 * transmission. The actual data handling and transaction completion are
 * managed asynchronously via DMA and interrupts.
 *
 * The function returns immediately after starting the transmission.
 * The actual data handling and transaction completion are handled
 * asynchronously through DMA and interrupts.
 *
 * @param[in] handle Pointer to the SPI handle structure.
 * @param[in] trans Pointer to the SPI transaction structure that will manage
 * the data transmission.
 * @param[in] timeout Timeout value in milliseconds. If set to 0 or
 * SPI_WAIT_FOREVER, no timeout is applied. Otherwise, the transaction will
 * timeout if it exceeds the specified duration.
 *
 * @return ub_err_t
 *         - UB_ERR_OK: Transmission initiated successfully.
 *         - UB_ERR_NOT_FOUND: Timer could not be allocated (if timeout is
 * set).
 *         - UB_ERR_NOT_ALLOWED: SPI device could not be acquired.
 *         - UB_ERR_INVALID_PARAM: One or more parameters were null.
 */
ub_err_t spi_transmit_dma(spi_handle_t *handle, spi_transaction_t *trans,
                          spi_timeout_t timeout);

/**
 * @brief Receives data over SPI using DMA in non-blocking mode.
 *
 * This function initiates a DMA-based reception of data over SPI using
 * the provided SPI handle and transaction structure in a non-blocking
 * manner. It returns immediately after starting the operation, allowing the
 * application to continue processing other tasks while the SPI transaction
 * completes asynchronously.
 *
 * If a timeout is provided (non-zero and not SPI_WAIT_FOREVER), a timer is
 * allocated and started to track the transaction duration. If the timer
 * expires before the transaction completes, the transaction is considered
 * failed due to a timeout.
 *
 * The function sets up the necessary SPI interrupts and DMA transfer,
 * invokes the pre-transaction callback (if provided), and initiates the
 * reception. The actual data handling and transaction completion are
 * managed asynchronously via DMA and interrupts.
 *
 * The function returns immediately after starting the reception.
 * The actual data handling and transaction completion are handled
 * asynchronously through DMA and interrupts.
 *
 * @param[in] handle Pointer to the SPI handle structure.
 * @param[in] trans Pointer to the SPI transaction structure that will manage
 * the data reception.
 * @param[in] timeout Timeout value in milliseconds. If set to 0 or
 * SPI_WAIT_FOREVER, no timeout is applied. Otherwise, the transaction will
 * timeout if it exceeds the specified duration.
 *
 * @return ub_err_t
 *         - UB_ERR_OK: Reception initiated successfully.
 *         - UB_ERR_NOT_FOUND: Timer could not be allocated (if timeout is
 * set).
 *         - UB_ERR_NOT_ALLOWED: SPI device could not be acquired.
 *         - UB_ERR_INVALID_PARAM: One or more parameters were null.
 */
ub_err_t spi_receive_dma(spi_handle_t *handle, spi_transaction_t *trans,
                         spi_timeout_t timeout);

/**
 * @brief Aborts an ongoing SPI transaction.
 *
 * This function aborts an ongoing SPI transaction associated with the given
 * SPI handle. It handles different scenarios such as disabling interrupts,
 * deasserting slave-select, and resetting DMA if necessary. The transaction is
 * marked as aborted, and the associated error status is updated. The function
 * also releases the SPI device if it was acquired during the transaction.
 *
 * @param[in] handle Pointer to the SPI handle structure.
 *
 * @return ub_err_t
 *         - UB_ERR_OK: The transaction was successfully aborted or no active
 *                      transaction was found.
 *         - UB_ERR_INVALID_PARAM: The handle or the transaction is null.
 *         - UB_ERR_ABORTED: The transaction was aborted and marked as such.
 *
 * @note This function should be called only if a transaction is in progress.
 */
ub_err_t spi_transaction_abort(spi_handle_t *handle);

#endif /* SPI_H */
