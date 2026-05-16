#ifndef FLASH_XIP_HAL_H
#define FLASH_XIP_HAL_H

#include "ub_sdk/platform/common.h"

#include "ub_sdk/soc/flash_xip/flash_xip_caps.h"
#include "ub_sdk/soc/flash_xip/flash_xip_types.h"

typedef struct flash_xip_hal_device flash_xip_hal_dev_t;

struct flash_xip_hal_device {
	flash_xip_dev_t dev;
};

/**
 * @brief initialize ctors
 *
 */
void flash_xip_hal_ctor_init();

/**
 * @brief get device instance from ID
 *
 * @param id
 * @return flash_xip_hal_dev_t*
 */
flash_xip_hal_dev_t *flash_xip_hal_device_get(flash_xip_ll_dev_id_t id);

/**
 * @brief start xip
 *
 * @param me
 */
void flash_xip_hal_start(flash_xip_hal_dev_t *me);

/**
 * @brief stop xip
 *
 * @param me
 */
void flash_xip_hal_stop(flash_xip_hal_dev_t *me);

/**
 * @brief configure xip
 *
 * @param me
 * @param is_qpi
 * @param num_qpi_dummy_cycles
 * @param is_cont
 * @param is_fast_cont
 * @param cache_invalidate
 * @param cache_enable
 */
void flash_xip_hal_configure(flash_xip_hal_dev_t *me, bool init, bool reset,
                             bool is_qpi, uint8_t num_qpi_dummy_cycles,
                             bool is_cont, bool is_fast_cont,
                             bool cache_invalidate, bool cache_enable);

/**
 * @brief Stop all xip
 *
 */
void flash_hal_xip_stop_all_xip();

/**
 * @brief Restart all xip if already inited
 *
 */
void flash_hal_xip_restart_all_xip();

/**
 * @brief
 *
 * @param me Set xip inited
 */
void flash_xip_set_init(flash_xip_hal_dev_t *me);

#endif /* FLASH_XIP_HAL_H */
