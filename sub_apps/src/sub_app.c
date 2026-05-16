#include "ub_sdk/sub_app.h"
#include "ub_sdk/flash.h"
#include "ub_sdk/uart.h"

#include "ub_sdk/debug/dbglog.h"

#include "ub_sdk/ub_device.h"
#include "ub_sdk/utils/utils.h"

#include <stdint.h>
#include <stdlib.h>

/**
 * @brief Application Menu Context
 *
 */
static struct {
	char   app_char;
	menu_t app_menu;
	char   app_menu_label[MENU_APP_LABEL_MAX_LEN];
} app_menu_ctx_sing = { 0 };

char ui_menu_app_char_get()
{
	return app_menu_ctx_sing.app_char;
}

menu_t ui_menu_app_menu_get()
{
	return app_menu_ctx_sing.app_menu;
}

char *const ui_menu_app_menu_label_get()
{
	return app_menu_ctx_sing.app_menu_label;
}

void eval_app_register(char menu_char, menu_t menu, char *label)
{
	app_menu_ctx_sing.app_char = menu_char;
	app_menu_ctx_sing.app_menu = menu;
	strncpy(app_menu_ctx_sing.app_menu_label, label, MENU_APP_LABEL_MAX_LEN);
}

void ipv4_from_uart_menu(char z)
{
	static char    octet[4]            = { '\0' };
	static int     l_oct               = 0;
	static int     l_dig               = 0;
	static uint8_t ipv4_from_uart_g[4] = { 0, 0, 0, 0 };

#define DEDUCE_OCTET()                                    \
	ipv4_from_uart_g[l_oct] = utils_atoi(octet);          \
	memset(octet, 0, sizeof(octet));                      \
	l_oct++;                                              \
	l_dig = 0;                                            \
	if (l_oct == 4) {                                     \
		l_oct = 0;                                        \
		memcpy(menu_retp, ipv4_from_uart_g, menu_retlen); \
		MENU_EXIT();                                      \
	}

	if (utils_ascii_isdigit(z)) {
		octet[l_dig] = z;
		l_dig++;
		if (l_dig == 3) {
			DEDUCE_OCTET();
		}
		return;
	} else if ((z == '\n' || z == '\r' || z == '.') && l_dig != 0) {
		DEDUCE_OCTET();
		return;
	} else {
		/* ignore input */
		return;
	}
}

void uint_from_uart_menu(char z)
{
	static char     uint_str[20] = { '\0' };
	static uint32_t uint_val     = 0;
	static uint8_t  l_dig        = 0;

	if (utils_ascii_isdigit(z)) {
		if (l_dig > 10) {
			/* max of uint32_t is 10 digits */
			return;
		}
		uint_str[l_dig] = z;
		l_dig++;
		return;
	} else if ((z == '\n' || z == '\r') && l_dig != 0) {
		uint_val = utils_atoi(uint_str);
		memcpy(menu_retp, &uint_val, menu_retlen);

		/* reset output variables */
		memset(uint_str, '\0', sizeof(uint_str));
		l_dig = 0;

		MENU_EXIT();
		return;
	} else {
		/* ignore input */
		return;
	}
}

void uint64_from_uart_menu(char z)
{
	static char     uint_str[24] = { '\0' };
	static uint64_t uint_val     = 0;
	static uint8_t  l_dig        = 0;

	if (utils_ascii_isdigit(z)) {
		if (l_dig > 20) {
			/* max of uint64_t is 20 digits */
			return;
		}
		uint_str[l_dig] = z;
		l_dig++;
		return;
	} else if ((z == '\n' || z == '\r') && l_dig != 0) {
		uint_val = utils_atoi64(uint_str);
		memcpy(menu_retp, &uint_val, menu_retlen);

		/* reset output variables */
		memset(uint_str, '\0', sizeof(uint_str));
		l_dig = 0;

		MENU_EXIT();
		return;
	} else {
		/* ignore input */
		return;
	}
}

static uint8_t is_num(char *str)
{
	int i = 0;
	for (i = 0; i < strlen(str); i++) {
		if (str[i] < '0' || str[i] > '9') {
			return 0;
		}
	}
	return 1;
}
