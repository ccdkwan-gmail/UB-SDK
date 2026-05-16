#ifndef WLAN_DEFS_H
#define WLAN_DEFS_H

#include "ub_sdk/platform/common.h"

#include "ub_sdk/wlan/ieee80211.h"

/*****************************************************************************/
/* Macro declarations                                                        */
/*****************************************************************************/

#define STR_TERM_LEN          (sizeof((char)'\0'))
#define SSID_LENGTH_MAX       (IEEE80211_MAX_SSID_LEN + STR_TERM_LEN)
#define PASSPHRASE_LENGTH_MAX (IEEE80211_MAX_PASSPHRASE_LEN + STR_TERM_LEN)
#define CHANNELS_START        (-5) /* 0 for 2407 (Accepts negatives) */
#define CHANNELS_END          (13) /* 0 for 2407 (Accepts negatives) */
#define BSSID_LENGTH          (6)
#define MAC_ADDR_LENGTH       (6)
#define SCAN_ENTRIES_MAX      (10)
#define WLAN_CONNECT_TIMEOUT  (10000) /**< ms */

#ifndef MAC2STR
#define MAC2STR(a) (a)[0], (a)[1], (a)[2], (a)[3], (a)[4], (a)[5]
#define MACSTR     "%04x:%04x:%04x:%04x:%04x:%04x"

/*
 * Compact form for string representation of MAC address
 * To be used, e.g., for constructing dbus paths for P2P Devices
 */
#define COMPACT_MACSTR "%02x%02x%02x%02x%02x%02x"
#endif

#define WLAN_CMD_CNCT_DEF                                                \
	{                                                                    \
		.ssid = { 0 }, .ssid_len = 0, .channel = 0, .channel_bitmap = 0, \
		.key_mgmt_type = 0, .passphrase = { 0 }, .passphrase_len = 0,    \
		.bssid = { 0 }, .oper_mode = 0, .mac = 1, .reassoc = 0           \
	}

#define TX_CONFIG_AC_COUNT_MAX   (4)
#define WLAN_RATE_INDEXES_NUM    (20)
#define WLAN_RSSI_HISTOGRAM_SIZE (6)
#define PEER_ALIVE_BI_NUM_VAL    (100) /**< Peer alive TO per beacon interval */

#define PHY_MODE_B_NUM               (2)
#define PHY_MODE_G_NUM               (1)
#define PHY_MODE_N_NUM               (2)
#define PHY_MODE_N_AGG_STAT_NUM      (2)
#define PHY_RATE_B_MAX_NUM_PER_MODE  (4)
#define PHY_RATE_GN_MAX_NUM_PER_MODE (8)
#define RX_STAT_LAST_EVM_SIZE        (10)

#define MODE_MASK_11B \
	(UTILS_BIT_INDEX(PHY_MODE_11B_SP) | UTILS_BIT_INDEX(PHY_MODE_11B_LP))
#define MODE_MASK_11G (UTILS_BIT_INDEX(PHY_MODE_11G))
#define MODE_MASK_11N \
	(UTILS_BIT_INDEX(PHY_MODE_11N_LGI) | UTILS_BIT_INDEX(PHY_MODE_11N_SGI))

#define RATE_MASK_11B                                                \
	(0 | UTILS_BIT_INDEX(RATE_1_IDX) | UTILS_BIT_INDEX(RATE_2_IDX) | \
	 UTILS_BIT_INDEX(RATE_5_IDX) | UTILS_BIT_INDEX(RATE_11_IDX))

#define RATE_MASK_11G                                                \
	(0 | UTILS_BIT_INDEX(RATE_6_IDX) | UTILS_BIT_INDEX(RATE_9_IDX) | \
	 UTILS_BIT_INDEX(RATE_12_IDX) | UTILS_BIT_INDEX(RATE_18_IDX) |   \
	 UTILS_BIT_INDEX(RATE_24_IDX) | UTILS_BIT_INDEX(RATE_36_IDX) |   \
	 UTILS_BIT_INDEX(RATE_48_IDX) | UTILS_BIT_INDEX(RATE_54_IDX))

#define RATE_MASK_11BG                                               \
	(0 | UTILS_BIT_INDEX(RATE_1_IDX) | UTILS_BIT_INDEX(RATE_2_IDX) | \
	 UTILS_BIT_INDEX(RATE_5_IDX) | UTILS_BIT_INDEX(RATE_11_IDX) |    \
	 UTILS_BIT_INDEX(RATE_6_IDX) | UTILS_BIT_INDEX(RATE_9_IDX) |     \
	 UTILS_BIT_INDEX(RATE_12_IDX) | UTILS_BIT_INDEX(RATE_18_IDX) |   \
	 UTILS_BIT_INDEX(RATE_24_IDX) | UTILS_BIT_INDEX(RATE_36_IDX) |   \
	 UTILS_BIT_INDEX(RATE_48_IDX) | UTILS_BIT_INDEX(RATE_54_IDX))

#define RATE_MASK_11N_LGI_AGG                  \
	(0 | UTILS_BIT_ULL(RATE_HT_MCS0_AGG_IDX) | \
	 UTILS_BIT_ULL(RATE_HT_MCS1_AGG_IDX) |     \
	 UTILS_BIT_ULL(RATE_HT_MCS2_AGG_IDX) |     \
	 UTILS_BIT_ULL(RATE_HT_MCS3_AGG_IDX) |     \
	 UTILS_BIT_ULL(RATE_HT_MCS4_AGG_IDX) |     \
	 UTILS_BIT_ULL(RATE_HT_MCS5_AGG_IDX) |     \
	 UTILS_BIT_ULL(RATE_HT_MCS6_AGG_IDX) |     \
	 UTILS_BIT_ULL(RATE_HT_MCS7_AGG_IDX))

#define RATE_MASK_11N_LGI_NON_AGG                                            \
	(0 | UTILS_BIT_ULL(RATE_HT_MCS0_IDX) | UTILS_BIT_ULL(RATE_HT_MCS1_IDX) | \
	 UTILS_BIT_ULL(RATE_HT_MCS2_IDX) | UTILS_BIT_ULL(RATE_HT_MCS3_IDX) |     \
	 UTILS_BIT_ULL(RATE_HT_MCS4_IDX) | UTILS_BIT_ULL(RATE_HT_MCS5_IDX) |     \
	 UTILS_BIT_ULL(RATE_HT_MCS6_IDX) | UTILS_BIT_ULL(RATE_HT_MCS7_IDX))

#define RATE_MASK_11N_LGI \
	(0 | RATE_MASK_11N_LGI_NON_AGG | RATE_MASK_11N_LGI_AGG)

#define RATE_MASK_11N_SGI_AGG                      \
	(0 | UTILS_BIT_ULL(RATE_HT_MCS0_SGI_AGG_IDX) | \
	 UTILS_BIT_ULL(RATE_HT_MCS1_SGI_AGG_IDX) |     \
	 UTILS_BIT_ULL(RATE_HT_MCS2_SGI_AGG_IDX) |     \
	 UTILS_BIT_ULL(RATE_HT_MCS3_SGI_AGG_IDX) |     \
	 UTILS_BIT_ULL(RATE_HT_MCS4_SGI_AGG_IDX) |     \
	 UTILS_BIT_ULL(RATE_HT_MCS5_SGI_AGG_IDX) |     \
	 UTILS_BIT_ULL(RATE_HT_MCS6_SGI_AGG_IDX) |     \
	 UTILS_BIT_ULL(RATE_HT_MCS7_SGI_AGG_IDX))

#define RATE_MASK_11N_SGI_NON_AGG              \
	(0 | UTILS_BIT_ULL(RATE_HT_MCS0_SGI_IDX) | \
	 UTILS_BIT_ULL(RATE_HT_MCS1_SGI_IDX) |     \
	 UTILS_BIT_ULL(RATE_HT_MCS2_SGI_IDX) |     \
	 UTILS_BIT_ULL(RATE_HT_MCS3_SGI_IDX) |     \
	 UTILS_BIT_ULL(RATE_HT_MCS4_SGI_IDX) |     \
	 UTILS_BIT_ULL(RATE_HT_MCS5_SGI_IDX) |     \
	 UTILS_BIT_ULL(RATE_HT_MCS6_SGI_IDX) |     \
	 UTILS_BIT_ULL(RATE_HT_MCS7_SGI_IDX))

#define RATE_MASK_11N_SGI \
	(0 | RATE_MASK_11N_SGI_NON_AGG | RATE_MASK_11N_SGI_AGG)

#define RATE_MASK_11N (RATE_MASK_11N_LGI | RATE_MASK_11N_SGI)

#define RATE_MASK_11N_NON_AGG \
	(0 | RATE_MASK_11N_LGI_NON_AGG | RATE_MASK_11N_SGI_NON_AGG)

/* Get the rate bitmap index given MCS number and mode */
#define MCS2BMPIDX(_MCS_, _MODE_)                    \
	((PHY_MODE_11G == _MODE_) ? (RATE_6_IDX + _MCS_) \
	                          : (RATE_HT_MCS0_IDX + _MCS_))

/* Get the MCS number given rate bitmap index and mode */
#define BMPIDX2MCS(_IDX_, _MODE_)                    \
	((PHY_MODE_11G == _MODE_) ? (_IDX_ - RATE_6_IDX) \
	                          : (_IDX_ - RATE_HT_MCS0_IDX))

#define RATE_NUM_11B (4)
#define RATE_NUM_11G (8)
#define RATE_NUM_11N (8)

#define RATE_NUM                                                           \
	(RATE_NUM_11B + (CONFIG_MODE11G_EN ? RATE_NUM_11G : 0) +               \
	 (dot11HighThroughputOptionImplemented ? (RATE_NUM_11G + RATE_NUM_11N) \
	                                       : 0))

/*****************************************************************************/
/* Types declarations                                                        */
/*****************************************************************************/

typedef uint16_t result_t; /**< see enum mlme_result_code */
typedef uint16_t reason_t; /**< see ieee80211.h enum ieee80211_reasoncode */
typedef uint16_t status_t; /**< see ieee80211.h enum ieee80211_statuscode */
typedef uint64_t rate_bmp_t;

/**
 * @brief PHY mode bitmap
 * @note this bitmap should hold values of (1 << {an entry of phy_mode_t})
 * ORed together
 */
typedef uint8_t phy_mode_bmp_t;

/*****************************************************************************/
/* Enums declarations                                                        */
/*****************************************************************************/
typedef enum wlan_role {
	WLAN_ROLE_STATION = 0,
	WLAN_ROLE_AP,

	WLAN_ROLE_MAX = UINT8_MAX,
} ENUM_SHORT wlan_role_t;

typedef enum wlan_station_mode {
	WLAN_STATION_MODE_STANDALONE = 0,
	WLAN_STATION_MODE_BRIDGE,

	WLAN_STATION_MODE_MAX = UINT8_MAX,
} ENUM_SHORT wlan_station_mode_t;

enum mlme_result_code {
	MLME_RESULT_SUCCESS = WLAN_STATUS_NUM,
	MLME_RESULT_REFUSED,
	MLME_RESULT_REFUSED_REASON_UNSPECIFIED,
	MLME_RESULT_REFUSED_NOT_AUTHENTICATED,
	MLME_RESULT_REFUSED_CAPABILITIES_MISMATCH,
	MLME_RESULT_REFUSED_EXTERNAL_REASON,
	MLME_RESULT_REFUSED_AP_OUT_OF_MEMORY,
	MLME_RESULT_REFUSED_BASIC_RATES_MISMATCH,
	MLME_RESULT_REJECTED_EMERGENCY_SERVICES_NOT_SUPPORTED,
	MLME_RESULT_REFUSED_TEMPORARILY,
	MLME_RESULT_AUTHENTICATION_REJECTED,
	MLME_RESULT_NOT_SUPPORTED,
	MLME_RESULT_AUTH_FAILURE_TIMEOUT,
	MLME_RESULT_JOIN_FAILURE_TIMEOUT,
	MLME_RESULT_ASSOC_FAILURE_TIMEOUT,
	MLME_RESULT_REASSOC_FAILURE_TIMEOUT,
	MLME_RESULT_NO_RESOURCES,
	MLME_RESULT_FAILED,
	MLME_RESULT_OWE_FAILED,
} ENUM_SHORT;

enum power_state {
	POWER_STATE_AWAKE = 0,
	POWER_STATE_DOZE,
};

enum pmu_state {
	PMU_OFF,
	PMU_RESET,
	PMU_ACTIVE,
	PMU_SLEEP,
	PMU_LISTEN,
	PMU_DEEPSLEEP,
	PMU_HIBERNATE
};

/**
 * @brief PHY mode enum
 * @note The order should be left intact to preserve PHY ordering in bitmap
 */
typedef enum {
	/** 802.11b Long Preamble */
	PHY_MODE_11B_LP = 0,

	/** 802.11b Short Preamble */
	PHY_MODE_11B_SP,

	/** 802.11g */
	PHY_MODE_11G,

	/** 802.11n Long Guard Interval */
	PHY_MODE_11N_LGI,

	/** 802.11n Short Guard Interval */
	PHY_MODE_11N_SGI,
} phy_mode_t;

typedef enum rate_11bg {
	RATE_1  = 1,
	RATE_2  = 2,
	RATE_5  = 5,
	RATE_11 = 11,
	RATE_6  = 6,
	RATE_9  = 9,
	RATE_12 = 12,
	RATE_18 = 18,
	RATE_24 = 24,
	RATE_36 = 36,
	RATE_48 = 48,
	RATE_54 = 54
} ENUM_SHORT rate_11bg_t;

typedef enum rate_11n {
	HT_MCS_0 = 0,
	HT_MCS_1,
	HT_MCS_2,
	HT_MCS_3,
	HT_MCS_4,
	HT_MCS_5,
	HT_MCS_6,
	HT_MCS_7,
} ENUM_SHORT rate_11n_t;

typedef enum rate_idx {
	RATE_1_IDX = 0,
	RATE_2_IDX,
	RATE_5_IDX,
	RATE_11_IDX,
	RATE_6_IDX,
	RATE_9_IDX,
	RATE_12_IDX,
	RATE_18_IDX,
	RATE_24_IDX,
	RATE_36_IDX,
	RATE_48_IDX,
	RATE_54_IDX,
	RATE_HT_MCS0_IDX,
	RATE_HT_MCS1_IDX,
	RATE_HT_MCS2_IDX,
	RATE_HT_MCS3_IDX,
	RATE_HT_MCS4_IDX,
	RATE_HT_MCS5_IDX,
	RATE_HT_MCS6_IDX,
	RATE_HT_MCS7_IDX,
	RATE_HT_MCS0_SGI_IDX,
	RATE_HT_MCS1_SGI_IDX,
	RATE_HT_MCS2_SGI_IDX,
	RATE_HT_MCS3_SGI_IDX,
	RATE_HT_MCS4_SGI_IDX,
	RATE_HT_MCS5_SGI_IDX,
	RATE_HT_MCS6_SGI_IDX,
	RATE_HT_MCS7_SGI_IDX,
	RATE_HT_MCS0_AGG_IDX,
	RATE_HT_MCS1_AGG_IDX,
	RATE_HT_MCS2_AGG_IDX,
	RATE_HT_MCS3_AGG_IDX,
	RATE_HT_MCS4_AGG_IDX,
	RATE_HT_MCS5_AGG_IDX,
	RATE_HT_MCS6_AGG_IDX,
	RATE_HT_MCS7_AGG_IDX,
	RATE_HT_MCS0_SGI_AGG_IDX,
	RATE_HT_MCS1_SGI_AGG_IDX,
	RATE_HT_MCS2_SGI_AGG_IDX,
	RATE_HT_MCS3_SGI_AGG_IDX,
	RATE_HT_MCS4_SGI_AGG_IDX,
	RATE_HT_MCS5_SGI_AGG_IDX,
	RATE_HT_MCS6_SGI_AGG_IDX,
	RATE_HT_MCS7_SGI_AGG_IDX,

	NUM_RATES
} ENUM_SHORT rate_idx_t;

typedef enum {
	MCS_0 = 0,
	MCS_1,
	MCS_2,
	MCS_3,
	MCS_4,
	MCS_5,
	MCS_6,
	MCS_7,
} mcs_index_t;

typedef enum ub_stat {
	STAT_TXPASS,
	STAT_TXFAIL,
	STAT_RX
} ub_stat_t;

typedef enum preamble {
	/** Long preamble */
	PREAMBLE_LONG = 0,

	/** Short preamble */
	PREAMBLE_SHORT
} ENUM_SHORT preamble_t;

typedef enum guard_interval {
	/** Long guard interval */
	GUARD_INTERVAL_LONG = 0,

	/** Short guard interval */
	GUARD_INTERVAL_SHORT
} ENUM_SHORT guard_interval_t;

typedef enum rate_adapt {
	/** Rate adaptation disabled */
	RATE_ADAPT_DISABLED = 0,

	/** Rate adaptation enabled */
	RATE_ADAPT_ENABLED
} ENUM_SHORT rate_adapt_t;

/**
 * @brief This bitmap indicating which elements of `phy_settings_t` that wanted
 * to be set/changed. See `ub_host_cmd_wlan_phy_set_t` in api_structs.h.
 */
typedef enum phy_set_bmp {
	/** Modes enabled bitmap */
	OPT_MODE_BMP = 0,

	/** Rates enabled bitmap */
	OPT_RATE_BMP,

	/** Enable/disable rate adaptation */
	OPT_RATE_ADAPT,

	/** Current mode */
	OPT_MODE,

	/** Current rate */
	OPT_RATE,

	/** Enable/disable short preamble */
	OPT_PR,

	/** Enable/disable short guard interval */
	OPT_GI,

	/** Number of options */
	OPT_NUM,

	/** Bitmap size */
	OPT_BMP_SIZE = (1 << OPT_NUM) - 1
} ENUM_SHORT phy_set_bmp_t;

/**
 * @brief Encryption types
 */
typedef enum encryption_type {
	/** No encryption / Open */
	ENC_TYPE_NONE = 0,

	/** WEP */
	ENC_TYPE_WEP,

	/** TKIP */
	ENC_TYPE_TKIP,

	/** CCMP */
	ENC_TYPE_CCMP,

	/** CCMP_TKIP */
	ENC_TYPE_CCMP_TKIP,

	/** Number of encryption types */
	ENC_TYPE_NUM
} ENUM_SHORT encryption_type_t;

/**
 * @brief Key management types
 */
typedef enum key_management_type {
	/** No key management */
	KEY_MGMT_TYPE_NONE = 0,

	/** WPA */
	KEY_MGMT_TYPE_WPA,

	/** WPA2 */
	KEY_MGMT_TYPE_WPA2,

	/** WPA-PSK */
	KEY_MGMT_TYPE_WPA_PSK,

	/** WPA2-PSK */
	KEY_MGMT_TYPE_WPA2_PSK,

	/** WPA2 FT */
	KEY_MGMT_TYPE_WPA2_FT,

	/** WPA2 256 PSK */
	KEY_MGMT_TYPE_WPA2_256_PSK,

	/** TDLS */
	KEY_MGMT_TYPE_TDLS,

	/** SAE-PSK */
	KEY_MGMT_TYPE_SAE_PSK,

	/** OWE */
	KEY_MGMT_TYPE_OWE = 18,

	/** Number of key management types */
	KEY_MGMT_TYPE_NUM,
} ENUM_SHORT key_mgmt_type_t;

/**
 * @brief AC identifiers
 */
enum conf_tx_ac {
	/** Best effort/Legacy */
	CONF_TX_AC_BE = 0,

	/** Background */
	CONF_TX_AC_BK = 1,

	/** Video */
	CONF_TX_AC_VI = 2,

	/** Voice */
	CONF_TX_AC_VO = 3
};

/**
 * @brief Indices of internally saved tspecs.
 *
 * We can have multiple tspecs (downlink + uplink) per ac. Save them in array,
 * and use the enum to directly access the respective tspec slot (according to
 * the direction).
 */
enum ts_dir_idx {
	/** Uplink direction */
	TS_DIR_IDX_UPLINK,

	/** Downlink direction */
	TS_DIR_IDX_DOWNLINK,

	/** Bidirectional */
	TS_DIR_IDX_BIDI,

	TS_DIR_IDX_COUNT
};

/**
 * @brief SAE Message Sequence Types
 */
enum SAE_Msg {
	WLAN_AUTH_SAE_MSG_COMMIT = 1,
	WLAN_AUTH_SAE_MSG_CONFIRM
} ENUM_SHORT;

/**
 * @brief Power management mode.
 */
enum power_mgmt_mode {
	/** Active mode */
	ACTIVE_MODE = 1,

	/** Power save mode */
	PS_MODE,
};

typedef enum {
	UB_CHANNEL_INVALID = CHANNELS_START - 1,
	UB_CHANNEL_START   = CHANNELS_START,
	UB_CHANNEL_1       = 1,
	UB_CHANNEL_2,
	UB_CHANNEL_3,
	UB_CHANNEL_4,
	UB_CHANNEL_5,
	UB_CHANNEL_6,
	UB_CHANNEL_7,
	UB_CHANNEL_8,
	UB_CHANNEL_9,
	UB_CHANNEL_10,
	UB_CHANNEL_11,
	UB_CHANNEL_12,
	UB_CHANNEL_13,

	UB_CHANNEL_MAX = CHANNELS_END + 1,
	UB_CHANNEL_NUM = CHANNELS_END - CHANNELS_START + 1
} ENUM_SHORT ub_channel_t;

/**
 * @brief Bit positions for given channel.
 */
#define UB_CHANNEL_BIT(channel) (channel - CHANNELS_START)

#define UB_CHANNEL_VALID_MASK (uint32_t)((uint64_t)(1 << UB_CHANNEL_NUM) - 1)

#define UB_CHANNEL_IS_VALID(channel) \
	((channel >= CHANNELS_START) && (channel <= CHANNELS_END))

#define UB_CHANNEL_BITMAP_IS_VALID(channel_bitmap) \
	((channel_bitmap & ~UB_CHANNEL_VALID_MASK) == 0)

/**
 * @brief Return first channel set in the Bitmap with priority for 1, 6 and 11
 *
 * @param bmp
 * @return * ub_channel_t
 */
static inline ub_channel_t ub_channel_high_priority(uint32_t const bmp)
{
	/* Channels 1, 6, 11 have the priority if they are set in the BMP */
	if (UB_CHANNEL_IS_VALID(UB_CHANNEL_1) &&
	    UTILS_BIT_SELECT(bmp, UB_CHANNEL_1 - UB_CHANNEL_START)) {
		return UB_CHANNEL_1;
	}

	if ((UB_CHANNEL_IS_VALID(UB_CHANNEL_6)) &&
	    UTILS_BIT_SELECT(bmp, UB_CHANNEL_6 - UB_CHANNEL_START)) {
		return UB_CHANNEL_6;
	}

	if ((UB_CHANNEL_IS_VALID(UB_CHANNEL_11)) &&
	    UTILS_BIT_SELECT(bmp, UB_CHANNEL_11 - UB_CHANNEL_START)) {
		return UB_CHANNEL_11;
	}

	return utils_ffs_32(bmp) + UB_CHANNEL_START;
}

/**
 * @brief Sets a channel in the bitmap.
 *
 * This function sets the specified channel in the provided bitmap.
 *
 * @param[in,out] channels_bitmap A bitmap representing the selected channels.
 * @param[in] channel Channel number to set.
 *
 * @return UB_ERR_OK If the channel is successfully set.
 * @return UB_ERR_INVALID_PARAM If the channels_bitmap pointer is NULL.
 * @return UB_ERR_ILLEGAL_VALUE If an invalid channel number is provided.
 */
static inline ub_err_t ub_channel_set(uint32_t    *channels_bitmap,
                                      ub_channel_t channel)
{
	if (!channels_bitmap) {
		return UB_ERR_INVALID_PARAM;
	}

	*channels_bitmap |= (uint32_t)(1 << (UB_CHANNEL_BIT(channel)));

	return UB_ERR_OK;
}

/**
 * @brief Clears a channel in the bitmap.
 *
 * This function clears the specified channel in the provided bitmap.
 *
 * @param[in,out] channels_bitmap A bitmap representing the selected channels.
 * @param[in] channel Channel number to clear.
 *
 * @return UB_ERR_OK If the channel is successfully cleared.
 * @return UB_ERR_INVALID_PARAM If the channels_bitmap pointer is NULL.
 * @return UB_ERR_ILLEGAL_VALUE If an invalid channel number is provided.
 */
static inline ub_err_t ub_channel_clear(uint32_t *const channels_bitmap,
                                        ub_channel_t    channel)
{
	if (!channels_bitmap) {
		return UB_ERR_INVALID_PARAM;
	}

	*channels_bitmap &= ~(1 << UB_CHANNEL_BIT(channel));

	return UB_ERR_OK;
}

/**
 * @brief Checks if a channel is set in the bitmap.
 *
 * This function checks if the specified channel is set in the provided bitmap.
 *
 * @param[in] channels_bitmap A bitmap representing the selected channels.
 * @param[in] channel Channel number to check.
 *
 * @return true If the channel is set in the bitmap.
 * @return false If the channel is not set in the bitmap.
 * @return false If the channels_bitmap pointer is NULL.
 * @return false If an invalid channel number is provided.
 */
static inline bool ub_channel_is_set(uint32_t     channels_bitmap,
                                     ub_channel_t channel)
{
	return UTILS_BIT_SELECT(channels_bitmap, UB_CHANNEL_BIT(channel));
}

/**
 * @brief Retrieves the channel number from the channel bit.
 *
 * This function retrieves the channel number corresponding to the given
 * channel bit.
 *
 * @param[in] channel_bit The bit representing the channel.
 *
 * @return The channel number.
 * @return UB_ERR_ILLEGAL_VALUE If the channel bit is invalid.
 */
static inline ub_channel_t ub_get_channel_from_bit(uint32_t channel_bit)
{
	return utils_ffs_32(channel_bit) + UB_CHANNEL_START;
}

/**
 * @brief Counts the number of set bits in the channel bitmap.
 *
 * @param[in] channels_bitmap A bitmap representing the selected channels.
 *
 * @return The number of set bits.
 */
static inline int ub_channel_get_count(uint32_t channels_bitmap)
{
	int count = 0;
	while (channels_bitmap) {
		channels_bitmap &= (channels_bitmap - 1);
		count++;
	}
	return count;
}

/*****************************************************************************/
/* General structures                                                        */
/*****************************************************************************/

/**
 * @brief Access Category configurations.
 */
STRUCT_PACKED_BEGIN struct ac_config {
	/** The AC class identifier */
	uint8_t ac;

	/** The contention window minimum size (in slots) for the AC class */
	uint8_t cw_min;

	/** The contention window maximum size (in slots) for the AC class */
	uint16_t cw_max;

	/** The AIF value (in slots) for the AC class */
	uint8_t aifsn;

	/** The TXOP Limit (in microseconds) for the AC class */
	uint16_t txop_limit;
} STRUCT_PACKED_STRUCT;

/**
 * @brief WLAN Tx configurations
 */
STRUCT_PACKED_BEGIN struct tx_config {
	/** Number of ACs */
	uint8_t ac_count;

	/** ACs configurations */
	struct ac_config ac_conf[TX_CONFIG_AC_COUNT_MAX];

	/** Tx power */
	int16_t tx_power;
} STRUCT_PACKED_STRUCT;

/**
 * @brief Structure for storing received statistics.
 */
typedef STRUCT_PACKED_BEGIN struct rx_statistics {
	/** Sum of the packets that have been received successfully (including
	 * filtered) */
	uint32_t received_valid_packets_number;

	/** Sum of the packets that have been dropped due to FCS error */
	uint32_t received_fcs_error_packets_number;

	/** Sum of the packets that have been received but filtered out by one of
	 * the HW filters */
	uint32_t received_address_mismatch_packets_number;

	/** Average RSSI for all valid data packets received */
	int16_t average_data_ctrl_rssi;

	/** Average RSSI for all valid management packets received */
	int16_t average_mgmnt_rssi;

	/** Rate histogram for all valid packets received */
	uint16_t rate_histogram[WLAN_RATE_INDEXES_NUM];

	/** RSSI histogram from -40 to -87 (all below and above RSSI will appear
	 * in the first and last cells) */
	uint16_t rssi_histogram[WLAN_RSSI_HISTOGRAM_SIZE];

	/** The timestamp when collecting the statistics in microseconds */
	uint32_t start_time_stamp;

	/** The timestamp when the get statistics command was called */
	uint32_t get_time_stamp;
} STRUCT_PACKED_STRUCT ub_rx_stats_t;

/**
 * @brief Structure for storing PHY settings.
 */
typedef STRUCT_PACKED_BEGIN struct phy_settings {
	/** Bitmap of enabled 802.11 PHY modes */
	phy_mode_bmp_t mode_bmp;

	/** Bitmap of enabled rates (bgn) */
	rate_bmp_t rate_bmp;

	/** Enable (1) or disable (0) automatic rate adaptation */
	rate_adapt_t rate_adapt;

	/** Current PHY mode */
	phy_mode_t mode;

	/** Current data rate index */
	rate_idx_t rate_idx;

	/** Whether PREAMBLE_SHORT is allowed or not */
	preamble_t preamble;

	/** Whether GUARD_INTERVAL_SHORT is allowed or not */
	guard_interval_t guard_interval;
} STRUCT_PACKED_STRUCT phy_settings_t;

#endif /* WLAN_DEFS_H */
