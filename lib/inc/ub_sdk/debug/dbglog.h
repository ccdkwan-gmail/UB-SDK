/* ----------------------------------------------------------------------------
 * dbglog.h - A set of macros that cleans up code that needs to produce debug
 *            or log information.
 *
 * Many embedded systems still put a premium on code space and therefore need
 * a way to conditionally compile in debug code. Yes, it can lead to code that
 * runs differently depending on whether the debug code is cmpiled in or not
 * but you need to be able to evaluate the tradeoff.
 *
 * See copyright notice in LICENSE.TXT
 * ----------------------------------------------------------------------------
 * NOTE WELL that this file may be included multiple times - this allows you
 * to set the trace level #include "ub_sdk/debug/dbglvl.h"
#define DBGLOG_LEVEL x
 *
 * To update which of the DBGLOG macros are compiled in, you must redefine the
 * DBGLOG_LEVEL macro and the inlcude the dbglog.h file again, like this:
 *
 * #undef  DBGLOG_LEVEL
 * #include "ub_sdk/debug/dbglvl.h"
#define DBGLOG_LEVEL 6
 * #include "ub_sdk/debug/dbglog.h"
 *
 * To handle multiple inclusion, we need to first undefine any macros we define
 * so that the compiler does not warn us that we are changing a macro.
 * ----------------------------------------------------------------------------
 * The DBGLOG_LEVEL and DBGLOG_FUNCTION should be defined BEFORE this
 * file is included or else the following defaults are used:
 *
 * #include "ub_sdk/debug/dbglvl.h"
#define DBGLOG_LEVEL    0
 * #define DBGLOG_FUNCTION printf
 * ----------------------------------------------------------------------------
 * There are macros to handle the following decreasing levels of detail:
 *
 * 6 = TRACE
 * 5 = DEBUG
 * 4 = INFO
 * 3 = WARNING
 * 2 = ERROR
 * 1 = CRITICAL
 * 0 = FORCE - The DBGLOG_FUNCTION is always compiled in and is called only
 * when the first parameter to the macro is non-0
 * ----------------------------------------------------------------------------
 */

#include <stdint.h>

#undef DBGLOG_TRACE

#undef DBGLOG_VERBOSE
#undef DBGLOG_HEXDUMP_VERBOSE
#undef DBGLOG_CHARDUMP_VERBOSE
#undef DBGLOG_BITDUMP_VERBOSE
#undef DBGLOG_HEXSTREAM_VERBOSE

#undef DBGLOG_DEBUG
#undef DBGLOG_HEXDUMP_DEBUG
#undef DBGLOG_CHARDUMP_DEBUG
#undef DBGLOG_BITDUMP_DEBUG

#undef DBGLOG_CRITICAL
#undef DBGLOG_HEXDUMP_CRITICAL
#undef DBGLOG_CHARDUMP_CRITICAL
#undef DBGLOG_BITDUMP_CRITICAL

#undef DBGLOG_ERROR
#undef DBGLOG_HEXDUMP_ERROR
#undef DBGLOG_CHARDUMP_ERROR
#undef DBGLOG_BITDUMP_ERROR

#undef DBGLOG_WARNING
#undef DBGLOG_HEXDUMP_WARNING
#undef DBGLOG_CHARDUMP_WARNING
#undef DBGLOG_BITDUMP_WARNING

#undef DBGLOG_INFO
#undef DBGLOG_HEXDUMP_INFO
#undef DBGLOG_CHARDUMP_INFO
#undef DBGLOG_BITDUMP_INFO
#undef DBGLOG_HEXSTREAM_INFO

#undef DBGLOG_FORCE
#undef DBGLOG_HEXSTREAM_FORCE

#include "ub_sdk/debug/ub_printf.h"

#ifndef DBGLOG_LEVEL
#include "ub_sdk/debug/dbglvl.h"
#define DBGLOG_LEVEL 0
#endif

#ifndef FILENAME
#define FILENAME \
	(strrchr(__FILE__, '/') ? __builtin_strrchr(__FILE__, '/') + 1 : __FILE__)
#endif

#if DBGLVL_PREFIX_BLOCK_EN
#ifndef BLOCK
#define _BLOCK __FILE__ " >> "
#else
#define _BLOCK BLOCK " >> "
#endif /* BLOCK */
#else  /* !DBGLVL_PREFIX_BLOCK_EN */
#define _BLOCK ""
#endif /* DBGLVL_PREFIX_BLOCK_EN */

/**
 * Functions and macros below prefixed with '_' are internal only
 * A block MUST use DBGLOG_[LEVEL] & DBGLOG_[DUMP]_[LEVEL]
 */

void _hexdump(const uint8_t *p, const size_t l);
void _chardump(const uint8_t *p, const size_t l);
void _bitdump(const uint8_t *p, const size_t l);
void _hexstream(const uint8_t *p, const size_t l);

/* ------------------------------------------------------------------------- */
/* Private Internal Macros */
/* ------------------------------------------------------------------------- */

#ifndef DBGLOG_FUNCTION
#if DBGLOG_LEVEL >= 0
#define _DBGLOG_FUNCTION ubi_printf
#define _DBGLOG_HEXDUMP(p, l)                                                \
	do {                                                                     \
		_DBGLOG_FUNCTION("%s hexdump (%d bytes) %s (%p): \n", _BLOCK, l, #p, \
		                 p);                                                 \
		_hexdump(p, l);                                                      \
	} while (0)
#define _DBGLOG_CHARDUMP(p, l)                                            \
	do {                                                                  \
		_DBGLOG_FUNCTION("%s chardump (%d chars) %s: \n", _BLOCK, l, #p); \
		_chardump(p, l);                                                  \
	} while (0)
#define _DBGLOG_BITDUMP(p, l)                                            \
	do {                                                                 \
		_DBGLOG_FUNCTION("%s bitdump (%d bytes) %s: \n", _BLOCK, l, #p); \
		_bitdump(p, l);                                                  \
	} while (0)
#define _DBGLOG_HEXSTREAM(p, l)                                 \
	do {                                                        \
		_DBGLOG_FUNCTION("%s (%zu bytes) %s: ", _BLOCK, l, #p); \
		_hexstream(p, l);                                       \
	} while (0)
#else
#define _DBGLOG_FUNCTION(...)  ((void)0)
#define _DBGLOG_HEXDUMP(p, l)  ((void)0)
#define _DBGLOG_CHARDUMP(p, l) ((void)0)
#define _DBGLOG_BITDUMP(p, l)  ((void)0)
#endif
#endif

/* ------------------------------------------------------------------------- */
/* Public Macros:
 *
 * Level TRACE:
 * ============
 * DBGLOG_TRACE
 *
 * Level VERBOSE:
 * ==============
 * DBGLOG_VERBOSE
 * DBGLOG_HEXDUMP_VERBOSE
 * DBGLOG_CHARDUMP_VERBOSE
 * DBGLOG_BITDUMP_VERBOSE
 *
 * Level DEBUG:
 * ============
 * DBGLOG_DEBUG
 * DBGLOG_HEXDUMP_DEBUG
 * DBGLOG_CHARDUMP_DEBUG
 * DBGLOG_BITDUMP_DEBUG
 *
 * Level INFO:
 * ===========
 * DBGLOG_INFO
 * DBGLOG_HEXDUMP_INFO
 * DBGLOG_CHARDUMP_INFO
 * DBGLOG_BITDUMP_INFO
 *
 * Level WARNING:
 * ==============
 * DBGLOG_WARNING
 * DBGLOG_HEXDUMP_WARNING
 * DBGLOG_CHARDUMP_WARNING
 * DBGLOG_BITDUMP_WARNING
 *
 * Level ERROR:
 * ============
 * DBGLOG_ERROR
 * DBGLOG_HEXDUMP_ERROR
 * DBGLOG_CHARDUMP_ERROR
 * DBGLOG_BITDUMP_ERROR
 *
 * Level CRITICAL:
 * ===============
 * DBGLOG_CRITICAL
 * DBGLOG_HEXDUMP_CRITICAL
 * DBGLOG_CHARDUMP_CRITICAL
 * DBGLOG_BITDUMP_CRITICAL
 *
 * FORCE:
 * ======
 * DBGLOG_FORCE
 *
 * Usage in new block
 * ==================
 * #include "ub_sdk/debug/dbglvl.h"
 * #include "ub_sdk/debug/dbglvl.h"
#define DBGLOG_LEVEL CONFIG_DBGLVL_BLOCK
 * #define _BLOCK		"_BLOCK"
 * #include "ub_sdk/debug/dbglog.h"
 *                                                                           */
/* ------------------------------------------------------------------------- */

#if DBGLVL_PREFIX_LEVEL_EN
#define LVL_CRI_STR "(CRI) "
#define LVL_ERR_STR "(ERR) "
#define LVL_WRN_STR "(WRN) "
#define LVL_INF_STR "(INF) "
#define LVL_DBG_STR "(DBG) "
#define LVL_VRB_STR "(VRB) "
#define LVL_TRC_STR "(TRC) "
#else
#define LVL_NON_STR ""
#define LVL_CRI_STR ""
#define LVL_ERR_STR ""
#define LVL_WRN_STR ""
#define LVL_INF_STR ""
#define LVL_DBG_STR ""
#define LVL_VRB_STR ""
#define LVL_TRC_STR ""
#endif

#if DBGLOG_LEVEL >= 7
#define DBGLOG_TRACE(...) \
	_DBGLOG_FUNCTION(_BLOCK LVL_TRC_STR "%s\n", __FUNCTION__)
#else
#define DBGLOG_TRACE(...) ((void)0)
#endif

#if DBGLOG_LEVEL >= 6
#define DBGLOG_VERBOSE(...)           _DBGLOG_FUNCTION(_BLOCK LVL_VRB_STR __VA_ARGS__)
#define DBGLOG_HEXDUMP_VERBOSE        _DBGLOG_HEXDUMP
#define DBGLOG_CHARDUMP_VERBOSE       _DBGLOG_CHARDUMP
#define DBGLOG_BITDUMP_VERBOSE        _DBGLOG_BITDUMP
#define DBGLOG_HEXSTREAM_VERBOSE(...) _DBGLOG_HEXSTREAM(__VA_ARGS__)

#else
#define DBGLOG_VERBOSE(...)           ((void)0)
#define DBGLOG_HEXDUMP_VERBOSE(...)   ((void)0)
#define DBGLOG_CHARDUMP_VERBOSE(...)  ((void)0)
#define DBGLOG_BITDUMP_VERBOSE(...)   ((void)0)
#define DBGLOG_HEXSTREAM_VERBOSE(...) ((void)0)
#endif

#if DBGLOG_LEVEL >= 5
#define DBGLOG_DEBUG(...)     _DBGLOG_FUNCTION(_BLOCK LVL_DBG_STR __VA_ARGS__)
#define DBGLOG_HEXDUMP_DEBUG  _DBGLOG_HEXDUMP
#define DBGLOG_CHARDUMP_DEBUG _DBGLOG_CHARDUMP
#define DBGLOG_BITDUMP_DEBUG  _DBGLOG_BITDUMP
#else
#define DBGLOG_DEBUG(...)          ((void)0)
#define DBGLOG_HEXDUMP_DEBUG(...)  ((void)0)
#define DBGLOG_CHARDUMP_DEBUG(...) ((void)0)
#define DBGLOG_BITDUMP_DEBUG(...)  ((void)0)
#endif

#if DBGLOG_LEVEL >= 4
#define DBGLOG_INFO(...)           _DBGLOG_FUNCTION(_BLOCK LVL_INF_STR __VA_ARGS__)
#define DBGLOG_HEXDUMP_INFO        _DBGLOG_HEXDUMP
#define DBGLOG_CHARDUMP_INFO       _DBGLOG_CHARDUMP
#define DBGLOG_BITDUMP_INFO        _DBGLOG_BITDUMP
#define DBGLOG_HEXSTREAM_INFO(...) _DBGLOG_HEXSTREAM(__VA_ARGS__)
#else
#define DBGLOG_INFO(...)           ((void)0)
#define DBGLOG_HEXDUMP_INFO(...)   ((void)0)
#define DBGLOG_CHARDUMP_INFO(...)  ((void)0)
#define DBGLOG_BITDUMP_INFO(...)   ((void)0)
#define DBGLOG_HEXSTREAM_INFO(...) ((void)0)
#endif

#if DBGLOG_LEVEL >= 3
#define DBGLOG_WARNING(...)     _DBGLOG_FUNCTION(_BLOCK LVL_WRN_STR __VA_ARGS__)
#define DBGLOG_HEXDUMP_WARNING  _DBGLOG_HEXDUMP
#define DBGLOG_CHARDUMP_WARNING _DBGLOG_CHARDUMP
#define DBGLOG_BITDUMP_WARNING  _DBGLOG_BITDUMP
#else
#define DBGLOG_WARNING(...)          ((void)0)
#define DBGLOG_HEXDUMP_WARNING(...)  ((void)0)
#define DBGLOG_CHARDUMP_WARNING(...) ((void)0)
#define DBGLOG_BITDUMP_WARNING(...)  ((void)0)
#endif

#if DBGLOG_LEVEL >= 2
#define DBGLOG_ERROR(...)     _DBGLOG_FUNCTION(_BLOCK LVL_ERR_STR __VA_ARGS__)
#define DBGLOG_HEXDUMP_ERROR  _DBGLOG_HEXDUMP
#define DBGLOG_CHARDUMP_ERROR _DBGLOG_CHARDUMP
#define DBGLOG_BITDUMP_ERROR  _DBGLOG_BITDUMP
#else
#define DBGLOG_ERROR(...)          ((void)0)
#define DBGLOG_HEXDUMP_ERROR(...)  ((void)0)
#define DBGLOG_CHARDUMP_ERROR(...) ((void)0)
#define DBGLOG_BITDUMP_ERROR(...)  ((void)0)
#endif

#if DBGLOG_LEVEL >= 1
#define DBGLOG_CRITICAL(...)     _DBGLOG_FUNCTION(_BLOCK LVL_CRI_STR __VA_ARGS__)
#define DBGLOG_HEXDUMP_CRITICAL  _DBGLOG_HEXDUMP
#define DBGLOG_CHARDUMP_CRITICAL _DBGLOG_CHARDUMP
#define DBGLOG_BITDUMP_CRITICAL  _DBGLOG_BITDUMP
#else
#define DBGLOG_CRITICAL(...)          ((void)0)
#define DBGLOG_HEXDUMP_CRITICAL(...)  ((void)0)
#define DBGLOG_CHARDUMP_CRITICAL(...) ((void)0)
#define DBGLOG_BITDUMP_CRITICAL(...)  ((void)0)
#endif

/* ignores debug levels and work by force, use for debugging purpose */
#define DBGLOG_FORCE(...) _DBGLOG_FUNCTION(__VA_ARGS__)

#define DBGLOG_BITDUMP_FORCE(...)   _DBGLOG_BITDUMP(__VA_ARGS__)
#define DBGLOG_HEXDUMP_FORCE(...)   _DBGLOG_HEXDUMP(__VA_ARGS__)
#define DBGLOG_HEXSTREAM_FORCE(...) _DBGLOG_HEXSTREAM(__VA_ARGS__)
#define DBGLOG_CHARDUMP_FORCE(...)  _DBGLOG_CHARDUMP(__VA_ARGS__)

#define PRINT_DEC(_D_) DBGLOG_FORCE(#_D_ " = %d\n", _D_);
#define PRINT_HEX(_X_) DBGLOG_FORCE(#_X_ " = 0x%x\n", _X_);
