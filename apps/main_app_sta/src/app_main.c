#include "app/app.h"

#include "ub_sdk/config/active_config.h"

#include "ub_sdk/platform/cpu_isr.h"

#include "ub_sdk/ub_wlan.h"
#include "ub_sdk/ub_network.h"

#include "ub_sdk/wlan/wlan_defs.h"
#include "ub_sdk/network_defs.h"

#include "ub_sdk/menu.h"
#include "ub_sdk/eval.h"
#include "ub_sdk/ub_wlan.h"
#include "ub_sdk/ub_timer.h"

#include "ub_sdk/debug/dbglvl.h"
#define DBGLOG_LEVEL CONFIG_DBGLVL_APP
#define BLOCK        "APP"
#include "ub_sdk/debug/dbglog.h"

#if CONFIG_PROVISION_EN
#include "ub_sdk/provisioning.h"
#include "ub_sdk/sta_provisioning.h"
#endif

#if CONFIG_BRIDGE_EN
#include "ub_sdk/ub_bridge.h"
#include "ub_sdk/ub_wiznet.h"
#endif

#include "ub_sdk/wu_status.h"

#include "ub_sdk/ub_device.h"
#include "ub_sdk/flash.h"

#include "ub_sdk/self_config/self_config_structs.h"

#include "ub_sdk/ub_mac.h"

#include "ub_sdk/ub_pub_subs/ub_pub_subs.h"

#include "ub_sdk/default_timer.h"

#if CONFIG_XIP_EN
#include "ub_sdk/flash.h"
#endif

self_config_t self_configuration = {
	.self_addr = CONFIG_SELF_ADDR,
};

#if CUSTOM_OTP_BOARD_SETTINGS
board_settings_t *board = &CONFIG_SELF_BOARD;
#endif

#if CONFIG_PROVISION_EN
#define RECONNECT_ATTEMPTS (3)

static ub_timer_t     *_recnct_timer = UB_TIMER_INVALID;
static wlan_cnct_cmd_t _cnct         = { 0 };
static uint8_t         _attempts     = 0;

void _recnct(ub_timer_t *timer, void *arg)
{
	DBGLOG_TRACE();

	DBGLOG_WARNING("reconnecting (%d/%d)...\n", _attempts, RECONNECT_ATTEMPTS);

	ub_timer_free(_recnct_timer);
	UB_TIMER_INVALIDATE(_recnct_timer);
	wlan_reconnect();
}

static void sta_got_ip_cb(void *me, void *arg)
{
#if CONFIG_NETWORK_EN
	network_ipconfig();
#endif /* CONFIG_NETWORK_EN */
}

static void _cnct_cb(ub_err_t ret, result_t result_code, uint8_t *ssid,
                     uint8_t ssid_len, uint8_t *bssid)
{
	static uint8_t sta_got_ip_cb_rgstrd = false;

	DBGLOG_TRACE();

	++_attempts;

	DEFAULT_TIMER_PARAMS(t_recnct, 0, 0, DEFAULT_TIMER_RES_TIME_UNIT, _recnct,
	                     timerAO_get(), NULL, false);

	if ((UB_ERR_OK != ret || (MLME_RESULT_SUCCESS != result_code))) {
		if (_attempts <= RECONNECT_ATTEMPTS) {
			t_recnct_timer_params.value = 5000;
			_recnct_timer = default_timer_alloc(&t_recnct_timer_params,
			                                    &t_recnct_fired_params);
		} else {
			t_recnct_timer_params.value = 60000;
			_recnct_timer = default_timer_alloc(&t_recnct_timer_params,
			                                    &t_recnct_fired_params);
			_attempts     = 0;
		}
		ub_timer_start(_recnct_timer);
	} else {
		if (!sta_got_ip_cb_rgstrd) {
			user_pub_subs_register(UB_TOPIC_GOT_IP, NULL, sta_got_ip_cb);
			sta_got_ip_cb_rgstrd = true;
		}
	}

	UTILS_UNUSED_ARG(ssid);
	UTILS_UNUSED_ARG(ssid_len);
	UTILS_UNUSED_ARG(bssid);
}

void provisioning_set_custom_connect_cmd(wlan_cnct_cmd_t connect_cmd)
{
	wu_flash_set_station_mode(connect_cmd.oper_mode);
}

#endif /* CONFIG_PROVISION_EN */

void __attribute__((used)) user_app_init()
{
	debug_init(CONFIG_UART_BAUD_RATE);

	DBGLOG_FORCE("Running slot %d\n", flash_get_active_app());

#if CONFIG_PROVISION_EN
	DBGLOG_DEBUG("provisoning init\n");
	sta_provisioning_ctrl_intr_init();
	provisioning_init();
	if (provisioning_is_soc_provisioned()) {
		DBGLOG_INFO("SoC is provisioned.\n");
	}
#endif

	wu_flash_read_status();

#if CONFIG_POWER_STATES_EN

	if (device_wu_state == DEVICE_STATE_SLEEP1) {
		wu_flash_set_station_mode(WLAN_STATION_MODE_STANDALONE);
	}
#endif

#if CONFIG_UART_CMD_EN
	eval_init();
#endif

#if CONFIG_PROVISION_EN
	/**
	 * Coming from SLEEP2, SoC in station mode that supports provisioning
	 * must read the saved command and execute it in the right time. A
	 * station-only for instance can initiate wlan_connect directly while a
	 * station-bridge must wait until it updates the MAC address from the
	 * host computer over Ethernet. A callback and argument can be assigned
	 * in the latter for that purpose.
	 */
#if CONFIG_POWER_STATES_EN

	if (device_wu_state == DEVICE_STATE_SLEEP2 ||
	    device_wu_state == DEVICE_STATE_SLEEP1) {
		/* station mode */
		if (wu_get_oper_mode() == WLAN_ROLE_STATION &&
		    provisioning_is_soc_provisioned()) {
			DBGLOG_DEBUG("station was provisioned\n");
			if (wu_get_sta_oper_mode() == WLAN_STATION_MODE_STANDALONE) {
#if CONFIG_NETWORK_EN
				/* construct and initialize MAC layer */
				wlan_if_t *wlan_if = wlan_sta_init();

				network_tcp_ip_init(wlan_if);

				if (provisioning_get_command_id() == PROV_CMD_WLAN_CONNECT) {
					DBGLOG_INFO("Prov: connecting\n");
					provisioning_get_connect_cmd(&_cnct);
					wlan_connect(&_cnct, _cnct_cb);
				} else {
					DBGLOG_INFO("Prov no connect\n");
				}
#endif
			}
			/* bridge mode */
			else if (wu_get_sta_oper_mode() == WLAN_STATION_MODE_BRIDGE) {
#if CONFIG_BRIDGE_EN && CONFIG_WIZNET_EN

				/* construct and initialize MAC layer */
				wlan_if_t *wlan_if = wlan_sta_init();

				wiznet_init(wlan_if);

				if (provisioning_get_command_id() == PROV_CMD_WLAN_CONNECT) {
					provisioning_get_connect_cmd(&_cnct);
					bridge_set_wlan_connect_cb((void *)wlan_connect, &_cnct,
					                           NULL);
				}

				DBGLOG_FORCE(
					"Connect the Ethernet cable and switch off/on the "
					"Ethernet\n"
					"interface on the PC.\n");
#endif
			}
		} else {
			DBGLOG_DEBUG("oper_mode = %d, provisioned = %d\n",
			             wu_get_oper_mode(),
			             provisioning_is_soc_provisioned());
		}
	}
#endif /* CONFIG_POWER_STATES_EN */
#endif /* CONFIG_PROVISION_EN */

	cpu_enable_global_intr();
}
