/*
 * iperf.h
 *
 *  Created on: Dec 16, 2021
 *      Author: Zakaria Abu Ailah
 */

#ifndef NET_IPERF_H
#define NET_IPERF_H

#include "ub_sdk/platform/common.h"

typedef struct {
	uint32_t dst_ip;
	uint32_t src_ip;
	uint16_t dst_port;
	uint16_t src_port;
	uint32_t interval;
	uint16_t time;
	uint32_t amount;
} iperf_cfg_t;

ub_err_t ub_iperf_udp_client_start(iperf_cfg_t *cfg);
ub_err_t ub_iperf_udp_server_start(iperf_cfg_t *cfg);
void     ub_iperf_udp_client_stop();
void     ub_iperf_udp_server_stop();
void     ub_iperf_udp_stop();

ub_err_t ub_iperf_tcp_client_start(iperf_cfg_t *cfg);
ub_err_t ub_iperf_tcp_server_start(iperf_cfg_t *cfg);
void     ub_iperf_tcp_client_stop();
void     ub_iperf_tcp_server_stop();
void     ub_iperf_tcp_dbg_sess_tx_bytes();
void     ub_iperf_tcp_dbg_sess_info();

#endif /* NET_IPERF_H */
