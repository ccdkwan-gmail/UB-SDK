#include "ub_sdk/eval.h"


#define BLOCK "EVAL"
#include "ub_sdk/debug/dbglog.h"

#include "ub_sdk/config/active_config.h"
#include "ub_sdk/ub_wlan.h"
#include "ub_sdk/ub_network.h"

#include "ub_sdk/sub_app.h"

/* ui menus */
#include "ub_sdk/ui_wlan.h"
#include "ub_sdk/ui_network.h"
#include "ub_sdk/ui_rate_adapt.h"

#include "ub_sdk/menu.h"

#include "ub_sdk/max98091.h"
#include "ub_sdk/i2c.h"

MENU_CREATE(max98091_menu)
{
	switch (zchar) {
	case GRAVE_ACCENT:
		MENU_TITLE_BRD_UP();
		MENU_TITLE("NO", "Command", "Description");
		MENU_TITLE_BRD_MID();
		MENU_ENTRY('0', "50000 , 8", "");
		MENU_ENTRY('t', "50000, 20", "");
		MENU_ENTRY('1', "48000, 16", "");
		MENU_ENTRY('2', "48000, 24", "");
		MENU_ENTRY('3', "48000, 32", "");
		MENU_ENTRY('4', "44100, 16", "");
		MENU_ENTRY('5', "44100, 24", "");
		MENU_ENTRY('6', "44100, 32", "");
		MENU_ENTRY('7', "96000, 16", "");
		MENU_ENTRY('8', "96000, 24", "");
		MENU_ENTRY('9', "96000, 32", "");
		MENU_ENTRY('i', "set i2s format (default)", "");
		MENU_ENTRY('l', "set left justified format", "");
		MENU_ENTRY('=', "volume level ", "");
		MENU_ENTRY('+', "volume up ", "");
		MENU_ENTRY('-', "volume down ", "");
		MENU_ENTRY('m', "mute ", "");
		MENU_ENTRY('u', "unmute", "");
		MENU_ENTRY('r', "reset", "");
		MENU_TITLE_BRD_DN();
		return;
	case '0':
		max98091_setup(50000, 8);
		break;
	case 't':
		max98091_setup(50000, 20);
		break;
	case '1':
		max98091_setup(48000, 16);
		break;
	case '2':
		max98091_setup(48000, 24);
		break;
	case '3':
		max98091_setup(48000, 32);
		break;
	case '4':
		max98091_setup(44100, 16);
		break;
	case '5':
		max98091_setup(44100, 24);
		break;
	case '6':
		max98091_setup(44100, 32);
		break;
	case '7':
		max98091_setup(96000, 16);
		break;
	case '8':
		max98091_setup(96000, 24);
		break;
	case '9':
		max98091_setup(96000, 32);
		break;
	case '+':
		max98091_volup();
		break;
	case '-':
		max98091_voldown();
		break;
	case 'm':
		max98091_volmute();
		break;
	case 'u':
		max98091_volunmute();
		break;
	case 'r':
		i2c_master_enable(0);
		break;
	case ASCII_BACKSPACE:
		MENU_BCK();
		break;
	}
	MENU_END();
}

MENU_CREATE(wifi2i2s_eval_menu)
{
	wlan_sta_mode_set(WLAN_STATION_MODE_STANDALONE);

	switch (zchar) {
	case GRAVE_ACCENT:
		MENU_TITLE_BRD_UP();
		MENU_TITLE("NO", "Command", "Description");
		MENU_TITLE_BRD_MID();
		MENU_ENTRY('1', "scan", "scan for APs");
		MENU_ENTRY('2', "connect", "connect to an AP");
		MENU_ENTRY('3', "disconnect", "disconnect from the connected AP");
		MENU_ENTRY('4', "ping", "use ping utility to verify communication");
		MENU_ENTRY('5', "ipconfig", "print the network configuration");
		MENU_ENTRY('6', "iperf", "run performance measurement over TCP/IP");
#if CONFIG_EVAL_RATE_SELECT_EN
		MENU_ENTRY('9', "rate select", "specify the PHY rate");
#endif
		MENU_ENTRY('m', "max98091 menu", "");
		MENU_TITLE_BRD_DN();
		break;
	case '1':
		MENU_SET(wlan_ui_scan_main);
		MENU_GET('`');
		break;
	case '2':
		MENU_SET(wlan_ui_connect_scan_list);
		MENU_GET('`');
		break;
	case '3':
		wlan_disconnect_cmd_t cmd = { .reason_code =
			                              WLAN_REASON_DEAUTH_LEAVING };
		wlan_disconnect(&cmd, NULL);
		break;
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
#if CONFIG_EVAL_RATE_SELECT_EN
	case '9':
		MENU_SET(rate_adapt_rate_set);
		MENU_GET('`');
		break;
#endif
	case 'm':
		MENU_SET(max98091_menu);
		MENU_GET('`');
		break;
	default:
		break;
	}

	MENU_END();
}

void app_eval_init()
{
	/* todo ability to use AP-mode menu also */
	main_menu = wifi2i2s_eval_menu;
}
