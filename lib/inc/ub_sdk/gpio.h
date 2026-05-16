#ifndef GPIO_H
#define GPIO_H

#include "ub_sdk/platform/common.h"
#include "ub_sdk/platform/cpu_util.h"

#include "ub_sdk/soc/gpio/gpio_caps.h"
#include "ub_sdk/soc/gpio/gpio_types.h"

/**
 * @brief Initializes GPIO module.
 *
 */
void gpio_init();

/**
 * @brief Sets GPIO pin mode (input/output).
 *
 * @param pin GPIO pin number.
 * @param mode GPIO mode.
 */
void gpio_mode_set(gpio_pin_t pin, gpio_mode_t mode);

/**
 * @brief Writes GPIO pin output level (low/high).
 *
 * @param pin GPIO pin number.
 * @param level GPIO level.
 */
void gpio_write(gpio_pin_t pin, gpio_level_t level);

/**
 * @brief Reads GPIO pin input level.
 *
 * @param pin GPIO pin number.
 * @return GPIO pin level.
 *
 * @note Cannot read the level of an GPIO pin configured as output.
 */
gpio_level_t gpio_read(gpio_pin_t pin);

/**
 * @brief Enables a GPIO pin interrupt.
 *
 * @param pin GPIO pin number.
 * @param trigger Interrupt trigger.
 * @param handler A callback function to be called when the interrupt
 * triggered.
 */
void gpio_intr_enable(gpio_pin_t pin, gpio_trigger_t trigger,
                      gpio_pin_cb_t handler);

/**
 * @brief Disables a GPIO pin interrupt.
 *
 * @param pin GPIO pin number.
 */
void gpio_intr_disable(gpio_pin_t pin);

/**
 * @brief Checks whether a GPIO pin interrupt bit is set or not.
 *
 * @param pin GPIO pin number.
 * @return 1 if set, 0 if not.
 */
uint8_t gpio_intr_state_get(uint8_t pin);

/**
 * @brief Clears a GPIO pin interrupt.
 *
 * @param pin GPIO pin number.
 */
void gpio_intr_clear(uint8_t pin);

#endif /* GPIO_H */
