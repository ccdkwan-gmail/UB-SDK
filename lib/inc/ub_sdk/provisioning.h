#ifndef PROVISIONING_H
#define PROVISIONING_H

#include "ub_sdk/platform/common.h"
#include "ub_sdk/wlan/wlan_defs.h"
#include "ub_sdk/wlan/wlan_structs.h"

#define PROV_CMD_LOGIN        0
#define PROV_CMD_REBOOT       1
#define PROV_CMD_WLAN_SCAN    2
#define PROV_CMD_WLAN_CONNECT 3

extern void (*prov_custom_ap_cb)(void *arg);

/**
 * @brief Initialize provisioning control block
 *
 * @details
 * assigns a callback that creates a UDP socket just after obtaining an IP
 * address to receive commands from provisioning app and assigns GPIO_11 pin
 * (connected to the SoC's button) to act as a switch from STA mode to SoftAP
 * mode and vice-versa
 */
void provisioning_init();

/**
 * @brief Destroys the created socket and registers provisioning ctrl nodes
 */
void provisioning_deinit();

/**
 * @brief Returns provisioning command ID
 */
uint16_t provisioning_get_command_id();

/**
 * @brief Copies provisioning connect command to connect_cmd
 */
void provisioning_get_connect_cmd(wlan_cnct_cmd_t *connect_cmd);

/**
 * @brief Returns if soc is provisioned
 */
bool provisioning_is_soc_provisioned();

/**
 * @brief Sets soc as provisioned
 */
void provisioning_set_provisioned();

/**
 * Sets custom connect command
 */
void provisioning_set_custom_connect_cmd(wlan_cnct_cmd_t connect_cmd);

#endif /* PROVISIONING_H */
