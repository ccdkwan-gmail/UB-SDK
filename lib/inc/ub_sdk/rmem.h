#ifndef RMEM_H
#define RMEM_H

#include "ub_sdk/platform/common.h"

/**
 * @brief Copy from DMEM to RMEM
 * 
 * @param dst addr in RMEM
 * @param src addr in DMEM
 * @param size_bytes 
 */
void rmemcpy(uint8_t *dst, uint8_t *src, uint32_t size_bytes);

/**
 * @brief Set winbond flag to load mini app on next boot
 *
 */
void load_mini_app();

/**
 * @brief Set winbond flag to load main app on next boot
 *
 */
void load_main_app();

/**
 * @brief Gets the mainapp load time from flash to RAM in microseconds
 * 
 * @return time in us
 */
uint16_t get_mainapp_load_time_us();

/**
 * @brief Get the mini app load time from flash to RAM in microseconds
 * 
 * @return time in us
 */
uint16_t get_mini_app_load_time_us();

/**
 * @brief Get the bl load time us  from flash to RAM in microseconds
 * 
 * @return time in us
 */
uint16_t get_bl_load_time_us();

/**
 * @brief Check in RMEM if flash is encrypted
 * 
 * @return true 
 * @return false 
 */
bool rmem_is_flash_encrypted();

#endif /* RMEM_H */

