#ifdef HAL_TEST

#define DBGLOG_VERBOSE(...) ((void)0)
#define DBGLOG_DEBUG(...)   ((void)0)
#define DBGLOG_INFO(...)    ((void)0)
#define DBGLOG_WARNING(...) ((void)0)
#define DBGLOG_ERROR(...)   ((void)0)
#define DBGLOG_FORCE(...)   ((void)0)

#define U_ASSERT(...) ((void)0)

#else /* HAL_TEST */

#include "ub_sdk/debug/dbglog.h"
#include "ub_sdk/debug/ubi_assert.h"

#endif /* HAL_TEST */