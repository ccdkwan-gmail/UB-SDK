
#include "ub_sdk/config/active_config.h"

#if CONFIG_UART_CMD_EN

#include "ub_sdk/sub_app.h"

#include "ub_sdk/bsp.h"

#include "ub_sdk/menu.h"
#include "ub_sdk/eval.h"
#include "ub_sdk/ub_wlan.h"
#include "ub_sdk/ub_owe.h"
#include "ub_sdk/ub_network.h"

#include "ub_sdk/ub_timer.h"
#include "ub_sdk/uart.h"

#include "ub_sdk/ui_power.h"
#include "ub_sdk/ui_network.h"
#include "ub_sdk/ui_wlan.h"
#include "ub_sdk/ui_rate_adapt.h"

#include "ub_sdk/debug/dbglvl.h"
#define DBGLOG_LEVEL CONFIG_DBGLVL_UI
#define BLOCK        "WLAN UI"
#include "ub_sdk/debug/dbglog.h"
#include "ub_sdk/debug/ubi_assert.h"

#include "ub_sdk/ub_pub_subs/ub_pub_subs.h"

#include "ub_sdk/flash.h"

#if CONFIG_FLASH_ENCRYPTION_SUPPORT_EN
#include "ub_sdk/rmem.h"
#include "ub_sdk/ui_encrypt.h"
#endif /* CONFIG_FLASH_ENCRYPTION_SUPPORT_EN */

#if CONFIG_PROVISION_EN
#include "ub_sdk/provisioning.h"
#include "ub_sdk/sta_provisioning.h"
#endif

#include "ub_sdk/wu_status.h"

#if CONFIG_BRIDGE_EN && CONFIG_WIZNET_EN
#include "ub_sdk/ub_wiznet.h"
#endif /* CONFIG_BRIDGE_EN && CONFIG_WIZNET_EN */

#if CONFIG_DPP_EN
#include "ub_sdk/ub_dpp.h"
#endif /* CONFIG_DPP_EN */

#if CONFIG_TB_EN
#include "tb.h"
#endif                       /* CONFIG_TB_EN */
static bool is_ctor = false; /* FIXME to be deleted */

MENU_CREATE(sta_eval_menu)
{
	if (!is_ctor) {
#if CONFIG_MAC_LAYER_EN
		wlan_sta_mode_set(WLAN_STATION_MODE_STANDALONE);
		/* layers constructors */
		/* construct and initialize MAC layer */
		wlan_if_t *wlan_if = wlan_sta_init();
#endif /* CONFIG_MAC_LAYER_EN */

#if CONFIG_NETWORK_EN
		network_tcp_ip_init(wlan_if);
#endif /* CONFIG_NETWORK_EN */

#if CONFIG_PROVISION_EN

		wu_flash_set_station_mode(WLAN_STATION_MODE_STANDALONE);
		provisioning_set_provisioned();

#endif /* CONFIG_PROVISION_EN */
		is_ctor = true;
	}

	switch (zchar) {
	case GRAVE_ACCENT:
		MENU_TITLE_BRD_UP();
		MENU_TITLE("NO", "Command", "Description");
		MENU_TITLE_BRD_MID();
#if CONFIG_EVAL_SYNC_EN
		MENU_ENTRY('1', "scan", "scan for APs");
#if CONFIG_EVAL_AUTH_EN && CONFIG_EVAL_ASSOC_EN
		MENU_ENTRY('2', "connect", "connect to an AP");
		MENU_ENTRY('3', "disconnect", "disconnect from the connected AP");
#endif /* CONFIG_EVAL_AUTH_EN && CONFIG_EVAL_ASSOC_EN */
#endif /* CONFIG_EVAL_SYNC_EN */
#if CONFIG_NETWORK_EN
		MENU_ENTRY('4', "ping", "use ping utility to verify communication");
		MENU_ENTRY('5', "ipconfig", "print the network configuration");
		MENU_ENTRY('6', "iperf", "run performance measurement over TCP/IP");
#endif /* CONFIG_NETWORK_EN */
#if CONFIG_POWER_DTIM && CONFIG_PS_EN
		MENU_ENTRY('7', "DTIM", "");
#endif
#if CONFIG_POWER_STATES_EN
		MENU_ENTRY('8', "sleep modes", "");
#endif
#if CONFIG_EVAL_RATE_SELECT_EN
		MENU_ENTRY('9', "rate select", "specify the PHY rate");
#endif
#if CONFIG_EVAL_SWITCH_EN
		MENU_ENTRY('S', "switch modes", "");
#endif
#if CONFIG_DPP_EN
		MENU_ENTRY('D', "Launch EasyConnect", "");
#endif
#if CONFIG_FLASH_ENCRYPTION_SUPPORT_EN
		if (!rmem_is_flash_encrypted()) {
			MENU_ENTRY('E', "Flash encryption", "");
		}
#endif
#if CONFIG_TB_EN
		MENU_ENTRY('T', "station TB", "");
#endif

		MENU_ENTRY('u', "Erase user data from flash", "");
		MENU_ENTRY('p', "Erase provisioning data from flash", "");

#if CONFIG_ADI_RF
		MENU_ENTRY('+', "ADI gain +", "");
		MENU_ENTRY('-', "ADI gain -", "");
		MENU_ENTRY('@', "ADI gain auto", "");
#endif /* CONFIG_ADI_RF && !ADI_AGC_EN */
		if (ui_menu_app_char_get())
			MENU_ENTRY(ui_menu_app_char_get(), ui_menu_app_menu_label_get(),
			           "");
		MENU_TITLE_BRD_DN();
		break;
#if CONFIG_EVAL_SYNC_EN
	case '1':
		MENU_SET(wlan_ui_scan_main);
		MENU_GET('`');
		break;
#if CONFIG_EVAL_AUTH_EN && CONFIG_EVAL_ASSOC_EN
	case '2':
		MENU_SET(wlan_ui_connect_scan_list);
		MENU_GET('`');
		break;
	case '3':
		wlan_disconnect_cmd_t cmd = { .reason_code =
			                              WLAN_REASON_DEAUTH_LEAVING };
		wlan_disconnect(&cmd, NULL);
		break;
#endif /* CONFIG_EVAL_AUTH_EN && CONFIG_EVAL_ASSOC_EN */
#endif /* CONFIG_EVAL_SYNC_EN */
#if CONFIG_NETWORK_EN
	case '4':
		MENU_SET(network_ping);
		MENU_GET('`');
		break;
	case '5':
		network_ipconfig();
		break;
	case '6':
		MENU_SET(network_iperf);
		MENU_GET('`');
		break;
#endif
#if CONFIG_POWER_DTIM && CONFIG_PS_EN
	case '7':
		MENU_SET(power_dtim);
		MENU_GET('`');
		break;
#endif /* CONFIG_POWER_DTIM && CONFIG_PS_EN */
#if CONFIG_POWER_STATES_EN
	case '8':
		MENU_SET(power_states);
		MENU_GET('`');
		break;
#endif /* CONFIG_POWER_STATES_EN */
#if CONFIG_EVAL_RATE_ADAPT_EN
	case '9':
		MENU_SET(rate_adapt_rate_set);
		MENU_GET('`');
		break;
#endif
#if CONFIG_DPP_EN
	case 'D':
		dpp_init_get()();
		break;
#endif /* CONFIG_DPP_EN */
#if CONFIG_EVAL_SWITCH_EN
	case 'S':
		wlan_role_switch();
		break;
#endif
#if CONFIG_FLASH_ENCRYPTION_SUPPORT_EN
		if (!rmem_is_flash_encrypted()) {
		case 'E':
			MENU_SET(flash_encrypt_menu);
			MENU_GET('`');
			break;
		}
#endif
#if CONFIG_TB_EN
	case 'T':
		MENU_SET(tb_eval_sta_menu);
		MENU_GET('`');
		break;
#endif
#if CONFIG_ADI_RF
	case '+':
		analog_rx_gain_inc(1);
		return;
	case '-':
		analog_rx_gain_dec(1);
		return;
	case '@':
		analog_rx_gain_auto();
		break;
#endif /* CONFIG_ADI_RF */
	case 'u':
		DBGLOG_FORCE("Erasing user data from flash.\n");
		flash_erase_usr_data();
		break;

	case 'p':
		DBGLOG_FORCE("Erasing provisioning from flash.\n");
		flash_erase_prov_data();
		break;
	default:
		if (zchar == ui_menu_app_char_get()) {
			MENU_SET(ui_menu_app_menu_get());
			MENU_GET('`');
		}
		break;
	}

	MENU_END();
}

MENU_CREATE(brg_eval_menu)
{
#if CONFIG_MAC_LAYER_EN
	wlan_if_t *wlan_if = wlan_sta_init();
#endif /* CONFIG_MAC_LAYER_EN */

#if CONFIG_BRIDGE_EN && CONFIG_WIZNET_EN
	wiznet_init(wlan_if);
#endif

#if CONFIG_PROVISION_EN

	wu_flash_set_station_mode(WLAN_STATION_MODE_BRIDGE);
	provisioning_set_provisioned();

#endif /* CONFIG_PROVISION_EN */

	wlan_sta_mode_set(WLAN_STATION_MODE_BRIDGE);

	switch (zchar) {
	case GRAVE_ACCENT:
		MENU_TITLE_BRD_UP();
		MENU_TITLE("NO", "Command", "Description");
		MENU_TITLE_BRD_MID();
#if CONFIG_EVAL_SYNC_EN
		MENU_ENTRY('1', "scan", "scan for APs");
#if CONFIG_EVAL_AUTH_EN && CONFIG_EVAL_ASSOC_EN
		MENU_ENTRY('2', "connect", "connect to an AP");
		MENU_ENTRY('3', "disconnect", "disconnect from the connected AP");
#endif /* CONFIG_EVAL_AUTH_EN && CONFIG_EVAL_ASSOC_EN */
#endif /* CONFIG_EVAL_SYNC_EN */
#if CONFIG_EVAL_RATE_SELECT_EN
		MENU_ENTRY('4', "rate select", "specify the PHY rate");
#endif
#if CONFIG_EVAL_SWITCH_EN
		MENU_ENTRY('S', "switch modes", "");
#endif
#if CONFIG_TB_EN
		MENU_ENTRY('T', "bridge TB", "");
#endif
#if CONFIG_EVAL_USE_ADI
		MENU_ENTRY('+', "ADI gain +", "");
		MENU_ENTRY('-', "ADI gain -", "");
		MENU_ENTRY('@', "ADI gain auto", "");
#endif /* CONFIG_EVAL_USE_ADI */
		if (ui_menu_app_char_get()) {
			MENU_ENTRY(ui_menu_app_char_get(), ui_menu_app_menu_label_get(),
			           "");
		}
		MENU_TITLE_BRD_DN();
		break;
#if CONFIG_EVAL_SYNC_EN
	case '1':
		MENU_SET(wlan_ui_scan_main);
		MENU_GET('`');
		break;
#if CONFIG_EVAL_AUTH_EN && CONFIG_EVAL_ASSOC_EN
	case '2':
		MENU_SET(wlan_ui_connect_scan_list);
		MENU_GET('`');
		break;
	case '3':
		wlan_disconnect_cmd_t cmd = { .reason_code =
			                              WLAN_REASON_DEAUTH_LEAVING };
		wlan_disconnect(&cmd, NULL);
		break;
#endif /* CONFIG_EVAL_AUTH_EN && CONFIG_EVAL_ASSOC_EN */
#endif /* CONFIG_EVAL_SYNC_EN */
#if CONFIG_EVAL_RATE_ADAPT_EN
	case '4':
		MENU_SET(rate_adapt_rate_set);
		MENU_GET('`');
		break;
#endif
#if CONFIG_EVAL_SWITCH_EN
	case 'S':
		wlan_role_switch();
		break;
#endif
#if CONFIG_TB_EN
	case 'T':
		MENU_SET(tb_eval_brg_menu);
		MENU_GET('`');
		break;
#endif /* TB_EN */
#if CONFIG_EVAL_USE_ADI
	case '+':
		analog_rx_gain_inc(1);
		return;
	case '-':
		analog_rx_gain_dec(1);
		return;
	case '@':
		analog_rx_gain_auto();
		break;
#endif /* CONFIG_EVAL_USE_ADI */
	default:
		if (zchar == ui_menu_app_char_get()) {
			MENU_SET(ui_menu_app_menu_get());
			MENU_GET('`');
		}
		break;
	}

	MENU_END();
}

MENU_CREATE(hosted_eval_menu)
{
	switch (zchar) {
	case GRAVE_ACCENT:
		MENU_TITLE_BRD_UP();
		MENU_TITLE("NO", "Command", "Description");
		MENU_TITLE_BRD_MID();
#if CONFIG_EVAL_RATE_SELECT_EN
		MENU_ENTRY('4', "rate select", "specify the PHY rate");
#endif
#if CONFIG_TB_EN
		MENU_ENTRY('T', "TB", "");
#endif
#if CONFIG_EVAL_USE_ADI
		MENU_ENTRY('+', "ADI gain +", "");
		MENU_ENTRY('-', "ADI gain -", "");
		MENU_ENTRY('@', "ADI gain auto", "");
#endif /* EVAL_USE_ADI */
		if (ui_menu_app_char_get()) {
			MENU_ENTRY(ui_menu_app_char_get(), ui_menu_app_menu_label_get(),
			           "");
		}
		MENU_TITLE_BRD_DN();
		break;
#if CONFIG_EVAL_RATE_SELECT_EN
	case '4':
		MENU_SET(rate_adapt_rate_set);
		MENU_GET('`');
		break;
#endif
#if CONFIG_TB_EN
	case 'T':
		MENU_SET(tb_eval_brg_menu);
		MENU_GET('`');
		break;
#endif /* TB_EN */
#if CONFIG_EVAL_USE_ADI
	case '+':
		analog_rx_gain_inc(1);
		return;
	case '-':
		analog_rx_gain_dec(1);
		return;
	case '@':
		analog_rx_gain_auto();
		break;
#endif /* EVAL_USE_ADI */
	default:
		if (zchar == ui_menu_app_char_get()) {
			MENU_SET(ui_menu_app_menu_get());
			MENU_GET('`');
		}
		break;
	}

	MENU_END();
}

#endif
