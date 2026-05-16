/**
 * @file app_main.c
 * @brief
 * @version 0.1
 * @date 2023-04-28
 *
 * @copyright Copyright (c) 2023
 *
 * This application starts by initializing the Wi-Fi MAC and TCP/IP layers,
 * It then scans for the neighboring access points in range, if the AP
 * specified by the defined constant "DESIRED_SSID" is found, it attempts to
 * connect to it, otherwise it will repeat the scanning process over and over
 * until it finds it. It the connection to that AP failed, it tries to
 * re-connect, otherwise it will wait for an IP address to be obtained via
 * DHCP. Once IP is obtained, the app will ping the gateway 5 times, after
 * which it will open a TCP socket and connect to a server at the specified
 * address and port, and once connected it will generate a new TCP packet and
 * send it to the destination server, and if the data was sent, it will close
 * the open socket.
 *
 * To achieve this behavior:
 * - `scan_cb()` was assigned to be called after scanning using `wlan_scan()`
 *   is done, which calls `wlan_connect()`.
 * - `connect_cb()` was assigned to be called after `wlan_connect()` succeeds
 *   or fails, which either calls `wlan_connect()` again or registers a
 *   callback `net_got_ip_cb()` to be called after obtaining an IP address.
 * - `network_ping_start()` will be called from `net_got_ip_cb()`
 * - `ping_cb()` is assigned to be called after `network_ping_start()` is done
 *   which in turns call `sock_connect()`
 * - `sock_connected_cb()` is assigned to be called with returned error after
 *   `network_socket_connect()`
 * - `_tcp_sent()` will be assigned to be called if `network_socket_send()` is
 *   done, which is called upon a successful `sock_connected_cb()`
 * - `_tcp_sent()` finally calls `network_socket_close()` if no bytes are
 *   remaining to be sent to the server
 *
 *     ┌──────────┐
 *     │app_init()│
 *     └─────┬────┘
 *   ┌───────▽──────┐
 *   │init MAC layer│
 *   └───────┬──────┘
 *  ┌────────▽────────┐
 *  │init TCP/IP layer│
 *  └────────┬────────┘
 *           │
 *           │◁───────────╮
 *     ┌─────┴─────┐       │
 *     │wlan_scan()│       │
 *     └─────┬─────┘       │
 *     ______▽_______     │
 *    ╱              ╲     │
 *   ╱ ! DESIRED_SSID ╲____│
 *   ╲                ╱yes
 *    ╲______________╱
 *           │no
 *           │
 *           │◁─────────╮
 *   ┌───────┴──────┐    │
 *   │wlan_connect()│    │
 *   └───────┬──────┘    │
 *      _____▽_____     │
 *     ╱           ╲     │
 *    ╱ ! UB_ERR_OK ╲____│
 *    ╲             ╱yes
 *     ╲___________╱
 *           │no
 *┌──────────▽─────────┐
 *│network_ping_start()│
 *└──────────┬─────────┘
 *     ______▽______
 *    ╱             ╲    ┌──────────────┐
 *   ╱ PING_EVT_STOP ╲___│sock_connect()│
 *   ╲               ╱yes└───────┬──────┘
 *    ╲_____________╱        ____▽____
 *            no            ╱         ╲     ┌─────────────────────┐
 *                         ╱ UB_ERR_OK ╲____│network_socket_send()│
 *                         ╲           ╱yes └──────────┬──────────┘
 *                          ╲_________╱         _______▽_______
 *                                no           ╱               ╲
 *                                            ╱ bytes_remaining ╲
 *                                            ╲                 ╱yes
 *                                             ╲_______________╱
 *                                                     │no
 *                                         ┌───────────▽──────────┐
 *                                         │network_socket_close() │
 *                                         └───────────────────────┘
 *
 */

#include "ub_sdk/debug/dbglvl.h"
#define DBGLOG_LEVEL CONFIG_DBGLVL_APP
#define BLOCK        "USR_APP"
#include "ub_sdk/debug/dbglog.h"

#include "ub_sdk/ub_wlan.h"
#include "ub_sdk/ub_network.h"

#include "ub_sdk/platform/cpu_isr.h"

#include "ub_sdk/self_config/self_config_structs.h"
#include "ub_sdk/ub_pub_subs/ub_pub_subs.h"

self_config_t self_configuration = {
	.self_addr = CONFIG_SELF_ADDR,
};

#if CUSTOM_OTP_BOARD_SETTINGS
board_settings_t *board = &CONFIG_SELF_BOARD;
#endif

#define DESIRED_SSID  "IT-RT-8"
#define DESIRED_PASS  "123123123"
#define DESIRED_AKM   KEY_MGMT_TYPE_NONE
#define DESTNTN_ADDR  192, 168, 188, 252
#define DESTNTN_PORT  4444

/* forward declarations */
static void scan_cb(ub_err_t err, ub_scan_entry_t *entries, size_t count);
static void connect_cb(ub_err_t err, result_t result_code, uint8_t *ssid,
                       uint8_t ssid_len, uint8_t *bssid);
static void net_got_ip_cb(void *arg);

static wlan_scan_cmd_t _scan_cmd = { 0 };
static wlan_cnct_cmd_t _cnct_cmd = WLAN_CMD_CNCT_DEF;

const char *example_payload =
	"This is an example payload that is a little bitttt "
	"veryyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyyy "
	"looooooooooooooooooooooooooooooooooooooooooooooooongggggggggggggggggggggg"
	"ggggggggggggggggg and will taaaaaaaaaaaaaaaaaake "
	"moooooooooooooooooooooooooooooooooooooooooooooooooooore "
	"tiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiiime";

size_t bytes_remaining;

static void _tcp_sent(struct ub_netconn *conn, uint16_t len)
{
	DBGLOG_INFO("sent %d bytes\n", len);
	bytes_remaining -= len;
	if (bytes_remaining == 0) {
		network_socket_close(conn->id);
	}
}

static void _tcp_rcvd(struct ub_netconn *conn, struct ub_pbuf *p, ub_err_t err)
{
	if (p) {
		DBGLOG_INFO("received\n");
		DBGLOG_CHARDUMP_INFO(ub_pbuf_get_payload(p), ub_pbuf_get_len(p));
	} else {
		DBGLOG_INFO("connection closed by peer\n");
	}
}

static void _tcp_err(struct ub_netconn *conn, ub_err_t err)
{
	DBGLOG_ERROR("error = %d\n", err);
}

static ub_err_t sock_connected_cb(void *conn, ub_err_t err)
{
	if (err == UB_ERR_OK) {
		int8_t sock_id = network_socket_get_id_from_conn(conn);
		DBGLOG_INFO("connected to server, sock_id = %d\n", sock_id);

		/* get options length */
		size_t optlen = network_socket_get_opt_len(sock_id);

		/* allocate pbuf */
		struct ub_pbuf *b = ub_pbuf_alloc(strlen(example_payload), optlen);

		/* fill payload */
		strcpy(ub_pbuf_get_payload(b), example_payload);
		DBGLOG_CHARDUMP_INFO(ub_pbuf_get_payload(b), strlen(example_payload));

		/* assign callbacks */
		app_tcp_sent(sock_id, &_tcp_sent);
		app_tcp_recv(sock_id, &_tcp_rcvd);
		app_tcp_err(sock_id, &_tcp_err);

		bytes_remaining = strlen(example_payload);

		/* send and return err */
		return network_socket_send(sock_id, b, 0, 0);
	}
	return err;
}

static void sock_connect()
{
	struct ub_sockaddr_in dest_addr;
	struct ub_sockaddr_in self_addr = { 0 };

	network_config_get_ipv4_addr(&(self_addr.sin_addr));

	struct ub_in_addr dest_ip = { .oct = { DESTNTN_ADDR } };

	int8_t sock_id =
		network_socket_create(AF_INET, SOCK_STREAM, IPPROTO_TCP, 0);
	if (sock_id != -1) {
		dest_addr.sin_addr.s_addr = dest_ip.s_addr;
		dest_addr.sin_port        = DESTNTN_PORT;
		dest_addr.sin_family      = AF_INET;
		if (UB_ERR_OK ==
		    network_socket_bind(sock_id, (struct ub_sockaddr *)&self_addr)) {
			app_tcp_connect(sock_id, &sock_connected_cb);
			network_socket_connect(sock_id, (struct ub_sockaddr *)&dest_addr);
			DBGLOG_INFO("socket connecting\n");
		} else {
			DBGLOG_ERROR("bind failed\n");
		}
	} else {
		DBGLOG_ERROR("create failed\n");
	}
}

static void ping_cb(ub_err_t err, ping_cb_args_t *args)
{
	switch (args->evt) {
	case PING_EVT_REPLY: {
		DBGLOG_INFO("ping reply: %dms\n", args->reply.time);
		break;
	}
	case PING_EVT_FAILURE: {
		DBGLOG_INFO("ping fail: %d\n", args->failure.seq);
		break;
	}
	case PING_EVT_STOP:
	case PING_EVT_DONE: {
		DBGLOG_INFO("ping done: %d / %d\n", args->stop.replies_count,
		            args->stop.requests_count);
		sock_connect();
		break;
	}
	}
}

static void net_got_ip_cb(void *arg)
{
	network_ipconfig();

	struct ub_netif_config_ipv4 _c;
	network_config_get_ipv4(&_c);

	DBGLOG_INFO("ping %d.%d.%d.%d\n", _c.gw.oct[0], _c.gw.oct[1], _c.gw.oct[2],
	            _c.gw.oct[3]);

	network_ping_start((uint8_t *)&_c.gw.s_addr, 1000, 1000, 1000, 5, ping_cb);
}

static void connect_cb(ub_err_t err, result_t result_code, uint8_t *ssid,
                       uint8_t ssid_len, uint8_t *bssid)
{
	if (err == UB_ERR_OK) {
		DBGLOG_INFO("connected to %s\n", _cnct_cmd.ssid);
		user_pub_subs_register(UB_TOPIC_GOT_IP, NULL, (user_pubsubs_topic_handler_t)net_got_ip_cb);

	} else {
		DBGLOG_INFO("connect err=%d, attempt to re-connect to %s\n", err,
		            DESIRED_SSID);
		wlan_connect(&_cnct_cmd, connect_cb);
	}
}

static void scan_cb(ub_err_t err, ub_scan_entry_t *entries, size_t count)
{
	if (err == UB_ERR_OK) {
		DBGLOG_INFO("scan found %d results\n", count);
		for (int i = 0; i < count; i++) {
			DBGLOG_DEBUG("[ %4d ; " MACSTR " ; %-32s ]\n", entries[i].rssi,
			             MAC2STR(entries[i].bssid), entries[i].ssid);
		}
		for (int i = 0; i < count; i++) {
			if (strcmp(DESIRED_SSID, (char *)entries[i].ssid) == 0) {
				DBGLOG_INFO("attempt to connect to %s\n", DESIRED_SSID);
				_cnct_cmd.ssid_len = entries[i].ssid_len;

				/* Starting channel */
				_cnct_cmd.channel = entries[i].channel;

				/* Channel bitmap */
				_cnct_cmd.channel_bitmap = 0;

				_cnct_cmd.key_mgmt_type  = DESIRED_AKM;
				_cnct_cmd.passphrase_len = strlen(DESIRED_PASS);
				strcpy(_cnct_cmd.ssid, entries[i].ssid);
				memcpy(_cnct_cmd.passphrase, DESIRED_PASS,
				       _cnct_cmd.passphrase_len);
				memcpy(_cnct_cmd.bssid, entries[i].bssid, BSSID_LENGTH);

				wlan_connect(&_cnct_cmd, connect_cb);
				return;
			}
		}
		wlan_scan(&_scan_cmd, scan_cb);
	} else {
		DBGLOG_ERROR("scan failed with err=%d\n", err);
	}
}

void __attribute__((used)) user_app_init()
{
	debug_init(CONFIG_UART_BAUD_RATE);

	cpu_enable_global_intr();

	wlan_if_t *wlan_if = wlan_sta_init();
	network_tcp_ip_init(wlan_if);

	wlan_scan(&_scan_cmd, scan_cb);
}
