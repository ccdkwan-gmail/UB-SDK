#ifndef UB_TIMER_H
#define UB_TIMER_H

/**
 * @file ub_timer.h
 * @author Mahmoud Mahdi (mmahdi@ubilite.com)
 * @brief
 * @version 0.1
 * @date 2024-09-20
 *
 * @copyright Copyright (c) 2024
 *
 */

#include "ub_sdk/platform/common.h"

#include "ub_sdk/timer/timer_defs.h"
#include "ub_sdk/timer/timer_structs.h"

#define UB_TIMER_INVALID        (NULL)
#define UB_TIMER_INVALIDATE(me) (me = UB_TIMER_INVALID)

/**
 * @brief 
 * 
 * @param me 
 * @return ub_err_t 
 */
ub_err_t ub_timer_start(ub_timer_t *me);

/**
 * @brief 
 * 
 * @param me 
 * @return ub_err_t 
 */
ub_err_t ub_timer_stop(ub_timer_t *me);

/**
 * @brief 
 * 
 * @param me 
 * @return ub_err_t 
 */
ub_err_t ub_timer_reset(ub_timer_t *me);

/**
 * @brief 
 * 
 * @param me 
 * @return ub_err_t 
 */
ub_err_t ub_timer_free(ub_timer_t *me);

/**
 * @brief 
 * 
 * @param me 
 * @return timer_status_t 
 */
timer_status_t ub_timer_status_get(ub_timer_t *me);

#endif /* UB_TIMER_H */
