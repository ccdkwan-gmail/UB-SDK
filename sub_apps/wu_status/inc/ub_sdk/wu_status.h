#ifndef WAKEUP_STATE_H
#define WAKEUP_STATE_H

#include "ub_sdk/platform/common.h"
#include "ub_sdk/wlan/wlan_structs.h"

typedef STRUCT_PACKED_BEGIN struct {
	wlan_role_t         oper_mode;         /* enum wlan_role_t */
	wlan_station_mode_t oper_mode_station; /* enum wlan_station_mode */
	uint8_t             crc8;
} STRUCT_PACKED_STRUCT flash_wu_status_t;

/* DMEM SETTERS/GETTERS */

/**
 * @brief Gets wu_status mode saved in dmem
 *
 * @return wu_status
 */
flash_wu_status_t *wu_get_status();

/**
 * @brief Gets operation mode saved in dmem
 *
 * @return operation mode
 */
uint8_t wu_get_oper_mode();

/**
 * @brief Gets sta operation mode saved in dmem
 *
 * @return sta operation mode
 */
uint8_t wu_get_sta_oper_mode();

/**
 * @brief Gets crc8 saved in dmem
 *
 * @return crc8
 */
uint8_t wu_get_crc8();

/**
 * @brief Sets wu_status mode in dmem
 */
void wu_set_status(flash_wu_status_t _wu_status);

/**
 * @brief Sets oper mode in dmem
 */
void wu_set_oper_mode(uint8_t _oper_mode);

/**
 * @brief Sets sta oper mode in dmem
 */
void wu_set_sta_oper_mode(enum wlan_station_mode _oper_mode_sta);

/**
 * @brief Sets crc8 in dmem
 */
void wu_set_crc8(uint8_t crc8);

/**
 * @brief Returns true if crc8 of wu status is valid
 *
 * @return true
 * @return false
 */
bool wu_crc8_is_valid();

/* FLASH SETTERS/GETTERS */

/**
 * @brief Writes STA mode and STA oper mode to flash
 */
void wu_flash_set_station_mode(enum wlan_station_mode oper_mode_sta);

/**
 * @brief Writes SoftAP mode to flash
 */
void wu_flash_set_ap_mode();

/**
 * @brief Writes wu_status to flash
 */
void wu_flash_write();

/**
 * @brief Reads wu_status from flash
 */
void wu_flash_read_status();

#endif /* WAKEUP_STATE_H */
