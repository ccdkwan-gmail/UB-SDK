/*
 * ub_float.h
 *
 *  Created on: Jan 10, 2022
 *      Author: Zakaria Abu Ailah
 */

#ifndef UB_IPERF_H_
#define UB_IPERF_H_

#include "ub_sdk/utils/ub_err.h"

typedef enum floating_point_scale {
	UB_FSCALE_1 = 1,
	UB_FSCALE_2,
	UB_FSCALE_3,

	UB_FSCALE_NUM
} ub_fscale_t;

typedef struct floating_point_value {
	uint32_t quotient;
	uint8_t  decimal[UB_FSCALE_NUM];
} ub_float_t;

ub_err_t ub_float_div(uint64_t divident, uint64_t divisor, ub_fscale_t scale,
                      ub_float_t *result);

#endif /* UB_IPERF_H_ */