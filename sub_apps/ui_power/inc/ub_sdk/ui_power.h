#ifndef UI_POWER_H
#define UI_POWER_H

#include "ub_sdk/platform/common.h"

/**
 * @brief menu to apply DTIM test cases
 *
 * @param zchar character that represent the desired option
 */
void power_dtim(char zchar);

/**
 * @brief menu to apply power save mode
 *
 * @param zchar character that represent the desired option
 */
void power_states(char zchar);

#endif /* UI_POWER_H */
