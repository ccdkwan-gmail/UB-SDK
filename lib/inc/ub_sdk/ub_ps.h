#ifndef UB_PS_H
#define UB_PS_H

#include "ub_sdk/platform/common.h"
#include "ub_sdk/ub_device.h"

enum ps_schemes {
	LEGACY_PSPOLL = 0, /*!< STA retrieves BUs by sending a pspoll frame*/
	UAPSD, /*!< STA retrieves BUs of delivery enabled AC by sending a frame of
	          trigger enabled AC which will start an unscheduled apsd
	          downstream STA */
	UAPSD_APP_SPECIFIC /*!< STA sleeps for a specified amount of time, sending
	                      a trigger frame everytime it wakes up, retrieving the
	                      buffered data. */
};

/**
 * @brief Return the theoretical time set to sleep based on the chosen DTIM and
 * AP's beacon interval and DTIM period configurations
 *
 * @return uint32_t representing the time in μs
 */
uint32_t ps_theoretical_sleep_time();

/**
 * @brief Set the DTIM for power save applications
 *
 * @param dtim in units of AP's DTIM period
 */
void ps_set_dtim(uint8_t dtim);

/**
 * @brief Set the sleep time
 *
 * @param sleep_t in μs
 */
void ps_set_sleep_time(uint32_t sleep_t);

/**
 * @brief Choose a sleep state
 *
 * @param state a value from @p device_states_t enum
 */
void ps_set_sleep_state(device_states_t state);

/**
 * @brief Select a power save scheme based on the capabilities and go into
 * Legacy power save with DEVICE_STATE_SLEEP3 from @p device_states_t
 *
 *
 */
void ps_select_scheme();

#endif /* UB_PS_H */
