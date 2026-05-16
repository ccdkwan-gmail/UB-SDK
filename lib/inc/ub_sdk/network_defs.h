#ifndef NETWORK_DEFS_H
#define NETWORK_DEFS_H

#ifndef CONFIG_HOST_TCPIP_STACK_EN

#include "ub_sdk/wlan/wlan_defs.h"

/*****************************************************************************/
/* Macro declarations                                                        */
/*****************************************************************************/

#define LWIP_IPV6_ADDRESSES_NUM (3)
#define PPP_USERNAME_LENGTH_MAX (32)
#define PPP_PASSWORD_LENGTH_MAX (32)
#define IPV4_ADDR_LENGTH        (4)
#define IPV6_ADDR_LENGTH        (16)

#ifndef INET_ADDRSTRLEN
#define INET_ADDRSTRLEN (16)
#endif

#ifndef INET6_ADDRSTRLEN
#define INET6_ADDRSTRLEN (46)
#endif

/* Socket Storage, desired design of maximum size and alignment. */
#define _SS_MAXSIZE  28 /**< To accommodate IPv4 or IPv6 address structure */
#define _SS_DATASIZE (_SS_MAXSIZE - sizeof(sa_family_t))

#define HOSTNAME_LENGTH_MAX (20)

/*****************************************************************************/
/* Types declarations                                                        */
/*****************************************************************************/
typedef uint16_t sa_family_t; /**< Socket's address family type */
typedef uint16_t in_port_t; /**< Endpoint's transport layer port number type */

/*****************************************************************************/
/* Enums declarations                                                        */
/*****************************************************************************/
/**
 * @brief Defines address families for sockets.
 */
enum socket_domain {
	/** Address family IPv4 */
	AF_INET,

	/** Address family IPv6 */
	AF_INET6
};

/**
 * @brief Defines IP protocols for sockets.
 */
enum socket_iprotocol {
	/** UDP Protocol */
	IPPROTO_UDP = 0,

	/** TCP Protocol */
	IPPROTO_TCP,

	/** Raw IP Protocol */
	IPPROTO_IP
};

/**
 * @brief Defines socket types.
 *
 * @note As per socket_type.h of the GNU Library
 */
enum socket_type {
	/** Stream socket (used with TCP protocol) */
	SOCK_STREAM = 1,

	/** Datagram socket (used with UDP protocol) */
	SOCK_DGRAM,

	/** Raw socket (used with raw IP protocol) */
	SOCK_RAW
};

/**
 * @brief Defines socket status codes.
 */
typedef enum socket_status {
	/** Socket closed (available to be allocated) */
	SOCK_CLOSED = 0,

	/** Socket created */
	SOCK_CREATED,

	/** Socket bound */
	SOCK_BOUND,

	/** Socket in listening state */
	SOCK_LISTENING,

	/** Socket in accepting state */
	SOCK_ACCEPTING,

	/** Socket accepted a connection from remote peer */
	SOCK_ACCEPTED_CONNECTION,

	/** Socket connected to remote peer */
	SOCK_CONNECTED,

	/** Connection aborted (mapped to LwIP error code `ERR_ABRT`) */
	SOCK_ERR_ABRT,

	/** Connection reset (mapped to LwIP error code `ERR_RST`) */
	SOCK_ERR_RST,

	/** Connection closed (mapped to LwIP error code` ERR_CLSD`) */
	SOCK_ERR_CLSD,

	/** Number of socket events */
	SOCK_STATUS_NUM,

	/** Maximum of socket events */
	SOCK_STATUS_MAX = 0xFFFF
} ENUM_SHORT sock_status_t;

/**
 * @brief Defines IP versions.
 */
enum ip_version {
	/** IPv4 version */
	IPV4 = 1,

	/** IPv6 version */
	IPV6
};

/*****************************************************************************/
/* General structures                                                        */
/*****************************************************************************/
/**
 * @brief IPv4 address struct.
 */
STRUCT_PACKED_BEGIN struct ub_in_addr {
	/** IPv4 address as 4 octets */
	union {
		uint8_t oct[4];

		/** IPv4 address in network byte order */
		uint32_t s_addr;
	} STRUCT_PACKED_STRUCT;
};

/**
 * @brief IPv4 socket endpoint struct.
 */
STRUCT_PACKED_BEGIN struct ub_sockaddr_in {
	/** Address family; must be AF_INET */
	sa_family_t sin_family;

	/** Transport layer port number of the endpoint */
	in_port_t sin_port;

	/** IPv4 address of the endpoint */
	struct ub_in_addr sin_addr;
} STRUCT_PACKED_STRUCT;

/**
 * @brief IPv6 address struct.
 */
STRUCT_PACKED_BEGIN struct ub_in6_addr {
	union {
		/** IPv6 address as 16 bytes */
		uint8_t _S6_u8[IPV6_ADDR_LENGTH];

		/** IPv6 address as 8 shorts */
		uint16_t _S6_u16[IPV6_ADDR_LENGTH / 2];

		/** IPv6 address as 4 integers */
		uint32_t _S6_u32[IPV6_ADDR_LENGTH / 4];
	} STRUCT_PACKED_STRUCT _S6_un;
};
#define s6_addr _S6_un._S6_u8

/**
 * @brief IPv6 socket endpoint struct.
 */
STRUCT_PACKED_BEGIN struct ub_sockaddr_in6 {
	/** Address family; must be AF_INET6 */
	sa_family_t sin6_family;

	/** Transport layer port number of the endpoint */
	in_port_t sin6_port;

	/** IPv6 flow information (RFC 6437) */
	uint32_t sin6_flowinfo;

	/** IPv6 address of the endpoint */
	struct ub_in6_addr sin6_addr;

	/** Interface ID; only needed for a link-local endpoint */
	uint32_t sin6_scope_id;
} STRUCT_PACKED_STRUCT;

/**
 * @brief Generic socket address struct.
 */
STRUCT_PACKED_BEGIN struct ub_sockaddr {
	/** Socket domain */
	sa_family_t sa_family;

	/** Internet protocol specific data */
	uint8_t sa_data[_SS_DATASIZE];
} STRUCT_PACKED_STRUCT;

/**
 * @brief Network interface configuration information.
 */
STRUCT_PACKED_BEGIN struct ub_netif_config_info {
	/** Hostname */
	char hostname[HOSTNAME_LENGTH_MAX];

	/** Maximum Transferable Unit */
	uint16_t mtu;

	/** Hardware address (MAC Address) */
	uint8_t hwaddr[IEEE80211_MAC_ADDR_LEN];
} STRUCT_PACKED_STRUCT;

/**
 * @brief Network interface configurations IPv4.
 */
STRUCT_PACKED_BEGIN struct ub_netif_config_ipv4 {
	/** Specifies if DHCP is enabled */
	uint8_t dhcp_enabled;

	/** IPv4 address */
	struct ub_in_addr ipaddr;

	/** Gateway */
	struct ub_in_addr gw;

	/** Netmask */
	struct ub_in_addr netmask;

	/** DNS */
	struct ub_in_addr dns;
} STRUCT_PACKED_STRUCT;

/**
 * @brief Network interface configurations IPv6.
 */
STRUCT_PACKED_BEGIN struct ub_netif_config_ipv6 {
	/** IPv6 addresses */
	struct ub_in6_addr address[LWIP_IPV6_ADDRESSES_NUM];

	/** The state of each IPv6 address (Tentative, Preferred, etc) */
	uint8_t state[LWIP_IPV6_ADDRESSES_NUM];
} STRUCT_PACKED_STRUCT;

/**
 * @brief Ping status enumeration.
 */
typedef enum {
	/** Ping reply received successfully */
	PING_STATUS_PING_REPLY_OK = 0,

	/** Ping reply not yet received */
	PING_STATUS_PING_REPLY_NOT_YET_RCVD,

	/** Ping reply timed out */
	PING_STATUS_PING_REPLY_TIMEOUT,

	/** Ping failed due to no memory */
	PING_STATUS_PING_FAILURE_NOMEM,

	/** Ping failed due to no route */
	PING_STATUS_PING_FAILURE_NOROUTE,

	/** Ping failed due to a request error */
	PING_STATUS_PING_FAILURE_REQUEST,
} ENUM_SHORT ping_status_t;

/**
 * @brief Network interface ID.
 */
typedef enum {
	/** Network interface ID for WLAN0 */
	NETIF_WLAN0 = 0,

	/** Network interface ID for PPP0 */
	NETIF_PPP0,

	/** Total number of network interface IDs */
	NETIF_ID_NUM
} ENUM_SHORT netif_id_t;

/**
 * @brief Network interface bitmap.
 */
typedef enum {
	/** Bitmap bit for the WLAN0 network interface */
	NETIF_WLAN0_BIT = (1 << NETIF_WLAN0),

	/** Bitmap bit for the PPP0 network interface */
	NETIF_PPP0_BIT = (1 << NETIF_PPP0),

	/** Total size of the bitmap */
	NETIF_BMP_SIZE = (NETIF_WLAN0_BIT | NETIF_PPP0_BIT)
} ENUM_SHORT netif_bmp_t;

/**
 * @brief Network interface type.
 */
typedef enum {
	/** WLAN network interface type */
	NETIF_WLAN = 0,

	/** PPP network interface type */
	NETIF_PPP,

	/** Total number of network interface types */
	NETIF_TYPE_NUM
} ENUM_SHORT netif_type_t;

#endif /* CONFIG_HOST_TCPIP_STACK_EN */
#endif /* NETWORK_DEFS_H */
