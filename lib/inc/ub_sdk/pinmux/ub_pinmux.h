#ifndef UB_PINMUX_H
#define UB_PINMUX_H

#include "ub_sdk/platform/common.h"
#include "ub_sdk/soc/i2s/i2s_types.h"
#include "ub_sdk/soc/gpio/gpio_caps.h"
#include "ub_sdk/soc/gpio/gpio_types.h"

/**
 * @brief Configure GPIO PMUX
 *
 * @param gpio_pin GPIO pin number
 * @param mode GPIO mode (input/output)
 * @return 0 if GPIO is set
 * @return -1 if not
 *
 * @details This function realizes the corresponding pmux for the specified
 * gpio pin @p gpio_num and calls @p pmux_hal_pinmode to configure it as GPIO.
 */
int pmux_gpio_conf(gpio_pin_t gpio_pin, gpio_mode_t mode);

/**
 * @brief Configure I2S PMUX
 *
 * @param i2s_mode I2S mode (master/slave)
 * @param dir Direction (Tx/Rx)
 *
 * @details This function makes sure that the pinmux is configured correctly as
 * I2S using @p pmux_hal_pinmode
 */
void pmux_i2s_conf(i2s_mode_t i2s_mode, i2s_xfer_dir_t dir);

#endif /* UB_PINMUX_H */
