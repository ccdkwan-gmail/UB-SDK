#ifndef FLASH_H
#define FLASH_H

#include "ub_sdk/platform/common.h"

#if CONFIG_XIP_EN
#include "ub_sdk/hal/flash_xip_hal.h"

typedef struct flash_xip_s {
	flash_xip_hal_dev_t *hal_dev;
} flash_xip_t;

#endif /* CONFIG_XIP_EN */

/**
 * @brief acquires flash pmux and spi
 *
 */
void flash_init();

/**
 * @brief Sets Bootloader in SW program mode
 */
void flash_set_program_mode(bool en);

/**
 * @brief Returns the current active slot
 */
uint8_t flash_get_active_app();

/**
 * @brief Returns index of the other slot
 *
 * @return uint8_t
 */
uint8_t flash_get_other_slot_idx();

/**
 * @brief Returns if BL is in SW program mdoe
 *
 * @return true
 * @return false
 */
bool flash_is_in_sw_program_mode();

/**
 * @brief Switches the active slot in flash which takes effect after reboot
 *
 */
void flash_switch_apps();

/**
 * @brief returns user section start addr in flash
 *
 * @return uint32_t
 */
uint32_t flash_get_user_section_start_addr();

/**
 * @brief Write within user flash permissible section
 *
 * @param start_address flash address to start writing to
 * @param data pointer to where to read data needs to be written to flash
 * @param size_bytes size of data to read in bytes
 * @return UB_ERR_INVALID_PARAM if not user region
 * @return UB_ERR_FAILURE if try to write more than 1 sector at a time
 * @return UB_ERR_OK on success
 */
ub_err_t flash_user_write(uint32_t start_address, uint8_t *data,
                          uint32_t size_bytes);

/**
 * @brief Read within user flash permissible section
 *
 * @param[in] start_address flash address to start reading from
 * @param[out] data pointer to where to store the read flash data
 * @param[in] size_bytes size of data to read in bytes
 */
void flash_user_read(uint32_t start_address, uint8_t *data,
                     uint32_t size_bytes);

/**
 * @brief Calculate CRC8
 *
 * @param[in] data pointer to start of data
 * @param[in] len data length
 * @return CRC8
 */
uint8_t flash_calculate_crc8(const uint8_t *data, uint16_t len);

/**
 * @brief Erase user data from flash
 *
 */
void flash_erase_usr_data();

/**
 * @brief Erase prov data from flash
 *
 */
void flash_erase_prov_data();

#if CONFIG_XIP_EN

/**
 * @brief Initialize Flash XIP LL ctors
 *
 */
void flash_xip_init();

/**
 * @brief Configure and enable xip
 *
 * @param me
 */
void flash_xip_en(flash_xip_t *me);

/**
 * @brief Constructs me->hal_dev
 *
 * @param me
 * @param id
 */
void flash_xip_ctor(flash_xip_t *me, flash_xip_ll_dev_id_t id);

#endif /* CONFIG_XIP_EN */

#endif /* FLASH_H */
