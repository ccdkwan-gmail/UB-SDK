#ifndef MTIMER_H_
#define MTIMER_H_

#include "hal/mtimer_hal.h"

#include "ub_sdk/platform/common.h"
#include "ub_sdk/platform/cpu_util.h"

#include "ub_sdk/soc/mtimer/mtimer_caps.h"
#include "ub_sdk/soc/mtimer/mtimer_types.h"

#include "ub_sdk/utils/ub_err.h"

/**
 * @brief Set timeout in ticks
 * @param ticks
 * @return Returns an error code indicating the success or failure of the
 * timeout setting.
 */
ub_err_t mtimer_set_timeout(uint64_t ticks);

/**
 * @brief Set timeout in seconds
 * @param sec Seconds to timeout
 * @return Returns an error code indicating the success or failure of the
 * timeout setting.
 */
ub_err_t mtimer_set_timeout_sec(uint64_t sec);

/**
 * @brief Set timeout in milliseconds
 * @param msec
 * @return Returns an error code indicating the success or failure of the
 * timeout setting.
 */
ub_err_t mtimer_set_timeout_msec(uint64_t msec);

/**
 * @brief Start mtimer
 * @param msec
 * @return  Returns an error code indicating the success or failure of the
 * timeout setting.
 *
 */
ub_err_t mtimer_start(uint64_t msec);

/**
 * @brief Stop mtimer
 * @return Returns an error code indicating the success or failure of the
 * timer stopping procedure.
 */
ub_err_t mtimer_stop(void);

/**
 * @brief Reset mtimer
 */
void mtimer_reset(void);

/**
 * @brief Initialize mtimer
 * @param mtimer_handler handler function
 */
void mtimer_init(mtimer_intr_cb_t mtimer_handler);

/**
 * @brief Enable MTIMER cpu interrupt
 * @param en Enable/Disable boolean
 */
void mtimer_interrupt_enable(bool en);
#endif // MTIMER_H_