#ifndef ASSIST_DBG_TYPES_H
#define ASSIST_DBG_TYPES_H

#include "ub_sdk/platform/common.h"

typedef void (*assist_dbg_isr_sp_mon_fn)(uint32_t pc);
typedef void (*assist_dbg_isr_fn)(uint32_t bmp);

#endif /* ASSIST_DBG_TYPES_H */
