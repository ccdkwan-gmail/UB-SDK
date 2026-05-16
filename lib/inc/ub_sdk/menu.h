/**
 * @file menu.h
 * @author Zakaria (zabuailah@ubilite.com)
 * @brief
 * @version 0.2
 * @date 2021-04-29
 *
 * @copyright Copyright (c) 2022
 *
 * MENU_CREATE(test_block)
 * {
 * 	switch (zchar) {
 * 	case GRAVE_ACCENT:
 * 		MENU_TITLE_BRD_UP();
 * 		MENU_TITLE("NO", "Command", "Description");
 * 		MENU_TITLE_BRD_MID();
 * 		MENU_ENTRY('1', "short", "details ...");
 * 		MENU_TITLE_BRD_DN();
 * 		return;
 * 	case ASCII_BACKSPACE:
 * 		MENU_BCK();
 * 		break;
 * 	default:
 * 		break;
 * 	}
 *  MENU_END();
 * }
 *
 */

#ifndef MENU_H
#define MENU_H

#include "ub_sdk/platform/common.h"
#include "ub_sdk/ascii.h"
#include "ub_sdk/menu_stack.h"

#define MENU_COMPACT           (1)
#define MENU_APP_LABEL_MAX_LEN (20)

typedef void menu_ret_t;
typedef menu_ret_t (*menu_t)(char);

extern void (*uart_cmd_handler)(char z);
extern void  *menu_retp;
extern size_t menu_retlen;
extern menu_t prev_menu;
extern menu_t uart_cmd_handler;
extern menu_t main_menu;

#define MENU_PUSH(F_)                 \
	do {                              \
		menu_stack_push((void *)&F_); \
	} while (0)

#define MENU_CREATE(_NAME_) \
	void _NAME_(char zchar) \
	{                       \
		MENU_PUSH(_NAME_);

#define MENU_END() }

#define MENU_SET_PUSH(menu, cur_menu) \
	({                                \
		MENU_PUSH(_NAME_);            \
		uart_cmd_handler = menu;      \
	})

#define MENU_SET(menu) (uart_cmd_handler = menu)

#define MENU_GET(opt) ((*uart_cmd_handler)(opt))

#define MENU_SET_GET(menu) \
	MENU_SET(menu);        \
	MENU_GET('`');

#define MENU_BCK()                               \
	do {                                         \
		menu_t _CUR_ = (menu_t)menu_stack_pop(); \
		menu_t _BCK_ = (menu_t)menu_stack_pop(); \
		if (_BCK_) {                             \
			MENU_SET(_BCK_);                     \
			MENU_GET('`');                       \
		}                                        \
	} while (0)

#define MENU_ENTER(menu, callback, retp, retlen) \
	({                                           \
		prev_menu = callback;                    \
		MENU_SET(menu);                          \
		menu_retp   = retp;                      \
		menu_retlen = retlen;                    \
	})

#define MENU_EXIT()      \
	MENU_SET(prev_menu); \
	MENU_GET('`');

#define MENU_ENTRY_(_n_, _s_, _d_, _f_) \
	if (zchar == '`') {                 \
		MENU_ENTRY(_n_, _s_, _d_);      \
	}                                   \
	if (zchar == _n_) {                 \
		_f_;                            \
	}

#define MENU_ENTRY_INC_(_n_, _s_, _d_, _f_)        \
	if (zchar == '`') {                            \
		MENU_ENTRY(UTILS_INT2CHAR(_n_), _s_, _d_); \
	}                                              \
	if (zchar == UTILS_INT2CHAR(_n_)) {            \
		_f_;                                       \
	}                                              \
	_n_++;

#define MENU_TITLE_BRD_UP_() \
	if (zchar == '`') {      \
		MENU_TITLE_BRD_UP(); \
	}

#define MENU_TITLE_(a, b, c) \
	if (zchar == '`') {      \
		MENU_TITLE(a, b, c); \
	}

#define MENU_TITLE_BRD_MID_() \
	if (zchar == '`') {       \
		MENU_TITLE_BRD_MID(); \
	}

#define MENU_TITLE_BRD_DN_() \
	if (zchar == '`') {      \
		MENU_TITLE_BRD_DN(); \
	}

#define MENU_BCK_ENTRY_()           \
	if (zchar == ASCII_BACKSPACE) { \
		MENU_BCK();                 \
	}

#if MENU_COMPACT

#define MENU_TITLE_BRD_UP()                          \
	{                                                \
		DBGLOG_FORCE("\n");                          \
		DBGLOG_FORCE("=========================\n"); \
	}
#define MENU_TITLE_BRD_MID() DBGLOG_FORCE("-------------------------\n")
#define MENU_TITLE_BRD_DN()  DBGLOG_FORCE("-------------------------\n")

#define MENU_TITLE_FMT "[%2s] %-20s\n"
#define MENU_ENTRY_FMT "[ %c] %-20s\n"

#define MENU_TITLE(_n_, _s_, _d_) DBGLOG_FORCE(MENU_TITLE_FMT, _n_, _s_)
#define MENU_ENTRY(_n_, _s_, _d_) DBGLOG_FORCE(MENU_ENTRY_FMT, _n_, _s_)

#else

#define MENU_TITLE_BRD_UP()                                                   \
	DBGLOG_FORCE("\n");                                                       \
	DBGLOG_FORCE(                                                             \
		"===================================================================" \
		"=============\n")
#define MENU_TITLE_BRD_MID()                                                  \
	DBGLOG_FORCE(                                                             \
		"-------------------------------------------------------------------" \
		"-------------\n")
#define MENU_TITLE_BRD_DN()                                                   \
	DBGLOG_FORCE(                                                             \
		"-------------------------------------------------------------------" \
		"-------------\n")

#define MENU_TITLE_FMT "[%2s] %-20s  %-52s\n"
#define MENU_ENTRY_FMT "[ %c] %-20s  %-52s\n"

#define MENU_TITLE(_n_, _s_, _d_) DBGLOG_FORCE(MENU_TITLE_FMT, _n_, _s_, _d_)
#define MENU_ENTRY(_n_, _s_, _d_) DBGLOG_FORCE(MENU_ENTRY_FMT, _n_, _s_, _d_)

#endif

#endif /* MENU_H */
