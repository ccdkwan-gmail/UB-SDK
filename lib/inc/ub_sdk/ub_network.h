#ifndef UB_NETWORK_H
#define UB_NETWORK_H

#include "ub_sdk/platform/common.h"
#include "ub_sdk/ub_wlan.h"

#include "ub_sdk/network_defs.h"

#include "ub_sdk/net/net_ping.h"
#include "ub_sdk/net/net_iperf.h"

#define IPCONF_FMT                "%u.%u.%u.%u"
#define IPCONF_VAL(A)             (A)->oct[0], (A)->oct[1], (A)->oct[2], (A)->oct[3]
#define IPV4_OCTS2U32(A, B, C, D) ((A << 0) | (B << 8) | (C << 16) | (D << 24))

/* maximum number of network connections */
#define UB_NETCONN_NUM 8

/******************************************************************************
 * types
 ******************************************************************************/

/* opaque types */

struct ub_pbuf;
struct ub_pcb;
struct tcp_pcb;
struct ub_netconn;
struct ub_netif;

/* callback types */
typedef ub_err_t (*app_socket_closed_fn)(void *conn);
typedef ub_err_t (*app_tcp_accept_fn)(void *listening_conn, void *conn,
                                      ub_err_t err);
typedef ub_err_t (*app_tcp_connected_fn)(void *connected_conn, ub_err_t err);
typedef void (*app_tcp_sent_fn)(struct ub_netconn *conn, uint16_t len);
typedef void (*app_tcp_recv_fn)(struct ub_netconn *conn, struct ub_pbuf *p,
                                ub_err_t err);
typedef void (*app_tcp_err_fn)(struct ub_netconn *conn, ub_err_t err);
typedef void (*arp_query_fn)(uint8_t eth_addr[6], uint8_t ip4_addr[4]);

/**
 *
 * struct ub_netconn
 *
 * @param status Indicates the socket status (check enum socket_status)
 * @param type Indicates the network socket type (IPPROTO_TCP, IPPROTO_UDP)
 * @param id Socket ID (index in the socket connections array)
 * @param address_family IP address family (i.e. socket domain AF_INET or
 * AF_INET6)
 * @param pcb Holds a reference to the pcb struct of the socket
 * @param app_tcp_accept Pointer to function to call on TCP accept event
 * @param app_tcp_connected Pointer to function to call on TCP connected event
 * @param app_tcp_sent Pointer to function to call on TCP sent event
 * @param app_tcp_recv Pointer to function to call on TCP received event
 * @param app_tcp_err Pointer to function to call on TCP error event
 */
struct ub_netconn {
	enum socket_status    status;
	enum socket_iprotocol type;
	uint8_t               id;
	uint16_t              address_family;
	struct ub_pcb        *pcb;
	app_socket_closed_fn  app_socket_closed;
	app_tcp_accept_fn     app_tcp_accept;
	app_tcp_connected_fn  app_tcp_connected;
	app_tcp_sent_fn       app_tcp_sent;
	app_tcp_recv_fn       app_tcp_recv;
	app_tcp_err_fn        app_tcp_err;
};

typedef enum {
	NET_CONFIG_CLIENT_STATIC = 0,
	NET_CONFIG_CLIENT_DHCP,
	NET_CONFIG_CLIENT_DHCP_AUTOIP,
	NET_CONFIG_CLIENT_AUTOIP,
	NET_CONFIG_SERVER,
} network_ip_mode_type_t;

typedef struct ub_network_config {
	network_ip_mode_type_t ip_mode;
	union {
		struct client_static_config_t {
			uint32_t ipaddr;
			uint32_t netmask;
			uint32_t gw;
		} client_static_config;

		struct server_config_t {
			uint32_t ipaddr;
			uint32_t netmask;
			uint32_t gw;
			uint16_t pool_nb;
			uint8_t  set_up_immediate;
		} server_config;
	};
} ub_network_config_t;

/******************************************************************************
 * initialization
 ******************************************************************************/

/**
 * @brief
 *
 * @param wlan_if pointer to the wlan interface
 */
void network_tcp_ip_init(wlan_if_t *wlan_if);

/******************************************************************************
 * callback setters
 ******************************************************************************/

/**
 * @brief called to set the calbback function that should be 
 * called a socket is closed
 * 
 * @param sock_id 
 * @param accept 
 */
void app_socket_closed(uint8_t sock_id, app_socket_closed_fn socket_closed);

/**
 * @brief
 * Used to specify the function that should be called when a
 * listening connection has been connected to another host.
 *
 * @param sock_id socket ID to set the accept callback
 * @param accept callback function to call for this socket ID when listening
 *        connection has been connected to another host
 */
void app_tcp_accept(uint8_t sock_id, app_tcp_accept_fn accept);

/**
 * @brief
 * Used to specify the function that should be called when
 * the socket is successfully connected to remote host.
 *
 * @param sock_id socket ID to set the connect callback
 * @param connected callback function to call for this socket ID when it is
 * connected
 */
void app_tcp_connect(uint8_t sock_id, app_tcp_connected_fn connected);

/**
 * @brief
 * Specifies the callback function that should be called when data has
 * successfully been received (acknowledged) by the remote host.
 * The len argument passed to the callback function gives the
 * amount bytes that was acknowledged by the last acknowledgment.
 *
 * @param sock_id socket ID to set the sent callback
 * @param sent callback function to call for this socket id when data is sent
 */
void app_tcp_sent(uint8_t sock_id, app_tcp_sent_fn sent);

/**
 * @brief function called to set the received callback
 *
 * @param sock_id socket ID to set the received callback
 * @param rcv callback function to call for this socket id when data is
 * received
 */
void app_tcp_recv(uint8_t sock_id, app_tcp_recv_fn rcv);

/**
 * @brief
 * Used to specify the function that should be called when a fatal error
 * has occurred on the connection.
 *
 * @param sock_id socket ID to set the error callback
 * @param err callback function to call for this pcb when a fatal error
 *        has occurred on the connection
 */
void app_tcp_err(uint8_t sock_id, app_tcp_err_fn err);

/**
 * @brief
 * This function should be called by the application when it has
 * processed the data. The purpose is to advertise a larger window
 * when the data has been processed.
 *
 * @param sock_id socket ID
 * @param len the amount of bytes that have been read by the application
 */
void app_tcp_recved(uint8_t sock_id, uint16_t len);

/**
 * @brief
 *
 * @param sock_id socket ID
 * @param arg void pointer argument to pass to callback functions
 */
void app_tcp_arg(uint8_t sock_id, void *arg);

/******************************************************************************
 * netconn APIs
 ******************************************************************************/

/**
 * @brief
 * Lists the status of opened sockets
 */
void ub_netconn_report(void);

/******************************************************************************
 * pbuf APIs
 ******************************************************************************/

/**
 * @brief
 *
 * @param len length of data
 * @param optlen length of headers options
 * @return struct ub_pbuf* pointer to allocated pbuf
 */
struct ub_pbuf *ub_pbuf_alloc(size_t len, size_t optlen);
/**
 * @brief
 *
 * @param b pointer to pbuf
 * @return void* pointer to payload
 */
void *ub_pbuf_get_payload(struct ub_pbuf *b);

/**
 * @brief
 * Gets the address of the current pbuf
 *
 * @param b pointer to pbuf
 * @return void* address of the current pbuf
 */
void *ub_pbuf_get_current(struct ub_pbuf *b);

/**
 * @brief
 * Gets the next puf
 *
 * @param b is a pointer to pbuf
 * @return void* pointer to next pbuf
 */
void *ub_pbuf_get_next(struct ub_pbuf *b);

/**
 * @brief
 * Gets the pbuf payload len
 *
 * @param b pointer to pbuf
 * @return size_t length of pbuf payload
 */
size_t ub_pbuf_get_len(struct ub_pbuf *b);

/**
 * @brief Gets the pbuf chain length
 *
 * @param b pointer to pbuf
 * @return populated length of all pbufs in the chain
 */
size_t ub_pbuf_get_chain_len(struct ub_pbuf *b);

/**
 * @brief
 * Sets the pbuf payload len
 *
 * @param b pointer to pbuf
 * @param len length of pbuf payload to be set
 */
void ub_pbuf_set_len(struct ub_pbuf *b, size_t len);

/**
 * @brief
 * Gets the pbuf payload total len
 *
 * @param b pointer to pbuf
 * @return size_t total length of pbuf payload
 */
size_t ub_pbuf_get_tot_len(struct ub_pbuf *b);

/**
 * @brief
 * Sets the pbuf payload total len
 *
 * @param b pointer to pbuf
 * @param tot_len total len length of pbuf payload to be set
 */
void ub_pbuf_set_tot_len(struct ub_pbuf *b, size_t tot_len);

/**
 * @brief
 *
 * Deallocate a pbuf
 *
 * @param b pointer to pbuf
 * @return uint8_t the number of pbufs that were de-allocated
 * from the head of the chain.
 */
uint8_t ub_pbuf_free(struct ub_pbuf *b);

/**
 * @brief
 * Concatenate two pbufs (or pbuf chains) and take over
 * the caller's reference of the tail pbuf.
 *
 * @note The caller MAY NOT reference the tail pbuf afterwards.
 * Use pbuf_chain() for that purpose.
 *
 * @param h
 * @param t
 */
void ub_pbuf_cat(struct ub_pbuf *h, struct ub_pbuf *t);

/**
 * @brief
 * Chain two pbufs (or pbuf chains) together.
 *
 * The caller MUST call pbuf_free(t) once it has stopped
 * using it. Use pbuf_cat() instead if you no longer use t.
 *
 * @param h head pbuf (chain)
 * @param t tail pbuf (chain)
 * @note The pbufs MUST belong to the same packet.
 * @note MAY NOT be called on a packet queue.
 *
 * The ->tot_len fields of all pbufs of the head chain are adjusted.
 * The ->next field of the last pbuf of the head chain is adjusted.
 * The ->ref field of the first pbuf of the tail chain is adjusted.
 *
 */
void ub_pbuf_chain(struct ub_pbuf *h, struct ub_pbuf *t);

/**
 * @brief
 * Dechains the first pbuf from its succeeding pbufs in the chain.
 *
 * Makes p->tot_len field equal to p->len.
 * @param b pbuf to dechain
 * @return remainder of the pbuf chain, or NULL if it was de-allocated.
 * @note May not be called on a packet queue.
 *
 */
struct ub_pbuf *ub_pbuf_dechain(struct ub_pbuf *b);

/**
 * @brief
 * Increment the reference count of the pbuf.
 *
 * @param p pbuf to increase reference counter of
 */
void ub_pbuf_ref(struct ub_pbuf *p);

/******************************************************************************
 * sockaddr APIs
 ******************************************************************************/

/**
 * @brief
 * Displays all current TCP/IP network configuration values
 */
void network_ipconfig();

/******************************************************************************
 * socket APIs
 ******************************************************************************/

/**
 * @brief
 * Gets the pointer to the socket specified by its ID
 *
 * @param socket_id socket ID
 * @return struct ub_netconn* pointer to the socked specified by its ID
 */
struct ub_netconn *network_socket_get_conn(uint8_t socket_id);

/**
 * @brief
 * Gets the PCB of the socket specified by its ID
 *
 * @param socket_id socket ID
 * @return void* pointer to socket pcb
 */
void *network_socket_get_pcb(uint8_t socket_id);

/**
 * @brief
 * Gets the status of the socket specified by its ID
 *
 * @param socket_id Socket ID
 * @return uint8_t
 */
uint8_t network_socket_get_status(uint8_t socket_id);
/**
 * @brief
 * Gets the type of the socket specified by its ID
 *
 * @param socket_id socket ID
 * @return uint8_t type of the socket specified by the socket ID
 */
uint8_t network_socket_get_type(uint8_t socket_id);
/**
 * @brief
 *
 * @param socket_id socket ID
 * @return uint16_t source address family
 */
uint16_t network_socket_get_safamily(uint8_t socket_id);

/**
 * @brief
 * Gets the headers option length of the socket specified by its ID
 *
 * @param socket_id socket ID
 * @return size_t length of the options of the headers that belongs to the
 * socket ID
 */
size_t network_socket_get_opt_len(uint8_t socket_id);

/**
 * @brief
 * Gets the ID of the connection specified by a pointer to the connection
 *
 * @param conn pointer to the connection
 * @return int8_t connection ID
 */
int8_t network_socket_get_id_from_conn(struct ub_netconn *conn);

/**
 * @brief
 * Creates a socket
 *
 * @param family
 * @param type
 * @param protocol
 * @param tos
 * @return int8_t socet ID
 */
int8_t network_socket_create(uint16_t family, uint8_t type, uint8_t protocol,
                             uint8_t tos);

/**
 * @brief
 * Closes a socket
 *
 * @param socket_id socket ID
 * @return ub_err_t
 */
ub_err_t network_socket_close(uint8_t socket_id);

/**
 * @brief
 * Closes all sockets
 */
void network_socket_closeall();

/**
 * @brief
 * Bind a socket to a local port number and IP address
 *
 * @param socket_id socket ID
 * @param addr the local address to bind to (use IP_ADDR_ANY as IP address to
 * bind to any local address)
 * @return ub_err_t error type
 */
ub_err_t network_socket_bind(uint8_t                   socket_id,
                             const struct ub_sockaddr *addr);

/**
 * @brief
 * Sets a TCP socket into a listening state
 *
 * @param socket_id socket ID
 * @return ub_err_t error type
 */
ub_err_t network_socket_listen(uint8_t socket_id);

/**
 * @brief
 * Allows the TCP listening socket to accept and process incoming connection
 * requests
 *
 * @param socket_id socket ID
 * @return ub_err_t error type
 */
ub_err_t network_socket_accept(uint8_t socket_id);

/**
 * @brief
 * Sets the remote end of the socket.
 *
 * This function does not generate any network traffic, but only set the remote
 * address of the socket. It binds the pcb to a local address if it is not
 * already bound.
 *
 * @param socket_id socket ID
 * @param addr the remote ip address to connect to
 * @return ub_err_t error type
 */
ub_err_t network_socket_connect(uint8_t                   socket_id,
                                const struct ub_sockaddr *addr);

/**
 * @brief
 * Sends data on a Socket
 *
 * @param socket_id socket ID
 * @param p pointer to the pbuf
 * @param chksum_p pointer to the data checksum
 * @return ub_err_t error
 */
ub_err_t network_socket_send(uint8_t socket_id, struct ub_pbuf *p,
                             uint8_t have_chksum, uint16_t chksum);

/**
 * @brief
 * Sends data on an unbound UDP socket
 *
 * @param socket_id socket ID
 * @param b pointer to the pbuf
 * @param chksum_p pointer to the data checksum
 * @param dst_ip destination IP address
 * @param dst_port destination port
 * @return ub_err_t error
 */
ub_err_t network_socket_sendto(uint8_t socket_id, struct ub_pbuf *b,
                               uint8_t dst_ip[4], uint16_t dst_port,
                               uint8_t have_chksum, uint16_t chksum);

/******************************************************************************
 * IP APIs
 ******************************************************************************/

/**
 * @brief
 * Gets the netif configuration information (hostname, mtu, hwaddr).
 *
 * @param conf pointer where the netif configuration information will be stored
 */
void network_config_get_info(struct ub_netif_config_info *conf);

/**
 * @brief
 * Gets the netif IPv4 configuration.
 *
 * @param conf pointer where the netif ipv4 configuration will be stored
 */
void network_config_get_ipv4(struct ub_netif_config_ipv4 *conf);

/**
 * @brief
 * Gets the netif IPv4 address.
 *
 * @param addr pointer where the netif ipv4 address will be stored
 */
void network_config_get_ipv4_addr(struct ub_in_addr *addr);

/******************************************************************************
 * ping APIs
 ******************************************************************************/

/**
 * @brief
 * Starts a ping process
 *
 * @param ip_addr destination IP address to ping
 * @param size
 * @param interval
 * @param timeout
 * @param count
 * @param callback
 * @return int8_t ping ID (-1 in case of failure)
 */
int8_t network_ping_start(const uint8_t *ip_addr, const uint16_t size,
                          const uint16_t interval, const uint16_t timeout,
                          const uint16_t count, ping_cb_fn callback);

/**
 * @brief
 * Stops the ping process
 *
 * @param id ping ID
 * @return int8_t 0: for success, -1: for failure
 */
int8_t network_ping_stop(const uint16_t id);

/******************************************************************************
 * arp APIs
 ******************************************************************************/

/**
 * @brief
 * Sends an ARP query
 *
 * @param ip_addr IP address to query through ARP
 * @param ethaddr_ret points to return pointer
 * @param cb callback function that should be called when
 * @return ub_err_t
 */
ub_err_t network_arp_query(uint8_t     *ip_addr, uint8_t (*ethaddr_ret)[6],
                           arp_query_fn cb);

/**
 * @brief
 * Adds a static ARP entry to the table
 *
 * @param ip_addr IP address to add a static ARP entry for
 * @param eth_addr static MAC address assigned to the IP address
 * @return ub_err_t
 */
ub_err_t network_arp_add_static(uint8_t *ip_addr, uint8_t eth_addr[6]);

/**
 * @brief
 * Deletes a static ARP entry from the table
 *
 * @param ip_addr IP address of the static entry to delete
 * @return ub_err_t
 */
ub_err_t network_arp_del_static(uint8_t *ip_addr);

uint32_t network_u32_to_addr(uint8_t addr_0, uint8_t addr_1, uint8_t addr_2,
                             uint8_t addr_3);

/**
 * @brief Initializes AUTO IP
 */
void ub_autoip_init();

/**
 * @brief Initializes DHCP
 */
void ub_dhcp_init();

/**
 * @brief Initializes AUTO IP + DHCP
 */
void ub_dhcp_autoip_init();

/**
 * @brief Initializes DHCP server
 */
void ub_dhcps_init();

typedef void (*ub_network_init_f)(ub_network_config_t *ub_net_config);

/**
 * @brief
 * Initialize network IP configuration with @p conf and @p init callback
 *
 * @param conf pointer to IP configuration data structure
 * @param init network init callback function
 *
 * @details
 * User application calls this API to initialize the network stack with the
 * necessary IP configuration, the application for instance might want to set
 * a static IP address, DHCP client, DHCP server or Auto-IP.
 *
 * - If conf->ip_mode is NET_CONFIG_CLIENT_STATIC, it is expected to provide
 * conf->client_static_config with correct ipaddr, netmask and gw.
 *
 * - If conf->ip_mode is NET_CONFIG_SERVER, it is expected to provide
 * conf->server_config with correct paramaters filled.
 *
 * - For all other values, these configs are ignored and not parsed.
 *
 * The init callback must be one of the APIs:
 * - ub_autoip_init()
 * - ub_dhcp_init()
 * - ub_dhcp_autoip_init()
 * - ub_dhcps_init()
 *
 * The goal of specifying this callback is to initialize only what is needed
 * and optimize out other unused code provided by the SDK.
 */
void network_config_init(ub_network_config_t *conf, ub_network_init_f init);

/**
 * @brief Set VLAN ID
 *
 * @param vlan_id VLAN ID
 */
void network_vlan_set(int16_t vlan_id);

/**
 * @brief Get VLAN ID
 *
 * @return VLAN ID
 */
int16_t network_vlan_get();

#endif /* NETWORK_API_H */
