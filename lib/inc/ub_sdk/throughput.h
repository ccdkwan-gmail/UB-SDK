/*
 * throughput.h
 *
 *  Created on: Jan 10, 2022
 *      Author: Zakaria Abu Ailah
 */

#ifndef THROUGHPUT_H_
#define THROUGHPUT_H_

#include "ub_sdk/ub_float.h"
#include "ub_sdk/utils/ub_err.h"

typedef enum throughput_unit
{
	THRPUT_UNIT_BPS,  /* bits/sec  */
	THRPUT_UNIT_KBPS, /* Kbits/sec */
	THRPUT_UNIT_MBPS, /* Mbits/sec */
} thrput_unit_t;

extern char *thrput_unit_str[];

typedef struct throughput_result {
	ub_float_t    value;
	thrput_unit_t unit;
} thrput_result_t;

ub_err_t throughput_get(uint64_t nb_bytes, uint32_t interval,
                        thrput_unit_t unit, ub_float_t *result);

ub_err_t throughput_auto_unit_get(uint64_t nb_bytes, uint32_t interval,
                                  thrput_result_t *result);

ub_err_t throughput_print(uint64_t bytes_transferred,
                            uint32_t interval_lower, uint32_t interval_upper);

#endif /* THROUGHPUT_H_ */
