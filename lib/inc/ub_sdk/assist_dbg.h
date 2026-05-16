#ifndef DBG_ASSIST_H
#define DBG_ASSIST_H

#include "ub_sdk/platform/common.h"

/**
 * @brief Enables stack overflow debug assist with stack bound
 * 
 * @param en 
 * @param min 
 * @param max 
 */
void assist_dbg_so_en(bool en, uint32_t min, uint32_t max);

/**
 * @brief Disables stack overflow debug assist
 * 
 * @param en 
 */
void assist_dbg_so_dis(bool en);

#endif /* DBG_ASSIST_H */
