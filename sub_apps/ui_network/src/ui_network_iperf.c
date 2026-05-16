
#include "ub_sdk/ui_network.h"
#include "ub_sdk/config/active_config.h"

#if CONFIG_NETWORK_EN

#if CONFIG_UART_CMD_EN

#include "ub_sdk/sub_app.h"
#include "ub_sdk/ub_network.h"

#include "ub_sdk/uart.h"

#define BLOCK "UI_IPERF"
#include "ub_sdk/debug/dbglog.h"
#include "ub_sdk/debug/ubi_assert.h"

#include "ub_sdk/menu.h"

// TODO: LWIP_CALLBACK_API redefinition here - to be fixed
#define LWIP_CALLBACK_API 1

#define TB_IPERF_SERVER_EN     true
#define TB_IPERF_DEBUG_EN      false
#define TB_IPERF_PARAMS_AGG_EN false

enum iperf_test_type {
	IPERF_TIME_LIMITED = 0,
	IPERF_BYTE_LIMITED = 1
};

enum iperf_test_type iperf_type = IPERF_TIME_LIMITED;

static struct ub_in_addr remote_ip_addr = { .s_addr =
	                                            IPV4_OCTS2U32(127, 0, 0, 1) };
static uint16_t          remote_port    = 5001;
static int32_t           amount         = 500; // in MB
static uint16_t          time           = 30;  // in seconds

/* forward declarations */
static void iperf_client_edit(char zchar);

#if CONFIG_EVAL_HT_EN && TB_IPERF_PARAMS_AGG_EN
static MENU_CREATE(agg_bit_set)
{
	uint16_t tid = 0;

	switch (zchar) {
	case GRAVE_ACCENT:
		DBGLOG_FORCE("\n");
		DBGLOG_FORCE(
			"Specify the TID\n"
			"0: TID_0\n"
			"1: TID_1\n"
			"2: TID_2\n"
			"3: TID_3\n"
			"4: TID_4\n"
			"5: TID_5\n"
			"6: TID_6\n"
			"7: TID_7\n"
			"e: Enable for all TIDs\n"
			"d: Disable for all TIDs\n");
		break;
	case '0':
		DBGLOG_FORCE("\n");
		tid = 0;
		break;
	case '1':
		DBGLOG_FORCE("\n");
		tid = 1;
		break;
	case '2':
		DBGLOG_FORCE("\n");
		tid = 2;
		break;
	case '3':
		DBGLOG_FORCE("\n");
		tid = 3;
		break;
	case '4':
		DBGLOG_FORCE("\n");
		tid = 4;
		break;
	case '5':
		DBGLOG_FORCE("\n");
		tid = 5;
		break;
	case '6':
		DBGLOG_FORCE("\n");
		tid = 6;
		break;
	case '7':
		DBGLOG_FORCE("\n");
		tid = 7;
		break;
	case 'e':
		DBGLOG_FORCE("\n");
		sta_properties_g.tid_agg_enabled = 0xff;
		return;
	case 'd':
		DBGLOG_FORCE("\n");
		sta_properties_g.tid_agg_enabled = 0;
		return;
	case ASCII_BACKSPACE:
		MENU_BCK();
		break;
	default:
		DBGLOG_FORCE("\n");
		return;
	}

	if ((zchar != '`') && (zchar != ASCII_BACKSPACE)) {
		if (UTILS_BIT_SELECT(sta_properties_g.tid_agg_enabled, tid) != 0) {
			sta_properties_g.tid_agg_enabled &= ~(1 << tid);
		} else {
			sta_properties_g.tid_agg_enabled |= (1 << tid);
		}

		DBGLOG_FORCE("Aggregation per TID (1 for enabled)\n");
		DBGLOG_FORCE("%7s: 0 1 2 3 4 5 6 7\n", "TID");
		DBGLOG_FORCE("%7s: %d %d %d %d %d %d %d %d\n", "Agg_bit",
		             UTILS_BIT_SELECT(sta_properties_g.tid_agg_enabled, 0),
		             UTILS_BIT_SELECT(sta_properties_g.tid_agg_enabled, 1),
		             UTILS_BIT_SELECT(sta_properties_g.tid_agg_enabled, 2),
		             UTILS_BIT_SELECT(sta_properties_g.tid_agg_enabled, 3),
		             UTILS_BIT_SELECT(sta_properties_g.tid_agg_enabled, 4),
		             UTILS_BIT_SELECT(sta_properties_g.tid_agg_enabled, 5),
		             UTILS_BIT_SELECT(sta_properties_g.tid_agg_enabled, 6),
		             UTILS_BIT_SELECT(sta_properties_g.tid_agg_enabled, 7));
	}

	MENU_END();
}

#endif /* CONFIG_EVAL_HT_EN && TB_IPERF_PARAMS_AGG_EN */

static MENU_CREATE(iperf_client_time_limit)
{
	switch (zchar) {
	case GRAVE_ACCENT:
		DBGLOG_FORCE("\n");
		DBGLOG_FORCE(
			"Specify the time in seconds:\n"
			"1: 10\n"
			"2: 60\n"
			"3: 120\n"
			"4: 180\n");
		return;
	case '1':
		DBGLOG_FORCE("\n");
		time = 10;
		break;
	case '2':
		DBGLOG_FORCE("\n");
		time = 60;
		break;
	case '3':
		DBGLOG_FORCE("\n");
		time = 120;
		break;
	case '4':
		DBGLOG_FORCE("\n");
		time = 180;
		break;
	case ASCII_BACKSPACE:
		MENU_BCK();
		break;
	default:
		DBGLOG_FORCE("\n");
		time = 30;
		break;
	}

	MENU_BCK();

	MENU_END();
}

static MENU_CREATE(iperf_client_byte_limit)
{
	switch (zchar) {
	case GRAVE_ACCENT:
		MENU_TITLE_BRD_UP();
		MENU_TITLE("NO", "Command", "Description");
		MENU_TITLE_BRD_MID();
		MENU_ENTRY('1', "2 MB", "");
		MENU_ENTRY('2', "10 MB", "");
		MENU_ENTRY('3', "20 MB", "");
		MENU_ENTRY('4', "50 MB", "");
		MENU_ENTRY('5', "100 MB", "");
		MENU_ENTRY('6', "500 MB", "");
		MENU_TITLE_BRD_DN();
		return;
	case '1':
		amount = 2;
		break;
	case '2':
		amount = 10;
		break;
	case '3':
		amount = 20;
		break;
	case '4':
		amount = 50;
		break;
	case '5':
		amount = 100;
		break;
	case '6':
		amount = 500;
		break;
	default:
		amount = 500;
		break;
	}

	amount *= (1024 * 1024);

	MENU_BCK();

	MENU_END();
}

static MENU_CREATE(iperf_client_edit)
{
	switch (zchar) {
	case GRAVE_ACCENT:
		MENU_TITLE_BRD_UP();
		MENU_TITLE("NO", "Command", "Description");
		MENU_TITLE_BRD_MID();
		MENU_ENTRY('1', "Server IP Address",
		           "Specify the IP address of the server");
		MENU_ENTRY('2', "Server Port Number",
		           "Specify the port number of the server");
		MENU_ENTRY('3', "Bytes To Transfer",
		           "Specify the number of bytes to transfer");
		MENU_ENTRY('4', "Time Limit", "Specify the Iperf time limit");
#if TB_IPERF_PARAMS_AGG_EN
#if EVAL_HT_EN
		MENU_ENTRY('5', "Aggregation",
		           "Enable/Disable aggregation on all tid");
#endif /* CONFIG_EVAL_HT_EN */
#endif /* TB_IPERF_PARAMS_AGG_EN */
		MENU_TITLE_BRD_DN();
		return;
	case '1':
		DBGLOG_FORCE("\nRemote IPv4 address (a.b.c.d): ");
		MENU_ENTER(ipv4_from_uart_menu, network_iperf,
		           &(remote_ip_addr.s_addr), sizeof(remote_ip_addr.s_addr));
		break;
	case '2':
		DBGLOG_FORCE("\nRemote port number (1 to 65535): ");
		MENU_ENTER(uint_from_uart_menu, network_iperf, &remote_port,
		           sizeof(remote_port));
		break;
	case '3':
		iperf_type = IPERF_BYTE_LIMITED;
		DBGLOG_FORCE("\nNumber of MB to transfer: ");
		MENU_ENTER(uint_from_uart_menu, network_iperf, &amount,
		           sizeof(amount));
		break;
	case '4':
		iperf_type = IPERF_TIME_LIMITED;
		DBGLOG_FORCE("\nTime Limit in seconds (1 - 65535): ");
		MENU_ENTER(uint_from_uart_menu, network_iperf, &time, sizeof(time));
		break;
#if TB_IPERF_PARAMS_AGG_EN
#if CONFIG_EVAL_HT_EN
	case '5':
		MENU_SET(agg_bit_set);
		MENU_GET('`');
		break;
#endif /* CONFIG_EVAL_HT_EN */
#endif /* TB_IPERF_PARAMS_AGG_EN */
	case ASCII_BACKSPACE:
		MENU_BCK();
		break;
	default:
		break;
	}

	MENU_END();
}

#if CONFIG_NETWORK_TCP_EN && LWIP_CALLBACK_API

static void iperf_tcp_client_start()
{
	ub_err_t    err;
	iperf_cfg_t cfg = { 0 };

	cfg.dst_ip   = remote_ip_addr.s_addr;
	cfg.dst_port = remote_port;
	if (iperf_type == IPERF_TIME_LIMITED) {
		cfg.time   = time;
		cfg.amount = 0;
	} else {
		cfg.time   = 0;
		cfg.amount = amount * 1024 * 1024;
	}

	DBGLOG_FORCE("Starting iPerf TCP client\n");

	err = ub_iperf_tcp_client_start(&cfg);
	if (err != UB_ERR_OK) {
		DBGLOG_ERROR("Couldn't start iPerf TCP client (err=%d)\n", err);
		return;
	}

	DBGLOG_FORCE("Connecting to " IPCONF_FMT ":%d\n",
	             IPCONF_VAL(&remote_ip_addr), remote_port);
}

static void iperf_tcp_client_stop()
{
	ub_iperf_tcp_client_stop();
}

MENU_CREATE(iperf_tcp_client)
{
	switch (zchar) {
	case GRAVE_ACCENT:
		MENU_TITLE_BRD_UP();
		MENU_TITLE("NO", "Command", "Description");
		MENU_TITLE_BRD_MID();
		MENU_ENTRY('1', "TCP Client Start",
		           "Start running iPerf TCP client test");
		MENU_ENTRY('2', "TCP Client Stop",
		           "Stop a running iPerf TCP client test");
		MENU_TITLE_BRD_MID();
		if (iperf_type == IPERF_BYTE_LIMITED) {
			DBGLOG_FORCE(" > iperf -c " IPCONF_FMT " -p %u -n %ld\n",
			             IPCONF_VAL(&remote_ip_addr), remote_port,
			             amount * 1024 * 1024);
		} else {
			DBGLOG_FORCE(" > iperf -c " IPCONF_FMT " -p %u -n %ld\n",
			             IPCONF_VAL(&remote_ip_addr), remote_port, time);
		}
		MENU_TITLE_BRD_DN();
		return;
	case '1':
		DBGLOG_FORCE("\n");
		iperf_tcp_client_start();
		break;
	case '2':
		DBGLOG_FORCE("\n");
		ub_iperf_tcp_client_stop();
		break;
	case ASCII_BACKSPACE:
		MENU_BCK();
		break;
	default:
		break;
	}

	MENU_END();
}

#if TB_IPERF_SERVER_EN

static MENU_CREATE(iperf_tcp_server)
{
	switch (zchar) {
	case GRAVE_ACCENT:
		MENU_TITLE_BRD_UP();
		MENU_TITLE("NO", "Command", "Description");
		MENU_TITLE_BRD_MID();
		MENU_ENTRY('1', "TCP Server Start",
		           "Start running iPerf TCP server test on port 5001");
		MENU_ENTRY('2', "TCP Server Stop",
		           "Close iPerf TCP server listening socket` on port 5001");
		MENU_TITLE_BRD_DN();
		return;
	case '1':
		DBGLOG_FORCE("\n");
		iperf_cfg_t cfg = { 0 }; /* currently not used, default instead */
		ub_iperf_tcp_server_start(&cfg);
		break;
	case '2':
		DBGLOG_FORCE("\n");
		ub_iperf_tcp_server_stop();
		break;
	case ASCII_BACKSPACE:
		MENU_BCK();
		break;
	default:
		break;
	}

	MENU_END();
}
#endif /* TB_IPERF_SERVER_EN */
#endif /* CONFIG_NETWORK_TCP_EN && LWIP_CALLBACK_API */

#if CONFIG_NETWORK_UDP_EN

#define IPERF_UDP_REPORT_INTV	(1000) //milliseconds

static void iperf_udp_client_start()
{
	ub_err_t              err;
	iperf_cfg_t           cfg       = { 0 };
	struct ub_sockaddr_in self_addr = { 0 };

	network_config_get_ipv4_addr(&(self_addr.sin_addr));

	DBGLOG_FORCE("Starting iPerf UDP client\n");

	cfg.src_ip   = self_addr.sin_addr.s_addr;
	cfg.src_port = 0; /* bind to a random port automatically */
	cfg.dst_ip   = remote_ip_addr.s_addr;
	cfg.dst_port = remote_port;
	cfg.interval = IPERF_UDP_REPORT_INTV; /* in milli-seconds */

	if (iperf_type == IPERF_TIME_LIMITED) {
		cfg.time   = time;
		cfg.amount = 0;
	} else {
		cfg.time   = 0;
		cfg.amount = amount * 1024 * 1024;
	}

	DBGLOG_FORCE("Starting iPerf UDP client\n");

	err = ub_iperf_udp_client_start(&cfg);
	if (err != UB_ERR_OK) {
		DBGLOG_ERROR("Couldn't start iPerf UDP client (err=%d)\n", err);
		return;
	}

	DBGLOG_FORCE("Connecting to " IPCONF_FMT ":%d\n",
	             IPCONF_VAL(&remote_ip_addr), remote_port);
}

static void iperf_udp_server_start()
{
	ub_err_t              err;
	iperf_cfg_t           cfg       = { 0 };
	struct ub_sockaddr_in self_addr = { 0 };

	network_config_get_ipv4_addr(&(self_addr.sin_addr));

	DBGLOG_FORCE("Starting iPerf UDP server\n");

	cfg.src_ip   = self_addr.sin_addr.s_addr;
	cfg.src_port = 0; /* bind to a random port automatically */
	cfg.dst_ip   = remote_ip_addr.s_addr;
	cfg.dst_port = remote_port;
	cfg.interval = IPERF_UDP_REPORT_INTV; /* in milli-seconds */

	err = ub_iperf_udp_server_start(&cfg);
	if (err != UB_ERR_OK) {
		DBGLOG_ERROR("Couldn't start iPerf UDP server (err=%d)\n", err);
		return;
	}
}

static void iperf_udp_server_stop()
{
	ub_iperf_udp_server_stop();
}

MENU_CREATE(iperf_udp_client)
{
	switch (zchar) {
	case GRAVE_ACCENT:
		MENU_TITLE_BRD_UP();
		MENU_TITLE("NO", "Command", "Description");
		MENU_TITLE_BRD_MID();
		MENU_ENTRY('1', "UDP Client Start",
		           "Start running iPerf UDP client test");
		MENU_ENTRY('2', "UDP Client Stop",
		           "Stop a running iPerf UDP client test");
		MENU_TITLE_BRD_MID();
		if (iperf_type == IPERF_BYTE_LIMITED) {
			DBGLOG_FORCE(" > iperf -u -c " IPCONF_FMT " -p %u -n %ld\n",
			             IPCONF_VAL(&remote_ip_addr), remote_port,
			             amount * 1024 * 1024);
		} else {
			DBGLOG_FORCE(" > iperf -u -c " IPCONF_FMT " -p %u -n %ld\n",
			             IPCONF_VAL(&remote_ip_addr), remote_port, time);
		}
		MENU_TITLE_BRD_DN();
		return;
	case '1':
		DBGLOG_FORCE("\n");
		iperf_udp_client_start();
		break;
	case '2':
		DBGLOG_FORCE("\n");
		ub_iperf_udp_client_stop();
		break;
	case ASCII_BACKSPACE:
		MENU_BCK();
		break;
	default:
		break;
	}

	MENU_END();
}

MENU_CREATE(iperf_udp_server)
{
	switch (zchar) {
	case GRAVE_ACCENT:
		MENU_TITLE_BRD_UP();
		MENU_TITLE("NO", "Command", "Description");
		MENU_TITLE_BRD_MID();
		MENU_ENTRY('1', "UDP Server Start",
		           "Start running iPerf UDP server test");
		MENU_ENTRY('2', "UDP Server Stop",
		           "Stop a running iPerf UDP server test");
		MENU_TITLE_BRD_DN();
		return;
	case '1':
		DBGLOG_FORCE("\n");
		iperf_udp_server_start();
		break;
	case '2':
		DBGLOG_FORCE("\n");
		iperf_udp_server_stop();
		break;
	case ASCII_BACKSPACE:
		MENU_BCK();
		break;
	default:
		break;
	}

	MENU_END();
}
#endif /* CONFIG_NETWORK_UDP_EN */

MENU_CREATE(network_iperf)
{
#if !(CONFIG_NETWORK_TCP_EN && LWIP_CALLBACK_API) && !(CONFIG_NETWORK_UDP_EN)
	DBGLOG_FORCE("TCP and UDP are disabled!");
	return;
#endif

	switch (zchar) {
	case GRAVE_ACCENT:
		MENU_TITLE_BRD_UP();
		MENU_TITLE("NO", "Command", "Description");
		MENU_TITLE_BRD_MID();
#if CONFIG_NETWORK_TCP_EN && LWIP_CALLBACK_API
		MENU_ENTRY('1', "TCP Client", "");
#if TB_IPERF_SERVER_EN
		MENU_ENTRY('2', "TCP Server", "");
#endif /* TB_IPERF_SERVER_EN */
#endif /* CONFIG_NETWORK_TCP_EN && LWIP_CALLBACK_API */
#if CONFIG_NETWORK_UDP_EN
		MENU_ENTRY('3', "UDP Client", "");
		MENU_ENTRY('4', "UDP Server", "");
#endif /* CONFIG_NETWORK_UDP_EN */
#if TB_IPERF_DEBUG_EN
#if CONFIG_NETWORK_TCP_EN && LWIP_CALLBACK_API
		MENU_ENTRY('5', "TCP Session TX Bytes", "");
		MENU_ENTRY('6', "TCP Session Info", "");
#endif /* CONFIG_NETWORK_TCP_EN && LWIP_CALLBACK_API */
		MENU_ENTRY('7', "Brief Mac Debugs", "");
		MENU_ENTRY('8', "Detailed Mac Debugs", "");
		MENU_ENTRY('9', "Debug Rate trackers", "");

#endif /* TB_IPERF_DEBUG_EN */
		MENU_ENTRY('e', "Edit Parameters", "Edit test parameters");
		MENU_TITLE_BRD_DN();
		return;
#if CONFIG_NETWORK_TCP_EN && LWIP_CALLBACK_API
	case '1':
		DBGLOG_FORCE("\n");
		MENU_SET(iperf_tcp_client);
		MENU_GET('`');
		break;
#if TB_IPERF_SERVER_EN
	case '2':
		DBGLOG_FORCE("\n");
		MENU_SET(iperf_tcp_server);
		MENU_GET('`');
		break;
#endif /* TB_IPERF_SERVER_EN */
#endif /* CONFIG_NETWORK_TCP_EN && LWIP_CALLBACK_API */
#if CONFIG_NETWORK_UDP_EN
	case '3':
		DBGLOG_FORCE("\n");
		MENU_SET(iperf_udp_client);
		MENU_GET('`');
		break;
	case '4':
		DBGLOG_FORCE("\n");
		MENU_SET(iperf_udp_server);
		MENU_GET('`');
		break;
#endif /* CONFIG_NETWORK_UDP_EN */
#if TB_IPERF_DEBUG_EN
#if CONFIG_NETWORK_TCP_EN && LWIP_CALLBACK_API
	case '5':
		DBGLOG_FORCE("\n");
		ub_iperf_tcp_dbg_sess_tx_bytes();
		break;
	case '6':
		DBGLOG_FORCE("\n");
		ub_iperf_tcp_dbg_sess_info();
		break;
#endif /* CONFIG_NETWORK_TCP_EN && LWIP_CALLBACK_API */
#if 0
	case '7':
		mac_debugs_brief();
		break;
	case '8':
		mac_debugs_detailed();
		break;
	case '9':
		rate_debug_nums_all();
		break;
#endif
#endif /* TB_IPERF_DEBUG_EN */
	case 'e':
		MENU_SET(iperf_client_edit);
		MENU_GET('`');
		break;
	case ASCII_BACKSPACE:
		MENU_BCK();
		break;
	default:
		return;
	}

	MENU_END();
}

#endif

#endif /* CONFIG_NETWORK_EN */
