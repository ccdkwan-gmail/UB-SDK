/**
 * @file pwm_hal.h
 * @author Mahmoud Mahdi (mmahdi@ubilite.com)
 * @brief This file declares the PWM modules HAL APIs
 * @version 0.1
 * @date 2020-12-10
 *
 * @copyright Copyright (C) 2005-2020, Ubilite Inc. All Rights Reserved.
 *
 */
#ifndef PWM_HAL_H
#define PWM_HAL_H

#include "ub_sdk/platform/common.h"

#include "ub_sdk/soc/pwm/pwm_types.h"

typedef void (*pwm_isr_handler_fn)();

typedef struct pwm_hal_device {
	pwm_dev_t          dev;
	pwm_isr_handler_fn cb[PWM_LL_INTR_NUM];
} pwm_hal_dev_t;

/**
 * @brief
 *
 * @param id
 * @return pwm_hal_dev_t
 */
pwm_hal_dev_t *pwm_hal_device_get(pwm_module_num_t id);

/**
 * @brief Configures a PWM module with the specified configuration
 *
 * @param hal           pointer to the HAL instance
 * @param conf          PWM configuration
 * @return int          UB_ERR_OK on success, UB_ERR_FAILURE on failure
 */
int pwm_hal_configure(pwm_hal_dev_t *me, pwm_conf_t *conf);

/**
 * @brief 
 * 
 */
void pwm_hal_init();

/**
 * @brief Configures a PWM module (after already been initialized)
 *
 * @param  hal      pointer to the HAL instance
 * @param  conf     PWM configuration
 * @return int      UB_ERR_OK on success, UB_ERR_FAILURE on failure
 */
int pwm_hal_config(pwm_hal_dev_t *me, pwm_conf_t *conf);

/**
 * @brief Enables an interrupt for a specific PWM module
 *
 * @param hal pointer to the HAL instance
 * @param intr interrupt type (listed in pwm_types)
 * @param fn callback function to be registered as the interrupt handler
 */
void pwm_hal_intr_enable(pwm_hal_dev_t *me, pwm_ll_intr_t intr,
                         pwm_isr_handler_fn fn);

/**
 * @brief Disables an interrupt for a specific PWM module
 *
 * @param hal pointer to the HAL instance
 * @param intr interrupt type (listed in pwm_types)
 */
void pwm_hal_intr_disable(pwm_hal_dev_t *me, pwm_ll_intr_t intr);

/**
 * @brief Clears an interrupt for a specific PWM module
 *
 * @param hal pointer to the HAL instance
 * @param intr interrupt type
 */
void pwm_hal_intr_clear(pwm_hal_dev_t *me, pwm_ll_intr_t intr);

#endif /* PWM_HAL_H */
