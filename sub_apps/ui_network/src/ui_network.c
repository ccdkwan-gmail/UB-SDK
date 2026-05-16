#include "ub_sdk/ui_network.h"
#include "ub_sdk/config/active_config.h"

#if CONFIG_NETWORK_EN
#if CONFIG_UART_CMD_EN

#include "ub_sdk/sub_app.h"

#include "ub_sdk/ub_network.h"

#include "ub_sdk/debug/dbglog.h"

#include "ub_sdk/menu.h"

static struct ub_in_addr ping_ip_addr    = { 0 };
static uint16_t          ping_size       = 0;
static uint16_t          ping_interval   = 0;
static uint16_t          ping_timeout    = 0;
static uint16_t          ping_count      = 0;
static int8_t            ping_idx = -1;

static MENU_CREATE(ping_stop)
{
	switch (zchar) {
	case GRAVE_ACCENT:
		MENU_TITLE_BRD_UP();
		MENU_ENTRY('0', " ", " " );
		MENU_ENTRY('1', " ", " " );
		MENU_ENTRY('2', " ", " " );
		MENU_TITLE_BRD_DN();
	return;
	case '0':
		DBGLOG_FORCE("\n");
		if (-1 == network_ping_stop(0)) {
			DBGLOG_FORCE("session 0 is not running\n");
		}
		break;
	case '1':
		DBGLOG_FORCE("\n");
		if (-1 == network_ping_stop(1)) {
			DBGLOG_FORCE("session 1 is not running\n");
		}
		break;
	case '2':
		DBGLOG_FORCE("\n");
		if (-1 == network_ping_stop(2)) {
			DBGLOG_FORCE("session 2 is not running\n");
		}
		break;
	case ASCII_BACKSPACE:
		MENU_BCK();
		break;
	default:
		DBGLOG_FORCE("Wrong selection\n");
		break;
	}
	MENU_END();
}

static MENU_CREATE(ping_custom_edit)
{
	switch (zchar) {
	case GRAVE_ACCENT:
		MENU_TITLE_BRD_UP();
		MENU_TITLE("NO", "Command", "Description");
		MENU_TITLE_BRD_MID();
		MENU_ENTRY('1', "destination IP Address",
		           "Specify the IP address of the destination");
		MENU_ENTRY('2', "size", "Specify the size of the packet");
		MENU_ENTRY('3', "interval", "Specify the interval");
		MENU_ENTRY('4', "timeout", "Specify the timeout");
		MENU_ENTRY('5', "count", "Specify the count");
		MENU_TITLE_BRD_DN();
		return;
	case '1':
		DBGLOG_FORCE("\nDestination IPv4 address (a.b.c.d): ");
		MENU_ENTER(ipv4_from_uart_menu, ping_custom_edit, &(ping_ip_addr),
		           sizeof(ping_ip_addr));
		break;
	case '2':
		DBGLOG_FORCE("\nSize (0 - 65535): ");
		MENU_ENTER(uint_from_uart_menu, ping_custom_edit, &ping_size,
		           sizeof(ping_size));
		break;
	case '3':
		DBGLOG_FORCE("\nInterval in ms (50 - 65535): ");
		MENU_ENTER(uint_from_uart_menu, ping_custom_edit, &ping_interval,
		           sizeof(ping_interval));
		break;
	case '4':
		DBGLOG_FORCE("\nTimeout in ms (50 - 4*interval): ");
		MENU_ENTER(uint_from_uart_menu, ping_custom_edit, &ping_timeout,
		           sizeof(ping_timeout));
		break;
	case '5':
		DBGLOG_FORCE("\nCount (1 - 65535): ");
		MENU_ENTER(uint_from_uart_menu, ping_custom_edit, &ping_count,
		           sizeof(ping_count));
		break;
	case ASCII_BACKSPACE:
		MENU_BCK();
		break;
	default:
		break;
	}
	MENU_END();
}

static void _ping_cb(ub_err_t err, ping_cb_args_t *args)
{
	switch (args->evt) {
	case PING_EVT_REPLY: {
		struct ub_in_addr *_ip = (struct ub_in_addr *)&(args->reply.src_addr);
		DBGLOG_FORCE("%d bytes from " IPCONF_FMT
		             ": icmp_seq=%d ttl=%d time=%d "
		             "ms\n",
		             args->reply.size, IPCONF_VAL(_ip), args->reply.seq,
		             args->reply.ttl, args->reply.time);
		break;
	}
	case PING_EVT_FAILURE: {
		DBGLOG_INFO("ping fail: %d\n", args->failure.seq);
		break;
	}
	case PING_EVT_STOP: {
		DBGLOG_FORCE("ping done: sent %d replies %d\n",
		             args->stop.requests_count, args->stop.replies_count);
		break;
	}
	}
}

MENU_CREATE(network_ping)
{
	struct ub_in_addr ip_addr = { 0 };

	switch (zchar) {
	case GRAVE_ACCENT:
		MENU_TITLE_BRD_UP();
		MENU_TITLE("NO", "Command", "Description");
		MENU_TITLE_BRD_MID();
		MENU_ENTRY('0', "ping gateway", "");
		MENU_ENTRY('1', "ping custom", "");
		MENU_ENTRY('2', "ping stop", "");
		MENU_ENTRY('e', "edit custom params", "");
		MENU_TITLE_BRD_DN();
		break;
	case ASCII_BACKSPACE:
		MENU_BCK();
		break;
	case '0':
		DBGLOG_FORCE("\n");
		ping_idx = network_ping_start((uint8_t *)&ip_addr.s_addr, 0,
			                                     0, 0, 0, _ping_cb);
		if (ping_idx == -1) {
			DBGLOG_FORCE("Unable to start a new session\n");
		} else {
			DBGLOG_FORCE("ping session index %d\n", ping_idx);
		}
		break;
	case '1':
		DBGLOG_FORCE("\n");
		if ((ping_interval != 0) && (ping_interval < 50)) {
			ping_interval = 50;
		}
		if ((ping_timeout != 0) && (ping_timeout < 50)) {
			ping_timeout = 50;
		}
		if ((ping_interval != 0) && (ping_timeout > 4 * ping_interval)) {
			ping_timeout = 4 * ping_interval;
		}
	
		DBGLOG_FORCE("pinging " IPCONF_FMT "\n",
			            IPCONF_VAL(&ping_ip_addr));
		ping_idx = network_ping_start(
				(uint8_t *)&ping_ip_addr.s_addr, ping_size, ping_interval,
				ping_timeout, ping_count, _ping_cb);
		
		if (ping_idx == -1) {
			DBGLOG_FORCE("Unable to start a new session\n");
		} else {
			DBGLOG_FORCE("ping session index %d\n", ping_idx);
		}
		break;
	case '2':
		DBGLOG_FORCE("\nEnter ping session index\n");
		MENU_SET(ping_stop);
		MENU_GET('`');
		break;
	case 'e':
		MENU_SET(ping_custom_edit);
		MENU_GET('`');
		break;
	default:
		break;
	}
	MENU_END();
}

#endif

#endif /* CONFIG_NETWORK_EN */
