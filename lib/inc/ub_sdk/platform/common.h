#ifndef PLATFORM_COMMON_H
#define PLATFORM_COMMON_H

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdbool.h>

#if defined(__GNUC__) // GCC/Clang

#define ALIGN_VAR(x)    __aligned(x)
#define ALIGN_FUNC(x)   __aligned(x)
#define ALIGN_STRUCT(x) __aligned(x)
#define SECTION(x)      __section(x)

/* Define ALIASNAME as a weak alias for NAME.
   If weak aliases are not available, this defines a strong alias.  */
#define weak_alias(name, aliasname) _weak_alias(name, aliasname)
#define _weak_alias(name, aliasname) \
	extern __typeof(name) aliasname __attribute__((weak, alias(#name)));

#define WEAK_SYMBOL __weak_symbol

#ifndef __packed
#define __packed __attribute__((packed))
#endif

#define STRUCT_PACKED_STRUCT __packed
#define STRUCT_PACKED_BEGIN
#define ENUM_SHORT __packed

#define ATTRIB_INTR         __attribute__((interrupt()))
#define ATTRIB_USED         __attribute__((used))
#define ATTRIB_INTR_MACHINE __attribute__((interrupt("machine")))
#define ATTRIB_NORET        __attribute__((__noreturn__))

#elif defined(__ICCARM__) || defined(__ICCRISCV__) // IAR Compiler

#define _TO_PRAGMA(something) _Pragma(#something)

#define ALIGN_VAR(x)     _TO_PRAGMA(data_alignment = x)
#define ALIGN_STRUCT(x)  _Pragma("pack(push, x)")
#define END_ALIGN_STRUCT _Pragma("pack(pop)")
#define ALIGN_FUNC(x)    _TO_PRAGMA(optimize = aligned = x)
#define SECTION(x)       _TO_PRAGMA(location = #x)
#define WEAK_SYMBOL      __weak
#define inline           __inline

#define STRUCT_PACKED_STRUCT
#define STRUCT_PACKED_BEGIN __packed
#define ENUM_SHORT

#define ATTRIB_INTR         __interrupt
#define ATTRIB_USED         __root
#define ATTRIB_INTR_MACHINE __interrupt __machine

#endif

#include "ub_sdk/utils/utils.h"
#include "ub_sdk/utils/ub_err.h"

#ifndef XSTR
#define XSTR(x) STR(x)
#endif

#ifndef STR
#define STR(x) #x
#endif

#define UB_WORD_SIZE (32)

#define ROM_RO_SECTION \
	SECTION(".rom.ro.keep." XSTR(__BASE_FILE__) "." XSTR(__LINE__))

#define ROM_TEXT_SECTION \
	SECTION(".rom.text.keep." XSTR(__BASE_FILE__) "." XSTR(__LINE__))

#define MKLABEL2(x) label##x
#define MKLABEL(x)  MKLABEL2(x)

#ifndef container_of
#define container_of(ptr, type, member)                    \
	({                                                     \
		const typeof(((type *)0)->member) *__mptr = (ptr); \
		(type *)((char *)__mptr - offsetof(type, member)); \
	})
#endif

#endif /* PLATFORM_COMMON_H */
