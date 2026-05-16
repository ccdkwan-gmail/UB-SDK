#include "ub_sdk/ui_rate_adapt.h"
#include "ub_sdk/config/active_config.h"

#if CONFIG_EVAL_RATE_ADAPT_EN && CONFIG_UART_CMD_EN

#include "ub_sdk/ub_rate_adapt.h"


#include "ub_sdk/debug/dbglog.h"

#include "ub_sdk/menu.h"

MENU_CREATE(rate_adapt_rate_set)
{
	rate_idx_t rate = rate_get_cur_rate();

	switch (zchar) {
	case GRAVE_ACCENT:
		MENU_TITLE_BRD_UP();
		MENU_TITLE("NO", "Command", "Description");
		MENU_TITLE_BRD_MID();
		MENU_ENTRY('@', "automatic", "");
		MENU_ENTRY('a', " 1 Mbps", "");
		MENU_ENTRY('b', " 2 Mbps", "");
		MENU_ENTRY('c', " 5 Mbps", "");
		MENU_ENTRY('d', " 11 Mbps", "");
		MENU_ENTRY('0', " 6 Mbps", "");
		MENU_ENTRY('1', " 9 Mbps", "");
		MENU_ENTRY('2', "12 Mbps", "");
		MENU_ENTRY('3', "18 Mbps", "");
		MENU_ENTRY('4', "24 Mbps", "");
		MENU_ENTRY('5', "36 Mbps", "");
		MENU_ENTRY('6', "48 Mbps", "");
		MENU_ENTRY('7', "54 Mbps", "");
#if CONFIG_EVAL_HT_EN
		MENU_ENTRY('e', "MCS 0", "");
		MENU_ENTRY('f', "MCS 1", "");
		MENU_ENTRY('g', "MCS 2", "");
		MENU_ENTRY('h', "MCS 3", "");
		MENU_ENTRY('i', "MCS 4", "");
		MENU_ENTRY('j', "MCS 5", "");
		MENU_ENTRY('k', "MCS 6", "");
		MENU_ENTRY('l', "MCS 7", "");
		MENU_ENTRY('m', "MCS 0 SGI", "");
		MENU_ENTRY('n', "MCS 1 SGI", "");
		MENU_ENTRY('o', "MCS 2 SGI", "");
		MENU_ENTRY('p', "MCS 3 SGI", "");
		MENU_ENTRY('q', "MCS 4 SGI", "");
		MENU_ENTRY('r', "MCS 5 SGI", "");
		MENU_ENTRY('s', "MCS 6 SGI", "");
		MENU_ENTRY('t', "MCS 7 SGI", "");
		MENU_ENTRY('u', "EN/DIS AGG", "");
#endif /* CONFIG_EVAL_HT_EN */
		MENU_TITLE_BRD_DN();
		return;
	case '@':
		rate_set_rate_adapt_en(RATE_ADAPT_ENABLED);
		rate_enable_max_hw_retransmission(false);
		break;
	default:
		switch (zchar) {
		case 'a':
			rate = RATE_1_IDX;
			break;
		case 'b':
			rate = RATE_2_IDX;
			break;
		case 'c':
			rate = RATE_5_IDX;
			break;
		case 'd':
			rate = RATE_11_IDX;
			break;
		case '0':
			rate = RATE_6_IDX;
			break;
		case '1':
			rate = RATE_9_IDX;
			break;
		case '2':
			rate = RATE_12_IDX;
			break;
		case '3':
			rate = RATE_18_IDX;
			break;
		case '4':
			rate = RATE_24_IDX;
			break;
		case '5':
			rate = RATE_36_IDX;
			break;
		case '6':
			rate = RATE_48_IDX;
			break;
		case '7':
			rate = RATE_54_IDX;
			break;
#if CONFIG_EVAL_HT_EN
		case 'e':
			rate = RATE_HT_MCS0_IDX;
			break;
		case 'f':
			rate = RATE_HT_MCS1_IDX;
			break;
		case 'g':
			rate = RATE_HT_MCS2_IDX;
			break;
		case 'h':
			rate = RATE_HT_MCS3_IDX;
			break;
		case 'i':
			rate = RATE_HT_MCS4_IDX;
			break;
		case 'j':
			rate = RATE_HT_MCS5_IDX;
			break;
		case 'k':
			rate = RATE_HT_MCS6_IDX;
			break;
		case 'l':
			rate = RATE_HT_MCS7_IDX;
			break;
		case 'm':
			rate = RATE_HT_MCS0_SGI_IDX;
			break;
		case 'n':
			rate = RATE_HT_MCS1_SGI_IDX;
			break;
		case 'o':
			rate = RATE_HT_MCS2_SGI_IDX;
			break;
		case 'p':
			rate = RATE_HT_MCS3_SGI_IDX;
			break;
		case 'q':
			rate = RATE_HT_MCS4_SGI_IDX;
			break;
		case 'r':
			rate = RATE_HT_MCS5_SGI_IDX;
			break;
		case 's':
			rate = RATE_HT_MCS6_SGI_IDX;
			break;
		case 't':
			rate = RATE_HT_MCS7_SGI_IDX;
			break;
		case 'u':
			if (rate <= RATE_HT_MCS7_SGI_IDX && rate >= RATE_HT_MCS0_IDX) {
				rate += (RATE_HT_MCS7_SGI_AGG_IDX - RATE_HT_MCS7_SGI_IDX);
			} else {
				if (rate <= RATE_HT_MCS7_SGI_AGG_IDX &&
				    rate >= RATE_HT_MCS0_AGG_IDX) {
					rate -= (RATE_HT_MCS7_SGI_AGG_IDX - RATE_HT_MCS7_SGI_IDX);
				} else {
					DBGLOG_FORCE("Not 11n rate\n");
				}
			}

			break;
#endif /* CONFIG_EVAL_HT_EN */
		default:
			rate = RATE_6_IDX;
			break;
		}
		rate_set_rate_adapt_en(RATE_ADAPT_DISABLED);
		rate_enable_max_hw_retransmission(true);
		rate_set(rate_idx_to_mode(rate), rate);
		DBGLOG_FORCE("NEW - m:%s r(%d):%s\n", MODE_STRING(rate_get_phy_mode()),
		             rate_get_cur_rate(), RATE_STRING(rate_get_cur_rate()));
	}

	MENU_BCK();
	MENU_END();
}

#endif /* CONFIG_EVAL_RATE_ADAPT_EN */
