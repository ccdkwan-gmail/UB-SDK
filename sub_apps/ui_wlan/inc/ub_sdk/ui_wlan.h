#ifndef UI_WLAN_H
#define UI_WLAN_H

/**
 * @brief menu to apply wlan scanning options
 *
 * @param zchar character that represent the desired option
 */
void wlan_ui_scan_main(char zchar);

/**
 * @brief menu to apply wlan connection options
 *
 * @param zchar character that represent the desired option
 */
void wlan_ui_connect_scan_list(char zchar);

/**
 * @brief Resets scan entries and perform an active wildcard scan
 *
 */
void wlan_connect_custom_start_scan();

#endif /* UI_WLAN_H */
