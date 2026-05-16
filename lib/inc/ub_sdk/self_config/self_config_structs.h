#ifndef SELF_CONFIG_STRUCTS_H
#define SELF_CONFIG_STRUCTS_H

#include "ub_sdk/platform/common.h"
#include "ub_sdk/ub_board_settings.h"
#include "ub_sdk/wlan/wlan_defs.h"

typedef struct {
	uint64_t self_addr;
	uint8_t  self_ap_ssid[SSID_LENGTH_MAX];
	uint8_t  self_ap_passphrase[IEEE80211_MAX_PASSPHRASE_LEN];
	uint8_t  self_ap_channel;
} self_config_t;

extern self_config_t self_configuration;

#endif /* SELF_CONFIG_STRUCTS_H */
