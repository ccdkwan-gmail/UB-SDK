/**
 * @file ub_sdk/ub_mac.h
 * @author Zakaria Abu Ailah (zabuailah@ubilite.com)
 * @brief
 * @version 0.1
 * @date 2022-12-07
 *
 * @copyright Copyright (c) 2022
 *
 */

#ifndef MAC_H
#define MAC_H

#include "ub_sdk/ub_device.h"

/**
 * @brief Initialize User Specific MAC Features for Station Mode
 * 
 */
void mac_user_init_sta();

/**
 * @brief Initialize User Specific MAC Features for AP Mode
 * 
 */
void mac_user_init_ap();

#endif /* MAC_H */
