/**
 * @file default_timer.h
 * @author Mahmoud Mahdi (mmahdi@ubilite.com)
 * @brief
 * @version 0.1
 * @date 2024-10-11
 *
 * @copyright Copyright (c) 2024
 *
 */

#ifndef DEFAULT_TIMER_H
#define DEFAULT_TIMER_H

#include "ub_sdk/ub_timer.h"

typedef enum {
	DEFAULT_TIMER_RES_MICRO_SEC,
	DEFAULT_TIMER_RES_MILLI_SEC,
	DEFAULT_TIMER_RES_TIME_UNIT,
	DEFAULT_TIMER_RES_SEC,
} default_timer_res_t;

typedef struct {
	uint32_t            value;
	uint32_t            period;
	default_timer_res_t resolution;
} default_timer_params_t;

#define DEFAULT_TIMER_PARAMS(NAME_, V_, P_, R_, H_, O_, A_, U_)         \
	default_timer_params_t NAME_##_timer_params = { .value      = V_,   \
		                                            .period     = P_,   \
		                                            .resolution = R_ }; \
	timer_fired_params_t   NAME_##_fired_params = {                     \
		  .handler = H_, .owner = O_, .arg = A_, .urgent = U_           \
	};

void timerAO_init(void);

void *timerAO_get(void);

void default_timer_init(void);

void default_hw_timer_init(void);

ub_timer_t *default_timer_alloc(default_timer_params_t *params,
                                timer_fired_params_t   *fired);

ub_timer_t *default_hw_timer_alloc(default_timer_params_t *params,
                                   timer_fired_params_t   *fired);

#endif /* DEFAULT_TIMER_H */
