#ifndef ENCODING_H
#define ENCODING_H

#ifdef __riscv

#if defined(__GNUC__) // GCC/Clang

#include "rv_csr_gnu.h"

#elif defined(__ICCARM__) || defined(__ICCRISCV__) // IAR Compiler

#include "rv_csr_iar.h"

#endif

#ifndef __ASSEMBLER__
#define rdtime()    read_csr(RV_CSR_TIME)
#define rdcycle()   read_csr(RV_CSR_CYCLE)
#define rdinstret() read_csr(RV_CSR_INSTRET)
#endif /* __ASSEMBLER__ */

/** 
 * additional layer of macro expansion 
 * to ensure that the value of a variable is expanded before use 
 */

#define expand_and_read_csr(reg)       read_csr(reg)
#define expand_and_write_csr(reg, val) write_csr(reg, val)
#define expand_and_set_csr(reg, bit)   set_csr(reg, bit)
#define expand_and_clear_csr(reg, bit) clear_csr(reg, bit)

#endif /* __riscv */

#endif /* ENCODING_H */
