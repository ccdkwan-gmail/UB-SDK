
#include "ub_sdk/config/active_config.h"

#if CONFIG_UART_CMD_EN

#include "ub_sdk/ub_wlan.h"

#include "ub_sdk/menu.h"
#include "ub_sdk/eval.h"
#include "ub_sdk/ub_wlan.h"
#include "ub_sdk/ub_owe.h"
#include "ub_sdk/ub_network.h"

#include "ub_sdk/default_timer.h"
#include "ub_sdk/uart.h"

#include "ub_sdk/debug/dbglvl.h"
#define DBGLOG_LEVEL CONFIG_DBGLVL_UI
#define BLOCK        "WLAN UI"
#include "ub_sdk/debug/dbglog.h"
#include "ub_sdk/debug/ubi_assert.h"

#include "ub_sdk/ub_pub_subs/ub_pub_subs.h"

#if CONFIG_PROVISION_EN
#include "ub_sdk/provisioning.h"
#endif

ub_scan_entry_t *ui_wlan_scan_entries;

uint8_t                  custom_ap_ssid[SSID_LENGTH_MAX];
char                     custom_ap_bssid_str[IEEE80211_MAC_ADDR_LEN * 2];
uint8_t                  custom_ap_bssid_arr[IEEE80211_MAC_ADDR_LEN];
char                     custom_ap_selection_nb_char[5];
uint8_t                  custom_ap_selection_nb;
char                     custom_channel_nb_char[5];
ub_channel_t             custom_channel_nb;
uint8_t                  chan_list_custom_cnt = 0;
uint32_t                 channel_bitmap_custom;
char                     custom_ap_passphrase[64];
enum key_management_type key_mgmt_type;

/* FIXME:
 * Propmpt Used To choose Provisioning Station Mode Instead of Getting
 * it from mac upper layer, it's a temporary solution
 * */

void ui_wlan_scan_cb(ub_err_t err, ub_scan_entry_t *entries, size_t count)
{
	/* dump */
	if (err == UB_ERR_OK) {
		wlan_scan_results_dump(entries, count, false);
		/* other stuff */
	}
}

static void send_scan_cmd(char *ssid, uint8_t ssid_len, ub_channel_t channel,
                          uint32_t channel_bitmap, uint8_t bss_id[6],
                          uint8_t bss_type, uint8_t scan_type,
                          uint8_t probe_delay, uint8_t min_chan_time,
                          uint8_t max_chan_time, wlan_scan_fn cb)
{
	DBGLOG_TRACE();
	wlan_scan_cmd_t scan_cmd = { 0 };

	memcpy(scan_cmd.ssid, ssid, ssid_len);
	scan_cmd.ssid_len = ssid_len;

	scan_cmd.channel        = channel;
	scan_cmd.channel_bitmap = channel_bitmap;

	memcpy(scan_cmd.bssid, bss_id, 6);

	scan_cmd.bss_type      = bss_type;
	scan_cmd.scan_type     = scan_type;
	scan_cmd.probe_delay   = probe_delay;
	scan_cmd.min_chan_time = min_chan_time;
	scan_cmd.max_chan_time = max_chan_time;

	wlan_scan(&scan_cmd, cb);
}

static void _wlan_scan(enum scan_cases scan_case, wlan_scan_fn cb)
{
	DBGLOG_TRACE();
	uint32_t channel_bitmap = (UB_CHANNEL_VALID_MASK);

	switch (scan_case) {
	case PASSIVE:
		send_scan_cmd("", 0, UB_CHANNEL_INVALID, channel_bitmap,
		              (uint8_t *)BROADCAST_CG, BSS_TYPE_INFRASTRUCTURE,
		              WLAN_SCAN_TYPE_PASSIVE, 0, 0, 0, cb);
		break;
	case PASSIVE_SPECIFIC_SSID:
		memset(custom_ap_ssid, 0, 32);

		DBGLOG_FORCE("Enter the SSID: ");
		console_gets((char *)custom_ap_ssid);
		send_scan_cmd((char *)custom_ap_ssid, strlen((char *)custom_ap_ssid),
		              UB_CHANNEL_INVALID, channel_bitmap,
		              (uint8_t *)BROADCAST_CG, BSS_TYPE_INFRASTRUCTURE,
		              WLAN_SCAN_TYPE_PASSIVE, 0, 0, 0, cb);
		break;
	case ACTIVE_WILDCARD:
		channel_bitmap = UB_CHANNEL_VALID_MASK;
		send_scan_cmd("", 0, UB_CHANNEL_INVALID, channel_bitmap,
		              (uint8_t *)BROADCAST_CG, BSS_TYPE_INFRASTRUCTURE,
		              WLAN_SCAN_TYPE_ACTIVE, 0, 0, 0, cb);
		break;
	case ACTIVE_SPECIFIC_SSID:
		memset(custom_ap_ssid, 0, 32);

		DBGLOG_FORCE("Enter the SSID: ");
		console_gets((char *)custom_ap_ssid);
		send_scan_cmd((char *)custom_ap_ssid, strlen((char *)custom_ap_ssid),
		              UB_CHANNEL_INVALID, channel_bitmap,
		              (uint8_t *)BROADCAST_CG, BSS_TYPE_INFRASTRUCTURE,
		              WLAN_SCAN_TYPE_ACTIVE, 0, 0, 0, cb);
		break;
	case ACTIVE_SPECIFIC_BSSID:
		memset(custom_ap_bssid_str, 0, 2 * IEEE80211_MAC_ADDR_LEN);
		memset(custom_ap_bssid_arr, 0, IEEE80211_MAC_ADDR_LEN);

		DBGLOG_FORCE("Enter BSSID [xxxxxxxxxxxx]: ");
		console_gets(custom_ap_bssid_str);
		wlan_mac_str2arr(custom_ap_bssid_str, custom_ap_bssid_arr);
		send_scan_cmd("", 0, UB_CHANNEL_INVALID, channel_bitmap,
		              custom_ap_bssid_arr, BSS_TYPE_INFRASTRUCTURE,
		              WLAN_SCAN_TYPE_ACTIVE, 0, 0, 0, cb);
		break;
	case PASSIVE_SPECIFIC_BSSID:
		memset(custom_ap_bssid_str, 0, 2 * IEEE80211_MAC_ADDR_LEN);
		memset(custom_ap_bssid_arr, 0, IEEE80211_MAC_ADDR_LEN);

		DBGLOG_FORCE("Enter BSSID [xxxxxxxxxxxx]: ");
		console_gets(custom_ap_bssid_str);
		wlan_mac_str2arr(custom_ap_bssid_str, custom_ap_bssid_arr);
		send_scan_cmd("", 0, 0, channel_bitmap, custom_ap_bssid_arr,
		              BSS_TYPE_INFRASTRUCTURE, WLAN_SCAN_TYPE_PASSIVE, 0, 0, 0,
		              cb);
		break;
	case ACTIVE_SPECIFIC_CHAN_LIST:
		DBGLOG_FORCE("Enter channels one by one\n");
		DBGLOG_FORCE(" - 0 first time for default channels (1, 6, 11)\n");
		DBGLOG_FORCE(" - 0 to end\n");
		chan_list_custom_cnt  = 0;
		channel_bitmap_custom = 0;
		do {
			DBGLOG_FORCE("New channel: ");
			console_gets(custom_channel_nb_char);
			custom_channel_nb = utils_atoi(custom_channel_nb_char);
			if ((custom_channel_nb == 0) && (chan_list_custom_cnt == 0)) {
				channel_bitmap_custom = channel_bitmap;
				break;
			}
			if (custom_channel_nb != 0) {
				ub_channel_set(&channel_bitmap_custom, custom_channel_nb);
				chan_list_custom_cnt++;
			}
		} while (custom_channel_nb != 0);
		DBGLOG_FORCE("Scanning will be done for channels:\n");
		for (uint32_t channel_bit = 1; channel_bit & UB_CHANNEL_VALID_MASK;
		     channel_bit <<= 1) {
			if (channel_bit & channel_bitmap_custom) {
				DBGLOG_FORCE("%d  ", ub_get_channel_from_bit(channel_bit));
			}
		}
		DBGLOG_FORCE("\n");
		send_scan_cmd("", 0, UB_CHANNEL_INVALID, channel_bitmap_custom,
		              (uint8_t *)BROADCAST_CG, BSS_TYPE_INFRASTRUCTURE,
		              WLAN_SCAN_TYPE_ACTIVE, 0, 0, 0, cb);
		break;
	default:
		break;
	}
}

MENU_CREATE(wlan_ui_scan_main)
{
#if CONFIG_EVAL_SYNC_EN
	switch (zchar) {
	case GRAVE_ACCENT:
		MENU_TITLE_BRD_UP();
		MENU_TITLE("NO", "Command", "Description");
		MENU_TITLE_BRD_MID();
		MENU_ENTRY('1', "Passive", "Based on beacon reception");
		MENU_ENTRY('2', "Active", "Transmit probe request");
		MENU_TITLE_BRD_DN();
		break;
	case '1':
		DBGLOG_FORCE("PASSIVE Scan: \n");
		_wlan_scan(PASSIVE, ui_wlan_scan_cb);
		break;
	case '2':
		DBGLOG_FORCE("ACTIVE Scan: \n");
		_wlan_scan(ACTIVE_WILDCARD, ui_wlan_scan_cb);
		break;
	case ASCII_BACKSPACE:
		MENU_BCK();
		break;
	default:
		return;
	}
#endif /* CONFIG_EVAL_SYNC_EN */
	MENU_END();
}

/********* CONNECT *********/

#define RECONNECT_ATTEMPTS (3)

static ub_timer_t *reconnect_timer    = UB_TIMER_INVALID;
static uint8_t     reconnect_attempts = 0;

static wlan_cnct_cmd_t connect_cmd = { 0 };

static void net_got_ip_cb(void *me, void *arg);

static void sme_connect_cb(ub_err_t err, result_t result_code, uint8_t *ssid,
                           uint8_t ssid_len, uint8_t *bssid);

static void sme_reconnect(ub_timer_t *timer, void *arg)
{
	ub_timer_free(reconnect_timer);
	UB_TIMER_INVALIDATE(reconnect_timer);
	DBGLOG_FORCE("reconnecting (%d/%d)...\n", reconnect_attempts,
	             RECONNECT_ATTEMPTS);
	wlan_connect(&connect_cmd, sme_connect_cb);
}

static void net_got_ip_cb(void *me, void *arg)
{
#if CONFIG_NETWORK_EN
	network_ipconfig();
#endif /* CONFIG_NETWORK_EN */
}

void sme_connect_cb(ub_err_t err, result_t result_code, uint8_t *ssid,
                    uint8_t ssid_len, uint8_t *bssid)
{
#if CONFIG_SME_EN
	static uint8_t rgstrd = false;

	if (UB_ERR_OK == err) {
		if (!rgstrd) {
#if CONFIG_PUBSUB_EN
			user_pub_subs_register(UB_TOPIC_GOT_IP, NULL, net_got_ip_cb);
#endif /* CONFIG_PUBSUB_EN */
			rgstrd = true;
		}
	} else if (++reconnect_attempts <= RECONNECT_ATTEMPTS) {
		DEFAULT_TIMER_PARAMS(t, 5000, 0, DEFAULT_TIMER_RES_TIME_UNIT,
		                     sme_reconnect, timerAO_get(), NULL, false);

		if ((reconnect_timer = default_timer_alloc(
				 &t_timer_params, &t_fired_params)) != UB_TIMER_INVALID) {
			ub_timer_start(reconnect_timer);
		}
	}
#endif /* CONFIG_SME_EN */
}

void _wlan_connect()
{
	if (connect_cmd.channel != UB_CHANNEL_INVALID) {
		if (connect_cmd.channel_bitmap == 0) {
			connect_cmd.channel_bitmap = UB_CHANNEL_VALID_MASK;
		}
	}

	connect_cmd.mac    = 1;
	reconnect_attempts = 0;

	wlan_connect(&connect_cmd, sme_connect_cb);
}

ub_err_t wlan_connect_custom()
{
	memset(custom_ap_ssid, 0, 32);
	memset(custom_ap_passphrase, 0, 64);

	DBGLOG_FORCE("\nEnter the SSID: ");
	console_gets((char *)custom_ap_ssid);

	DBGLOG_FORCE("Enter passphrase (BLANK for Open): ");
	console_gets(custom_ap_passphrase);

	if (strlen((char *)custom_ap_ssid) == 0) {
		DBGLOG_FORCE("No valid SSID entered\n");
		return UB_ERR_FAILURE;
	}

	if (strlen(custom_ap_passphrase) == 0) {
		key_mgmt_type = KEY_MGMT_TYPE_NONE;
	} else {
		key_mgmt_type = KEY_MGMT_TYPE_WPA2_PSK;
	}

	memset((uint8_t *)&connect_cmd, 0, sizeof(wlan_cnct_cmd_t));

	/* BSSID */
	memcpy(connect_cmd.bssid, (uint8_t *)BROADCAST_CG,
	       sizeof(connect_cmd.bssid));
	DBGLOG_VERBOSE("BSSID :");
	DBGLOG_HEXDUMP_DEBUG(connect_cmd.bssid, sizeof(connect_cmd.bssid));

	/* SSID */
	memcpy(connect_cmd.ssid, (uint8_t *)custom_ap_ssid,
	       sizeof(connect_cmd.ssid));
	DBGLOG_VERBOSE("SSID :");
	DBGLOG_HEXDUMP_DEBUG(connect_cmd.ssid, sizeof(connect_cmd.ssid));

	/* SSID length */
	connect_cmd.ssid_len = (uint8_t)strlen((const char *)connect_cmd.ssid);
	DBGLOG_VERBOSE("SSID len = %d", connect_cmd.ssid_len);

	/* Key management type */
	connect_cmd.key_mgmt_type = key_mgmt_type;

	/* Passphrase */
	memcpy(connect_cmd.passphrase, (char *)custom_ap_passphrase,
	       strlen(custom_ap_passphrase));

	/* Passphrase length */
	connect_cmd.passphrase_len = strlen(custom_ap_passphrase);

	/* Channel */
	connect_cmd.channel = UB_CHANNEL_INVALID;

	/* Channel bitmap */
	connect_cmd.channel_bitmap = 0;

#if CONFIG_PROVISION_EN
	if (prov_custom_ap_cb) {
		prov_custom_ap_cb(&connect_cmd);
	}
#endif
	DBGLOG_FORCE("CONNECTING to %s...\n", custom_ap_ssid);

	_wlan_connect();

	return UB_ERR_OK;
}

void wlan_connect_custom_start_scan()
{
	wlan_reset_scan_entries();
	DBGLOG_FORCE("\nSCANNING ...\n");
	_wlan_scan(ACTIVE_WILDCARD, ui_wlan_scan_cb);
}

MENU_CREATE(wlan_ui_connect_scan_list)
{
	switch (zchar) {
	case GRAVE_ACCENT:
		if (wlan_nb_entries_get() > 0) {
			ui_wlan_scan_entries = wlan_scan_entries_get();
			if (ui_wlan_scan_entries) {
				wlan_scan_results_dump(ui_wlan_scan_entries,
				                       wlan_nb_entries_get(), true);
			}
			return;
		}
		wlan_connect_custom_start_scan();
		return;
	case 's':
		wlan_connect_custom_start_scan();
		return;
	case 'm':
		wlan_connect_custom();
		return;
	case ASCII_ENTER:
		if (wlan_nb_entries_get() == 0) {
			DBGLOG_FORCE("There is no AP to connect to \n");
			return;
		}
		ui_wlan_scan_entries = wlan_scan_entries_get();
		if (ui_wlan_scan_entries) {
			DBGLOG_HEXDUMP_VERBOSE((uint8_t *)&ui_wlan_scan_entries,
			                       wlan_nb_entries_get() *
			                           sizeof(ub_scan_entry_t));
		}
		DBGLOG_FORCE("Connect to: ");
		console_gets(custom_ap_selection_nb_char);
		custom_ap_selection_nb = utils_atoi(custom_ap_selection_nb_char);
		if (custom_ap_selection_nb >= wlan_nb_entries_get()) {
			DBGLOG_FORCE("Wrong selection\n");
			return;
		}
		break;
	case ASCII_BACKSPACE:
		MENU_BCK();
		return;
	default:
		return;
	}

#if CONFIG_OWE_EN
	/* OWE AKM? Get OWE BSSID if Transition Mode & Passphrase don't ask for
	 * Passphrase */
	if (scan_entry_is_owe(&ui_wlan_scan_entries[custom_ap_selection_nb])) {
		key_mgmt_type = KEY_MGMT_TYPE_OWE;
	} else
#endif /* CONFIG_OWE_EN */
		if (ui_wlan_scan_entries[custom_ap_selection_nb].rsna_enabled) {
			size_t _passphrase_len = 0;
			if (ui_wlan_scan_entries[custom_ap_selection_nb].wps) {
				/* Nothing TODO Till Now */
			} else {
				do {
					DBGLOG_FORCE(
						"\nEnter passphrase (or Press Enter to Discard): ");
					_passphrase_len = console_gets(custom_ap_passphrase);
					if (_passphrase_len == 0) {
						MENU_GET('`');
						return;
					} else if (_passphrase_len <
					           IEEE80211_MIN_PASSPHRASE_LEN) {
						DBGLOG_FORCE("Invalid Passphrase Length\n");
					}
				} while (_passphrase_len < IEEE80211_MIN_PASSPHRASE_LEN);
			}
			key_mgmt_type = KEY_MGMT_TYPE_WPA2_PSK;
		} else {
			key_mgmt_type = KEY_MGMT_TYPE_NONE;
		}

	memset((uint8_t *)&connect_cmd, 0, sizeof(wlan_cnct_cmd_t));

	/* BSSID */
	memcpy(connect_cmd.bssid,
	       (uint8_t *)ui_wlan_scan_entries[custom_ap_selection_nb].bssid,
	       sizeof(connect_cmd.bssid));
	DBGLOG_VERBOSE("BSSID :");
	DBGLOG_HEXDUMP_DEBUG(connect_cmd.bssid, sizeof(connect_cmd.bssid));

	/* SSID */
	memcpy(connect_cmd.ssid,
	       (uint8_t *)ui_wlan_scan_entries[custom_ap_selection_nb].ssid,
	       sizeof(connect_cmd.ssid));
	DBGLOG_VERBOSE("SSID :");
	DBGLOG_HEXDUMP_DEBUG(connect_cmd.ssid, sizeof(connect_cmd.ssid));

	/* SSID length */
	connect_cmd.ssid_len = (uint8_t)strlen((const char *)connect_cmd.ssid);
	DBGLOG_VERBOSE("SSID len = %d\n", connect_cmd.ssid_len);

	/* Key management type */
	connect_cmd.key_mgmt_type = key_mgmt_type;
	DBGLOG_VERBOSE("key_mgmt_type = %d\n", connect_cmd.key_mgmt_type);

	/* Passphrase */
	memcpy(connect_cmd.passphrase, (char *)custom_ap_passphrase,
	       strlen(custom_ap_passphrase));
	DBGLOG_HEXDUMP_VERBOSE(connect_cmd.passphrase,
	                       strlen(custom_ap_passphrase));

	/* Passphrase length */
	connect_cmd.passphrase_len = strlen(custom_ap_passphrase);
	DBGLOG_VERBOSE("passphrase_len = %d\n", connect_cmd.passphrase_len);

	/* Channel */
	connect_cmd.channel = ui_wlan_scan_entries[custom_ap_selection_nb].channel;

	/* Channel bitmap */
	connect_cmd.channel_bitmap = 0;

	channel_bitmap_custom      = 0;
	connect_cmd.channel_bitmap = channel_bitmap_custom;

	DBGLOG_VERBOSE("chan = %d | bmp: %x\n", connect_cmd.channel,
	               connect_cmd.channel_bitmap);

#if CONFIG_PROVISION_EN
	if (prov_custom_ap_cb) {
		prov_custom_ap_cb(&connect_cmd);
	}
#endif

	DBGLOG_FORCE("CONNECTING to %s...\n",
	             ui_wlan_scan_entries[custom_ap_selection_nb].ssid);

	_wlan_connect();

	MENU_BCK();
	MENU_END();
}

#endif
