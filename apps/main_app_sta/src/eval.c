#include "ub_sdk/eval.h"

#include "ub_sdk/bsp.h"

#include "ub_sdk/debug/dbglvl.h"
#define BLOCK "EVAL"
#include "ub_sdk/debug/dbglog.h"

#include "ub_sdk/ub_wlan.h"
#include "ub_sdk/ub_network.h"

#include "ub_sdk/wu_status.h"

#include "ub_sdk/sub_app.h"

/* ui menus */
#include "ub_sdk/ui_wlan.h"
#include "ub_sdk/ui_network.h"
#if CONFIG_OTA_EN
#include "ub_sdk/ui_ota.h"
#endif /* CONFIG_OTA_EN */
#include "ub_sdk/ui_power.h"
#include "ub_sdk/ui_rate_adapt.h"

#if CONFIG_FLASH_ENCRYPTION_SUPPORT_EN
#include "ub_sdk/ui_encrypt.h"
#endif /* CONFIG_FLASH_ENCRYPTION_SUPPORT_EN */

#include "ub_sdk/ub_dpp.h"
#include "ub_sdk/menu.h"

#include "ub_sdk/ub_device.h"

#if CONFIG_PROVISION_EN
#include "ub_sdk/provisioning.h"
#endif

#if CONFIG_TB_EN
#include "tb.h"
#endif

#include "ub_sdk/rmem.h"

#if CONFIG_BRIDGE_EN && CONFIG_WIZNET_EN
#include "ub_sdk/ub_bridge.h"
#include "ub_sdk/ub_wiznet.h"
#endif

/**
 * @brief     menu used for sta eval
 *
 * @param opt menu option chosen
 */
MENU_CREATE(main_eval_menu)
{
	switch (zchar) {
	case GRAVE_ACCENT:
		MENU_TITLE_BRD_UP();
		MENU_TITLE("NO", "Command", "Description");
		MENU_TITLE_BRD_MID();
		MENU_ENTRY('1', "Wi-Fi Station Mode", "");
#if CONFIG_BRIDGE_EN && CONFIG_WIZNET_EN
		MENU_ENTRY('2', "Wi-Fi Ethernet Mode", "");
#endif /* CONFIG_BRIDGE_EN && CONFIG_WIZNET_EN */
		MENU_TITLE_BRD_DN();
		break;
	case '1':
		main_menu = sta_eval_menu;
		MENU_SET(sta_eval_menu);
		MENU_GET('`');
		break;
	case '2': {
#if CONFIG_BRIDGE_EN && CONFIG_WIZNET_EN
		DBGLOG_FORCE(
			"\nBefore connecting to the AP, connect the Ethernet cable "
			"and\n"
			"switch off/on the Ethernet interface on the PC.\n");
		main_menu = brg_eval_menu;
		MENU_SET(brg_eval_menu);
		MENU_GET('`');
#endif /* CONFIG_BRIDGE_EN && CONFIG_WIZNET_EN */
	} break;
	default:
		break;
	}

	MENU_END();
}

void app_eval_init()
{
	main_menu = main_eval_menu;

#if CONFIG_POWER_STATES_EN

	/* display main menu at cold start */
	if (DEVICE_STATE_SLEEP1 == device_wu_state) {
		main_menu = main_eval_menu;
	}

#if CONFIG_PROVISION_EN

	/* display main menu at cold start */
	if (DEVICE_STATE_SLEEP1 != device_wu_state) {
		if (provisioning_is_soc_provisioned()) {
			main_menu = sta_eval_menu;
#if CONFIG_BRIDGE_EN && CONFIG_WIZNET_EN
			/* multiple cases on sleep 2 */
			if (DEVICE_STATE_SLEEP2 == device_wu_state) {
				uint8_t om  = wu_get_oper_mode();
				uint8_t oms = wu_get_sta_oper_mode();
				uint8_t sta = om == WLAN_ROLE_STATION || om == 0xFF;

				uint8_t brg = sta && oms == WLAN_STATION_MODE_BRIDGE;
				/* point to bridge menu */
				if (brg) {
					main_menu = brg_eval_menu;
				}
			}
#endif
		}
	}
#endif /* CONFIG_PROVISION_EN */
#endif /* CONFIG_POWER_STATES_EN */
}
