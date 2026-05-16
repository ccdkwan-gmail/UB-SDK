#include "app_main.h"
#include "app_intr.h"
#include "app_menu.h"

#include "wifi2i2s.h"

#include "ub_sdk/debug/dbglvl.h"
#define DBGLOG_LEVEL CONFIG_DBGLVL_APP
#define BLOCK        "USR_APP"
#include "ub_sdk/debug/dbglog.h"

#include "ub_sdk/ub_wlan.h"
#include "ub_sdk/ub_network.h"
#include "ub_sdk/eval.h"

#include "ub_sdk/platform/cpu_isr.h"

#include "ub_sdk/self_config/self_config_structs.h"

self_config_t self_configuration = {
	.self_addr = CONFIG_SELF_ADDR,
};

#if CUSTOM_OTP_BOARD_SETTINGS
board_settings_t *board = &CONFIG_SELF_BOARD;
#endif

#ifdef WIFI2I2S_PATTERN_TEST

void __attribute__((used)) user_app_init()
{
	debug_init(CONFIG_UART_BAUD_RATE);
	DBGLOG_INFO("WIFI2IS APP RUNNING!\n");
	app_init_intr();
	cpu_enable_global_intr();
}

#else

void __attribute__((used)) user_app_init()
{
	debug_init(CONFIG_UART_BAUD_RATE);

	DBGLOG_FORCE("WIFI2IS APP RUNNING!\n");

	/* initialize interrupts */
	app_init_intr();

	wlan_if_t *wlan_if = wlan_sta_init();
	network_tcp_ip_init(wlan_if);

	wifi2i2s_init();
	// TODO: add wifi2i2s_deinit(); on disconnect later

	/* init menu */
	eval_init();

	cpu_enable_global_intr();
}

#endif /* WIFI2I2S_PATTERN_TEST */
