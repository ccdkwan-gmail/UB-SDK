#include "ub_sdk/ui_power.h"
#include "ub_sdk/config/active_config.h"

#if CONFIG_UART_CMD_EN

#include "ub_sdk/sub_app.h"

#include "ub_sdk/debug/dbglog.h"
#include "ub_sdk/menu.h"

#include "ub_sdk/ub_wlan.h"
#include "ub_sdk/ub_device.h"

#include "ub_sdk/ub_pm.h"

#include "ub_sdk/uart.h"

#if CONFIG_PS_EN
#include "ub_sdk/ub_ps.h"

#if CONFIG_POWER_DTIM

#include "ub_sdk/rmem.h"

MENU_CREATE(power_dtim)
{
#if CONFIG_EVAL_ASSOC_EN
	if (!wlan_is_associated()) {
		DBGLOG_FORCE("STA is not associated!\n");
		MENU_SET(main_menu);
		MENU_GET('`');
		return;
	}
#endif /* CONFIG_EVAL_ASSOC_EN */

	switch (zchar) {
	case GRAVE_ACCENT:
		MENU_TITLE_BRD_UP();
		MENU_TITLE("NO", "Command", "Description");
		MENU_TITLE_BRD_MID();
		MENU_ENTRY('1', "DTIM 1", "");
		MENU_ENTRY('2', "DTIM 3", "");
		MENU_ENTRY('3', "DTIM 10", "");
		MENU_TITLE_BRD_DN();
		return;

	case '1':
		DBGLOG_FORCE("\n");
		DBGLOG_FORCE("DTIM 1\n");
		ps_set_dtim(1);
		break;
	case '2':
		DBGLOG_FORCE("\n");
		DBGLOG_FORCE("DTIM 3\n");
		ps_set_dtim(3);
		break;
	case '3':
		DBGLOG_FORCE("\n");
		DBGLOG_FORCE("DTIM 10\n");
		ps_set_dtim(10);
		break;
	case ASCII_BACKSPACE:
		MENU_BCK();
		return;
	default:
		ps_set_dtim(3);
		break;
	}

	load_mini_app();

	ps_set_sleep_time(ps_theoretical_sleep_time());

	ps_set_sleep_state(DEVICE_STATE_SLEEP3);

	ps_select_scheme();

	MENU_END();
}
#endif /*  CONFIG_POWER_DTIM */

#endif /* CONFIG_PS_EN */

#if CONFIG_POWER_STATES_EN

static uint32_t power_sleep_time = 3000; /* in ms */

MENU_CREATE(power_states)
{
	uint32_t sleep_time_us = power_sleep_time * 1000;

	switch (zchar) {
	case GRAVE_ACCENT:
		MENU_TITLE_BRD_UP();
		MENU_TITLE("NO", "Command", "Description");
		MENU_TITLE_BRD_MID();
		MENU_ENTRY('t', "Sleep Time in ms (Default 3 seconds)", "");
		MENU_ENTRY('1', "SLEEP 1", "");
		MENU_ENTRY('2', "SLEEP 2", "");
		MENU_ENTRY('3', "SLEEP 3", "");
		MENU_ENTRY('4', "SLEEP 4", "");
		MENU_TITLE_BRD_DN();
		return;
	case 't':
		DBGLOG_FORCE("\n");
		DBGLOG_FORCE("Enter time in ms: ");
		power_sleep_time = console_get_int();
		if (power_sleep_time < 1) {
			power_sleep_time = 1;
		}
		DBGLOG_FORCE("\n");
		break;
	case '1':
		DBGLOG_FORCE("\n");
		DBGLOG_FORCE("Shutdown\n");
		pm_sleep(DEVICE_STATE_SLEEP1, sleep_time_us);
		break;
	case '2':
		DBGLOG_FORCE("\n");
		pm_sleep(DEVICE_STATE_SLEEP2, sleep_time_us);
		break;
	case '3':
		DBGLOG_FORCE("\n");

#if CONFIG_EVAL_ASSOC_EN && CONFIG_PS_EN
		if (wlan_is_associated()) {
#if CONFIG_POWER_DTIM && CONFIG_PS_EN
			ps_set_sleep_state(DEVICE_STATE_SLEEP3);
			ps_set_sleep_time(sleep_time_us);
#endif /* CONFIG_POWER_DTIM && CONFIG_PS_EN */
			if (send_null_frame_pm_bit(1) != NULL) {
				pm_sleep(DEVICE_STATE_SLEEP3, sleep_time_us);
			} else {
				DBGLOG_FORCE("Failed to enter sleep3\n");
			}
		} else
#endif /* CONFIG_EVAL_ASSOC_EN && CONFIG_PS_EN */
		{
			pm_sleep(DEVICE_STATE_SLEEP3, sleep_time_us);
		}
		break;
	case '4':
		DBGLOG_FORCE("\n");
#if CONFIG_EVAL_ASSOC_EN && CONFIG_PS_EN
		if (wlan_is_associated()) {
#if CONFIG_POWER_DTIM && CONFIG_PS_EN
			ps_set_sleep_state(DEVICE_STATE_SLEEP4);
			ps_set_sleep_time(sleep_time_us);
#endif /* CONFIG_POWER_DTIM && CONFIG_PS_EN */
			if (send_null_frame_pm_bit(1) != NULL) {
				pm_sleep(DEVICE_STATE_SLEEP4, sleep_time_us);
			} else {
				DBGLOG_FORCE("Failed to enter sleep4\n");
			}
		} else
#endif /* CONFIG_EVAL_ASSOC_EN && CONFIG_PS_EN */
		{
			pm_sleep(DEVICE_STATE_SLEEP4, sleep_time_us);
		}
		return;
	case ASCII_BACKSPACE:
		MENU_BCK();
		break;
	default:
		break;
	}
	MENU_END();
}

#endif /* CONFIG_POWER_STATES_EN */

#endif /* CONFIG_UART_CMD_EN */
