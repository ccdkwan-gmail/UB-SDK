#ifndef ASSIST_DBG_HAL_H
#define ASSIST_DBG_HAL_H

#include "ub_sdk/soc/soc_blks.h"

#ifdef SOC_BLK_ASSIST_DBG

#include "ub_sdk/soc/cpu/assist_dbg/assist_dbg_types.h"

/**
 * @brief Enable monitoring stack pointer to ensure it is between the indicated
 * boundaries specified by @p min and @p max and if not, handle the interrupt
 * and call the handler @p cb
 *
 * @param en enable
 * @param min lower address
 * @param max higher address
 * @param cb handler to be executed when sp is beyond @p max and @p min
 */
void assist_dbg_hal_sp_monitor(bool en, uint32_t min, uint32_t max,
                               assist_dbg_isr_sp_mon_fn cb);

/**
 * @brief Enable logging the program counter
 *
 * @param en enable
 */
void assist_dbg_hal_pc_logging_enable(bool en);

/**
 * @brief Get the program counter that was logged when the reset occured
 *
 * @return program counter
 *
 * @note logging should be enabled using assist_dbg_hal_pc_logging_enable()
 */
uint32_t assist_dbg_hal_pc_reset_get();

#endif /* SOC_BLK_ASSIST_DBG */

#endif /* ASSIST_DBG_HAL_H */
