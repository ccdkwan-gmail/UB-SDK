#ifndef UB_WLAN_H
#define UB_WLAN_H

#include "ub_sdk/platform/common.h"

#include "ub_sdk/wlan/wlan_defs.h"
#include "ub_sdk/wlan/wlan_structs.h"

/* clang-format off */
typedef void (*wlan_scan_fn)(ub_err_t err, ub_scan_entry_t *entries, size_t count);
typedef void (*wlan_connect_fn)(ub_err_t err, result_t result_code, uint8_t *ssid, uint8_t ssid_len, uint8_t *bssid);
typedef void (*wlan_disconnect_fn)(ub_err_t err, reason_t reason_code);
typedef void (*wlan_addba_send_fn)(ub_err_t err);
typedef void (*wlan_addts_send_fn)(ub_err_t err);
typedef void (*wlan_delts_send_fn)(ub_err_t err, uint8_t tsdi, uint8_t direction, reason_t reason);
typedef void (*wlan_pwrmgmt_set_fn)(ub_err_t err);
/* clang-format on */

typedef struct wlan_if_s wlan_if_t;

/**
 * @brief Initialize the wifi module as a station
 *
 */
wlan_if_t *wlan_sta_init(void);

/**
 * @brief Initialize the wifi module as an access point
 *
 */
wlan_if_t *wlan_ap_init(void);

/**
 * @brief Scan for available APs
 *
 * @param[in] scan_cmd pointer to scan command struct
 * @param[in] cb pointer to function to call after scan is done
 *
 * @returns error code
 */
ub_err_t wlan_scan(wlan_scan_cmd_t *scan_cmd, wlan_scan_fn cb);

/**
 * @brief DUMP Scan Entries Table
 *
 * @param[in] entries Pointer to Scan Entries Array
 * @param[in] num Size of Scan Entries Array
 * @param[in] menu Show menu (useful for connect menu)
 */
void wlan_scan_results_dump(ub_scan_entry_t *entries, size_t num, bool menu);

/**
 * @brief Connect to a specific AP
 *
 * @param[in] connect_cmd pointer to connect command struct
 * @param[in] cb pointer to function to call after connect is done
 */
ub_err_t wlan_connect(wlan_cnct_cmd_t *connect_cmd, wlan_connect_fn cb);

/**
 * @brief WLAN Number of Scan Entries Getter
 *
 * @return int8_t Number of Entries or -1 if Failure or no scan launched yet
 */
int8_t wlan_nb_entries_get();

/**
 * @brief WLAN Scan Entries Reset to Default Values
 *
 */
void wlan_reset_scan_entries();

/**
 * @brief WLAN Scan Entries Getter
 *
 * @returns Pointer to Scan Entry Array
 */
ub_scan_entry_t *wlan_scan_entries_get();

/**
 * @brief Hex String to String Array MAC Address Convertor
 *
 * @param[in] mac_str Input MAC Address Hex String of size
 * (2*IEEE80211_MAC_ADDR_LEN)
 * @param[out] mac_arr Parsed MAC Address Value of size IEEE80211_MAC_ADDR_LEN
 */
void wlan_mac_str2arr(const char *mac_str, uint8_t *const mac_arr);

/**
 * @brief Disconnects from the WLAN Access Point
 *
 * @param[in] disconnect_cmd Pointer to the disconnect command structure
 * @param[in] cb             Pointer to the callback function to be executed
after the disconnection
 *
 * @return UB_ERR_QUEUED If the disconnection request is sent and awaiting
callback
 * @return UB_ERR_OK If the device is already disconnected
 * @return An error code indicating failure, otherwise
 */
ub_err_t wlan_disconnect(wlan_disconnect_cmd_t *disconnect_cmd,
                         wlan_disconnect_fn     cb);

/**
 * @brief Check if SOC is WLAN Associated to any peer
 *
 * @return true if WLAN Association Phase is already dine
 * @return false if Not Associated to any peer
 */
bool wlan_is_associated();

/**
 * @brief WLAN Reconnect to previously configured Peer
 *
 */
ub_err_t wlan_reconnect();

/**
 * @brief Returns whether the SOC is WLAN connected to a peer or not
 *
 * @return true if Connected to Peer
 * @return false if not connected to peer
 */
bool wlan_is_connected(void);

/**
 * @brief Sends ADDBA frame to access point
 *
 * @param[in] addba_send_cmd pointer to addba-send command struct
 * @param[in] cb pointer to function to call after sending ADDBA frame is done
 *
 * @return UB_ERR_QUEUED if request is successful
 * @return UB_ERR_FAILURE otherwise
 */
ub_err_t wlan_addba_send(wlan_addba_send_cmd_t *addba_send_cmd,
                         wlan_addba_send_fn     cb);

/**
 * @brief Sends ADDTS request to access point
 *
 * @param[in] addts_send_cmd pointer to addts-send command struct
 * @param[in] cb pointer to function to call after sending ADDTS request is
 * done
 *
 * @return UB_ERR_OK if request is successful
 * @return UB_ERR_FAILURE otherwise
 */
ub_err_t wlan_addts_send(wlan_addts_send_cmd_t *addts_send_cmd,
                         wlan_addts_send_fn     cb);

/**
 * @brief Sends DELTS request to access point
 *
 * @param[in] delts_send_cmd pointer to delts-send command struct
 * @param[in] cb pointer to function to call after sending ADDTS request is
 * done
 *
 * @return UB_ERR_OK if request is successful
 * @return UB_ERR_FAILURE otherwise
 */
ub_err_t wlan_delts_send(wlan_delts_send_cmd_t *delts_send_cmd,
                         wlan_delts_send_fn     cb);

/**
 * @brief Retreive current WLAN BSSID if associated to an access point
 *
 * @param[out] bssid BSSID MAC Address
 *
 * @return UB_ERR_OK: In case of success
 * @return An error code: Otherwise
 */
ub_err_t wlan_bssid_get(uint8_t bssid[BSSID_LENGTH]);

/**
 * @brief Sets power management mode
 *
 * @param[in] pwrmgmt_set_cmd pointer to pwrmgmt-set command struct
 * @param[in] cb pointer to function to call after power management mode is set
 *
 * @return UB_ERR_OK if request is successful
 * @return UB_ERR_FAILURE otherwise
 */
ub_err_t wlan_pwrmgmt_set(wlan_pwrmgmt_set_cmd_t *pwrmgmt_set_cmd,
                          wlan_pwrmgmt_set_fn     cb);

/**
 * @brief WLAN Station Mode Setter
 *
 * @param oper_mode Operating Mode, Bridge or Standalone-Station
 */
void wlan_sta_mode_set(wlan_station_mode_t oper_mode);

/**
 * @brief WLAN Station Operating Mode Getter
 *
 * @note shall only b eexecuted in Station Operating Role, Otherwise value is
 * non-important
 *
 * @return wlan_station_mode_t Either Bridge-Station or Standalone-Station
 */
wlan_station_mode_t wlan_sta_mode_get();

/**
 * @brief WLAN Operating Role Getter, Either AP or Station
 *
 * @return wlan_role_t WLAN SOC Operating Role
 */
wlan_role_t wlan_oper_role_get();

/**
 * @brief WLAN Operating Role Setter, Either AP or Station
 *
 * @param role WLAN Role
 */
void wlan_oper_role_set(wlan_role_t role);

/**
 * @brief WLAN Role Switch (AP to Station, Station to AP)
 *
 * @details SOC will restart into the other mode
 *
 */
void wlan_role_switch();

/**
 * @brief enable block ack for a specific traffic
 *
 * @param tid
 */
void wlan_tx_agg_enable(const uint8_t tid);

/**
 * @brief enable block ack for a specific traffic
 *
 * @param tid
 */
void wlan_tx_agg_disable(const uint8_t tid);

#endif /* UB_WLAN_H */
