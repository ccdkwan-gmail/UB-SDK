#ifndef NET_PING_H
#define NET_PING_H

#include "ub_sdk/platform/common.h"

/* opaque types */
struct ip4_addr;

typedef enum {
	PING_EVT_REPLY = 0,
	PING_EVT_FAILURE,
	PING_EVT_STOP,
	PING_EVT_DONE,
} ping_evt_t;

typedef struct ping_params {
	struct ip4_addr *dest_ip4_addr;
	uint16_t         size;
	uint16_t         interval;
	uint16_t         timeout;
	uint16_t         count;
} ping_params_t;

typedef struct ping_cb_args {
	uint16_t   id;
	ping_evt_t evt;
	union {
		struct {
			uint16_t seq;
			uint16_t size;
			uint32_t src_addr;
			uint8_t  ttl;
			uint32_t time;
		} reply;

		struct {
			uint16_t      seq;
			ping_status_t status;
		} failure;

		struct {
			uint16_t requests_count;
			uint16_t replies_count;
		} stop;
	};
} ping_cb_args_t;

typedef void (*ping_cb_fn)(ub_err_t err, ping_cb_args_t *args);

#endif /* NET_PING_H */
