#ifndef UB_OTA_H
#define UB_OTA_H

#include "ub_sdk/platform/common.h"
#include "ub_sdk/config/active_config.h"

#define ERR_OTA_OK       (0)
#define ERR_OTA_BREAK    (-1)
#define ERR_OTA_CONTINUE (-2)

#define OTA_TCP_CLIENT       (CONFIG_NETWORK_TCP_EN & 0)
#define OTA_TCP_SERVER       (CONFIG_NETWORK_TCP_EN & 1)
#define OTA_LWIP_HTTP_SERVER (0)

extern uint8_t running_fw_slot;

typedef void (*ota_callback)(void *arg);

typedef struct {
	ub_err_t err;
} ub_at_ota_arg_t;

/**
 * @brief initializes client
 *
 */
void ota_client_init();

/**
 * @brief initialize tcp server
 *
 * @param callback ota_callback function when ota update is done
 * @return error status
 *
 */
ub_err_t ota_tcp_server_init(ota_callback callback);

/**
 * @brief initialize lwip httpd server
 *
 */
void ota_lwip_httpd_server_init();

/**
 * @brief close tcp server
 *
 * @return failure if unable to stop.
 */
ub_err_t ota_tcp_server_stop();

#endif /* UB_OTA_H */
