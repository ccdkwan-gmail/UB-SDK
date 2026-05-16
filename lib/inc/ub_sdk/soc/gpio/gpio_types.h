#ifndef GPIO_TYPES_H
#define GPIO_TYPES_H

#include "ub_sdk/platform/common.h"

typedef void (*gpio_pin_cb_t)();

/**
 * @brief GPIO modes.
 *
 */
typedef enum {
	GPIO_MODE_OUTPUT = 0,
	GPIO_MODE_INPUT,
} gpio_mode_t;

/**
 * @brief GPIO levels.
 * 
 */
typedef enum {
	GPIO_LEVEL_LOW = 0,
	GPIO_LEVEL_HIGH,
} gpio_level_t;

/**
 * @brief GPIO interrupt triggers.
 * 
 */
typedef enum {
    GPIO_TRIG_LEVEL_LOW,
    GPIO_TRIG_LEVEL_HIGH,
    GPIO_TRIG_EDGE_FALL,
    GPIO_TRIG_EDGE_RISE,
    GPIO_TRIG_EDGE_ANY,

    GPIO_INTR_TRIG_NUM
} gpio_trigger_t;

#endif /* GPIO_TYPES_H */
