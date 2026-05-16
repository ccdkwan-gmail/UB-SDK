#ifndef UB_SPI_CTRL_H
#define UB_SPI_CTRL_H

#include "ub_sdk/platform/common.h"
#include "ub_sdk/spi.h"

/**
 * @brief Acquires an SPI device.
 *
 * This function attempts to acquire an SPI device for exclusive use.
 * If the device is already acquired or the lock cannot be obtained, the
 * function returns false.
 *
 * @param[in] handle Pointer to the SPI handle structure.
 * @return true if the device was successfully acquired, false otherwise.
 */
bool spi_ctrl_acquire(spi_handle_t *handle);

/**
 * @brief Releases an acquired SPI device.
 *
 * This function releases a previously acquired SPI device, allowing it to be
 * acquired by another user. If the device is not currently acquired by the
 * provided handle, the function returns false.
 *
 * @param[in] handle Pointer to the SPI handle structure.
 * @return true if the device was successfully released, false otherwise.
 */
bool spi_ctrl_release(spi_handle_t *handle);

/**
 * @brief Checks if an SPI device is acquired.
 *
 * This function checks whether the specified SPI device is currently acquired.
 *
 * @param[in] id The ID of the SPI device to check.
 * @return true if the device is acquired, false otherwise.
 */
bool spi_ctrl_is_acquired(spi_ll_dev_id_t id);

#endif /* UB_SPI_CTRL_H */
