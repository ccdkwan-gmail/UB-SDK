#ifndef WLAN_STRUCTS_H
#define WLAN_STRUCTS_H

#include "ub_sdk/wlan/wlan_defs.h"

/**
 * @brief WLAN scan command structure.
 */
typedef STRUCT_PACKED_BEGIN struct wlan_scan_cmd {
	/** SSID of AP */
	uint8_t ssid[SSID_LENGTH_MAX];

	/** SSID length */
	uint8_t ssid_len;

	/** Starting channel to scan */
	ub_channel_t channel;

	/** A Bitmap representing additional channels to scan after the starting
	 * channel */
	uint32_t channel_bitmap;

	/** BSSID of AP */
	uint8_t bssid[BSSID_LENGTH];

	/** BSS type */
	uint8_t bss_type;

	/** Scan type (passive/active) */
	uint8_t scan_type;

	/** Probe delay */
	uint8_t probe_delay;

	/** TBD */
	uint8_t min_chan_time;

	/** TBD */
	uint8_t max_chan_time;
} STRUCT_PACKED_STRUCT wlan_scan_cmd_t;

/**
 * @brief Scan cases enumeration.
 */
enum scan_cases {
	/** Passive scan */
	PASSIVE,

	/** Passive scan for specific SSID */
	PASSIVE_SPECIFIC_SSID,

	/** Active scan with wildcard SSID */
	ACTIVE_WILDCARD,

	/** Active scan for specific SSID */
	ACTIVE_SPECIFIC_SSID,

	/** Active scan for specific BSSID */
	ACTIVE_SPECIFIC_BSSID,

	/** Passive scan for specific BSSID */
	PASSIVE_SPECIFIC_BSSID,

	/** Active scan for specific channel list */
	ACTIVE_SPECIFIC_CHAN_LIST
};

/**
 * @brief WLAN connect command structure.
 */
typedef STRUCT_PACKED_BEGIN struct ub_host_cmd_wlan_connect {
	/** SSID of the network to connect to */
	uint8_t ssid[SSID_LENGTH_MAX];

	/** SSID length */
	uint8_t ssid_len;

	/** Starting channel to scan */
	ub_channel_t channel;

	/** Bitmap representing additional channels to scan after the specified
	 * channel */
	uint32_t channel_bitmap;

	/** Key management type */
	uint8_t key_mgmt_type;

	/** Passphrase / pre-shared key */
	uint8_t passphrase[IEEE80211_MAX_PASSPHRASE_LEN];

	/** Key type */
	ieee80211_key_type_t key_type;

	/** Passphrase length */
	uint8_t passphrase_len;

	/** BSSID of the network */
	uint8_t bssid[BSSID_LENGTH];

	/** Operational mode (either WLAN_STATION_MODE_STANDALONE or
	 * WLAN_STATION_MODE_BRIDGE) */
	uint8_t oper_mode;

	/** Flag - Use FW's MAC layer */
	uint8_t mac;

	/** Flag - Reassociate */
	uint8_t reassoc;
} STRUCT_PACKED_STRUCT wlan_cnct_cmd_t;

/**
 * @brief WLAN disconnect command structure.
 */
typedef STRUCT_PACKED_BEGIN struct wlan_disconnect_cmd {
	/** Reason code for disconnection (refer to enum ieee80211_reasoncode) */
	reason_t reason_code;
} STRUCT_PACKED_STRUCT wlan_disconnect_cmd_t;

/**
 * @brief Scan entry structure.
 */
typedef STRUCT_PACKED_BEGIN struct scan_entry {
	/** SSID length */
	uint8_t ssid_len;

	/** SSID */
	uint8_t ssid[SSID_LENGTH_MAX];

	/** BSSID */
	uint8_t bssid[BSSID_LENGTH];

	/** Beacon interval (used by SME to start the joining process) */
	uint16_t bi;

	/** Channel number */
	ub_channel_t channel;

	/** RSNA security enabled/disabled */
	uint8_t rsna_enabled;

	/** WPS enabled/disabled */
	uint8_t wps;

	/** OWE transition enabled/disabled */
	uint8_t owe_transition_en;

	/** RSSI value */
	int8_t rssi;

	/** Key management type */
	uint32_t key_mgmt;
} STRUCT_PACKED_STRUCT ub_scan_entry_t;

/**
 * @brief Scan OWE entry structure.
 */
typedef STRUCT_PACKED_BEGIN struct scan_owe_entry {
	/** BSSID of the related open beacon */
	uint8_t bssid_open[BSSID_LENGTH];

	/** BSSID of the OWE beacon */
	uint8_t bssid_owe[BSSID_LENGTH];

	/** OWE SSID length */
	uint8_t ssid_owe_len;

	/** OWE SSID */
	uint8_t ssid_owe[SSID_LENGTH_MAX];

	/** OWE band ID if present */
	uint8_t band_info;

	/** OWE channel number if present */
	uint8_t channel_info;
} STRUCT_PACKED_STRUCT ub_scan_owe_entry_t;

/**
 * @brief WLAN profile structure.
 */
typedef STRUCT_PACKED_BEGIN struct wlan_profile {
	/** SSID */
	uint8_t ssid[SSID_LENGTH_MAX];

	/** SSID length */
	uint8_t ssid_len;

	/** Key management type */
	uint8_t key_mgmt_type;

	/** Passphrase */
	uint8_t passphrase[IEEE80211_MAX_PASSPHRASE_LEN];

	/** Passphrase length */
	uint8_t passphrase_len;

	/** BSSID */
	uint8_t bssid[BSSID_LENGTH];

	/** Priority of the profile */
	uint8_t priority;

	/** Profile ID */
	uint8_t id;
} STRUCT_PACKED_STRUCT ub_wlan_prof_t;

/**
 * @brief Scan results structure.
 */
typedef struct scan_results {
	/** Pointer to scan entries */
	ub_scan_entry_t *entries;

	/** Number of scan entries */
	uint8_t num;
} scan_results_t;

/**
 * @brief WLAN scan response structure.
 */
typedef STRUCT_PACKED_BEGIN struct wlan_scan_resp {
	/** Number of entries */
	uint8_t n_entries;

	/** Scan entries/results (WLAN network entries) */
	ub_scan_entry_t entries[SCAN_ENTRIES_MAX];
} STRUCT_PACKED_STRUCT wlan_scan_resp_t;

/**
 * @brief WLAN scan OWE response structure.
 */
typedef STRUCT_PACKED_BEGIN struct wlan_scan_owe_resp {
	/** OWE scan entries */
	ub_scan_owe_entry_t owe_entries[SCAN_ENTRIES_MAX];
} STRUCT_PACKED_STRUCT wlan_scan_owe_resp_t;

/**
 * @brief WLAN ADDBA (Add Block Acknowledgement) send command structure.
 */
typedef STRUCT_PACKED_BEGIN struct wlan_addba_send_cmd {
	/** Traffic identifier */
	uint8_t tid;
} STRUCT_PACKED_STRUCT wlan_addba_send_cmd_t;

/**
 * @brief WLAN power management set command structure.
 */
typedef STRUCT_PACKED_BEGIN struct wlan_pwrmgmt_set_cmd {
	/** Power management mode */
	uint8_t mode;
} STRUCT_PACKED_STRUCT wlan_pwrmgmt_set_cmd_t;

/**
 * @brief WLAN ADDTS (Add Traffic Stream) send command structure.
 */
typedef STRUCT_PACKED_BEGIN struct wlan_addts_send_cmd {
	/** Traffic stream identifier */
	uint8_t tsid;

	/** Traffic direction */
	uint8_t direction;

	/** Nominal MAC service data unit size */
	uint16_t nominal_msdu_size;

	/** Mean data rate */
	uint32_t mean_data_rate;
} STRUCT_PACKED_STRUCT wlan_addts_send_cmd_t;

/**
 * @brief WLAN DELTS (Delete Traffic Stream) send command structure.
 */
typedef STRUCT_PACKED_BEGIN struct wlan_delts_send_cmd {
	/** Traffic stream identifier */
	uint8_t tsid;

	/** Traffic direction */
	uint8_t direction;

	/** Reason for deletion */
	uint8_t reason;
} STRUCT_PACKED_STRUCT wlan_delts_send_cmd_t;

#endif /* WLAN_STRUCTS_H */
