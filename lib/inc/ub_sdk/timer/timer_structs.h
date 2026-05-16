#ifndef TIMER_STRUCTS_H
#define TIMER_STRUCTS_H

#include "ub_sdk/timer/timer_defs.h"

typedef enum {
	TIMER_AVAILABLE = 0,
	TIMER_ALLOCATED = 1,
	TIMER_STARTED   = 2,
} ENUM_SHORT timer_status_t;

typedef enum {
	TIMER_RESOLUTION_US = 0,
	TIMER_RESOLUTION_TU = 1,
} ENUM_SHORT timer_resolution_t;

typedef enum {
	TIMER_ERR_ALLOK = 0,
	TIMER_ERR_INVALID_PARAMS,
	TIMER_ERR_UNAVAILABLE,
} ENUM_SHORT timer_err_t;

/**
 * @brief timer parameters
 *
 * @param value timer value
 * @param period timer period
 * @param resolution timer resolution (TU or US)
 * @param handler timer handler callback when timer is fired
 * @param arg optional argument for timer handler callback
 * @param urgent whether its handler should be called from ISR or posted, this
 * parameter is only effective for HW timers
 */
typedef struct {
	uint32_t           value;
	uint32_t           period;
	timer_resolution_t resolution;
	timeout_handler_t  handler;
	volatile void     *arg;
	bool               urgent;
} timer_params_t;

/**
 * @brief timer control structure
 *
 * @param status current status of a timer
 * @param params parameter of a timer
 */
typedef struct {
	timer_status_t status;
	timer_params_t params;
} timer_ctrl_t;

typedef struct {
	ub_timeout_handler_t handler;
	void                *owner;
	union {
		void    *arg;
		uint32_t arg_u32;
	};
	bool urgent;
} timer_fired_params_t;

#endif /* TIMER_STRUCTS_H */
