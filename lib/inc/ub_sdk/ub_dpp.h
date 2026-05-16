#ifndef UB_DPP_H
#define UB_DPP_H

#include "ub_sdk/platform/common.h"

typedef void (*dpp_initialize_t)();

/**
 * @brief DPP Feature Enable
 *
 */
void dpp_feature_enable();

/**
 * @brief Initialize DPP Instance as Enrollee
 *
 * @return dpp_initialize_t Initializer CallBack Getter
 */
dpp_initialize_t dpp_init_get();

#endif /* UB_DPP_H */
