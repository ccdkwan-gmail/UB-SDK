#ifndef TIMER_DEFS_H
#define TIMER_DEFS_H

#include "ub_sdk/platform/common.h"

typedef struct ub_timer_s   ub_timer_t;
typedef struct ub_timer_ops ub_timer_ops_t;
typedef void (*ub_timeout_handler_t)(ub_timer_t *me, void *arg);

typedef void (*timeout_handler_t)(void *arg);

#endif /* TIMER_DEFS_H */
