#ifndef UB_PM_H
#define UB_PM_H

#include "ub_sdk/ub_device.h"

/**
 * @brief
 * Enters one of the sleep modes
 *
 * @param sleep_mode sleep mode
 * @param sleep_time_us sleep time in microseconds
 * @return ub_err_t error type
 */
ub_err_t pm_sleep(device_states_t sleep_mode, uint32_t sleep_time_us);

/**
 * @brief
 * Sends a null frame with specified power mangement bit
 * @param pm_bit power management bit (0 or 1)
 * @return pointer to the transmitted null frame
 */
uint8_t *send_null_frame_pm_bit(uint8_t pm_bit);

#endif /* UB_PM_H */
