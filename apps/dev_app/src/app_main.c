#include "ub_sdk/platform/common.h"
#include "ub_sdk/self_config/self_config_structs.h"
#include "ub_sdk/debug/ub_printf.h"
#include "ub_sdk/platform/cpu_isr.h"

#if CUSTOM_OTP_BOARD_SETTINGS
board_settings_t *board = &CONFIG_SELF_BOARD;
#endif

void __attribute__((used)) user_app_init()
{
	debug_init(CONFIG_UART_BAUD_RATE);

	cpu_enable_global_intr();
}
