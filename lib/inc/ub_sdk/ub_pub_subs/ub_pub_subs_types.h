#ifndef SDK_UB_PUB_SUBS_TYPES_H
#define SDK_UB_PUB_SUBS_TYPES_H

#include "ub_sdk/platform/common.h"
#include "ub_sdk/wlan/ieee80211.h"

/**
 * @brief the callback function used for topic registration and called with a
 * pointer to the topic arguments(message) upon publishing
 *
 */
typedef void (*user_pubsubs_topic_handler_t)(void *me, void *args);
typedef void *user_pubsubs_registration_t;

/**
 * @param UB_TOPIC_SCAN_DONE is associated with user_topic_scan_done_arg_t
 * message published when Scaning for APs is done
 * @param UB_TOPIC_GOT_IP is assicated with user_topic_got_ip_arg_t message
 * published when the network interface gets its own IP address
 * @param UB_TOPIC_WLAN_CONNECTED is assicated with
 * user_topic_wlan_connected_arg_t message, published when the station become
 * connected
 * @param UB_TOPIC_WLAN_DISCONNECTED is assicated with
 * user_topic_wlan_disconnected_arg_t message, published when the station
 * become disconnected
 *
 */
typedef enum {
	UB_TOPIC_SCAN_DONE,
	UB_TOPIC_GOT_IP,
	UB_TOPIC_WLAN_CONNECTED,
	UB_TOPIC_WLAN_DISCONNECTED,
	UB_USER_TOPIC_MAX
} user_pubsubs_topic_id_t;

/**
 * @brief message or argument associated with UB_TOPIC_SCAN_DONE
 *
 */
typedef struct {
	uint8_t anything;
} user_topic_scan_done_arg_t;

/**
 * @brief message or argument associated with UB_TOPIC_GOT_IP
 *
 */
typedef struct {
	void *netif;
} user_topic_got_ip_arg_t;

/**
 * @brief message or argument associated with UB_TOPIC_WLAN_CONNECTED
 *
 */
typedef struct {
	uint8_t anything;
} user_topic_wlan_connected_arg_t;

/**
 * @brief message or argument associated with UB_TOPIC_WLAN_DISCONNECTED
 *
 */
typedef struct {
	mac_addr_t peer_addr;
} user_topic_wlan_disconnected_arg_t;

#endif /* SDK_UB_PUB_SUBS_TYPES_H */
