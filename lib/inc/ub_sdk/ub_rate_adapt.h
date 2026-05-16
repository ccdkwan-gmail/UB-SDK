#ifndef UB_RATE_ADAPT_H
#define UB_RATE_ADAPT_H

#include "ub_sdk/wlan/wlan_defs.h"

/* clang-format off */

#define MODE_STRING(mode)                    \
	PHY_MODE_11B_LP == (mode)    ? "11B_LP"  \
	: PHY_MODE_11B_SP == (mode)  ? "11B_SP"  \
	: PHY_MODE_11G == (mode)     ? "11G"     \
	: PHY_MODE_11N_LGI == (mode) ? "11N_LGI" \
	: PHY_MODE_11N_SGI == (mode) ? "11N_SGI" \
								 : "invalid"

#define RATE_STRING(rate)                \
	RATE_1_IDX == (rate)         ? "1"   \
	: RATE_2_IDX == (rate)       ? "2"   \
	: RATE_5_IDX == (rate)       ? "5"   \
	: RATE_11_IDX == (rate)      ? "11"  \
	: RATE_6_IDX == (rate)       ? "6"   \
	: RATE_9_IDX == (rate)       ? "9"   \
	: RATE_12_IDX == (rate)      ? "12"  \
	: RATE_18_IDX == (rate)      ? "18"  \
	: RATE_24_IDX == (rate)      ? "24"  \
	: RATE_36_IDX == (rate)      ? "36"  \
	: RATE_48_IDX == (rate)      ? "48"  \
	: RATE_54_IDX == (rate)      ? "54"  \
	: RATE_HT_MCS0_IDX == (rate) ? "6" \
	: RATE_HT_MCS1_IDX == (rate) ? "13" \
	: RATE_HT_MCS2_IDX == (rate) ? "19" \
	: RATE_HT_MCS3_IDX == (rate) ? "26" \
	: RATE_HT_MCS4_IDX == (rate) ? "39" \
	: RATE_HT_MCS5_IDX == (rate) ? "52" \
	: RATE_HT_MCS6_IDX == (rate) ? "58" \
	: RATE_HT_MCS7_IDX == (rate) ? "65" \
	: RATE_HT_MCS0_SGI_IDX == (rate) ? "7" \
	: RATE_HT_MCS1_SGI_IDX == (rate) ? "14" \
	: RATE_HT_MCS2_SGI_IDX == (rate) ? "21" \
	: RATE_HT_MCS3_SGI_IDX == (rate) ? "28" \
	: RATE_HT_MCS4_SGI_IDX == (rate) ? "43" \
	: RATE_HT_MCS5_SGI_IDX == (rate) ? "57" \
	: RATE_HT_MCS6_SGI_IDX == (rate) ? "65" \
	: RATE_HT_MCS7_SGI_IDX == (rate) ? "72" \
	: RATE_HT_MCS0_AGG_IDX == (rate) ? "6" \
	: RATE_HT_MCS1_AGG_IDX == (rate) ? "13" \
	: RATE_HT_MCS2_AGG_IDX == (rate) ? "19" \
	: RATE_HT_MCS3_AGG_IDX == (rate) ? "26" \
	: RATE_HT_MCS4_AGG_IDX == (rate) ? "39" \
	: RATE_HT_MCS5_AGG_IDX == (rate) ? "52" \
	: RATE_HT_MCS6_AGG_IDX == (rate) ? "58" \
	: RATE_HT_MCS7_AGG_IDX == (rate) ? "65" \
	: RATE_HT_MCS0_SGI_AGG_IDX == (rate) ? "7" \
	: RATE_HT_MCS1_SGI_AGG_IDX == (rate) ? "14" \
	: RATE_HT_MCS2_SGI_AGG_IDX == (rate) ? "21" \
	: RATE_HT_MCS3_SGI_AGG_IDX == (rate) ? "28" \
	: RATE_HT_MCS4_SGI_AGG_IDX == (rate) ? "43" \
	: RATE_HT_MCS5_SGI_AGG_IDX == (rate) ? "57" \
	: RATE_HT_MCS6_SGI_AGG_IDX == (rate) ? "65" \
	: RATE_HT_MCS7_SGI_AGG_IDX == (rate) ? "72" \
								 : "invalid"
/* clang-format on */

/**
 * @brief Get current rate
 */
rate_idx_t rate_get_cur_rate();

/**
 * @brief Get current 802.11 mode (bgn)
 */
phy_mode_t rate_get_phy_mode();

/**
 * @brief Set HW retries to MAX values or not
 *
 * @param enable
 */
void rate_enable_max_hw_retransmission(bool enable);

/**
 * @brief Enables/Disables automatic rate adaptation
 *
 * @param enable enables rate adaptation if the value == true and disables it
 * if it is false
 */
void rate_set_rate_adapt_en(bool enable);

/**
 * rate_set
 */

/**
 * @brief Set the tranmiting rate manually
 *
 * @param new_mode the desired phy mode
 * @param new_rate the desired rate
 * @return UB_ERR_FAILURE if mode or rate are not valid
 * @return UB_ERR_FAILURE if mode rate combination is not valid
 * @return UB_ERR_OK if mode rate combination is valid
 */
ub_err_t rate_set(phy_mode_t new_mode, rate_idx_t new_rate);

/**
 * @brief Returns the phy mode of the selected rate index
 *
 * @param rate_idx rate index
 * @return phy_mode_t
 */
phy_mode_t rate_idx_to_mode(rate_idx_t rate_idx);

#endif /* UB_RATE_ADAPT_H */
