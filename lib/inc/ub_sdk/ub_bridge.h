#ifndef UB_BRIDGE_H
#define UB_BRIDGE_H

/**
 * @brief Registers a callback achieving the connection to an AP
 *
 * @param callback The callback function that achieves the connection to an AP
 * @param arg1 A pointer to a structure including the AP's parameters
 * @param arg2 A callback function called when the connection process has
 * completed
 */
void bridge_set_wlan_connect_cb(void *callback, void *arg1, void *arg2);

#endif /* UB_BRIDGE_H */
