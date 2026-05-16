#ifndef PWM_TYPES_H
#define PWM_TYPES_H

#include "ub_sdk/platform/common.h"

/**
 * @brief                 		  PWM configuration structure
 * @param enable          		  enable PWM block
 * @param invert          		  invert PWM signal
 * @param fade_enable     		  enable fade
 * @param fade_increment  		  enable fade increment
 * @param intr_overflow   		  enable overflow interrupt
 * @param intr_fade_limit 		  enable fade limit interrupt
 * @param fade_value      		  fade value
 * @param divisor         		  clock divisor
 * @param limit           		  PWM counter limit value that, when reached,
 * block stops
 * @param delimiter       		  counter threshold upon which the value of the
 * PWM toggles
 * @param fade_limit      		  fade limit
 */
typedef struct pwm_conf_s {
	bool     enable;
	bool     invert;
	bool     fade_enable;
	bool     fade_increment;
	bool     intr_overflow;
	bool     intr_fade_limit;
	uint8_t  fade_value;
	uint8_t  divisor;
	uint8_t  limit;
	uint8_t  delimiter;
	uint16_t fade_limit;
} pwm_conf_t;

typedef enum pwm_intr_e {
	PWM_INTR_OVERFLOW,
	PWM_INTR_FADE_LIMIT
} pwm_intr_t;

/**
 * @brief PWM device number
 * @param PWM_MODULE_0 PWM 0
 * @param PWM_MODULE_1 PWM 1
 */
typedef enum pwm_dev_num_e {
	PWM_MODULE_0 = 0,
	PWM_MODULE_1,
} pwm_module_num_t;

#define PWM_LL_INTR_OVERFLOW   (0)
#define PWM_LL_INTR_FADE_LIMIT (1)
#define PWM_LL_INTR_NUM        (2)

typedef uint8_t  pwm_ll_intr_t;
typedef uint16_t pwm_ll_intr_bmp_t;

typedef struct pwm_device {
	pwm_module_num_t id;
	uint32_t         base_addr;
} pwm_dev_t;

#endif /* PWM_TYPES_H */
