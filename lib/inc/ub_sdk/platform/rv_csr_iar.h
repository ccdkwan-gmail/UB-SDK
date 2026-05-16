#ifndef RV_CSR_IAR_H
#define RV_CSR_IAR_H

#include "intrinsics.h"

#ifndef __ASSEMBLER__

#define read_csr(reg)       __read_csr(reg)
#define write_csr(reg, val) __write_csr(reg, val)
#define set_csr(reg, bit)   __set_bits_csr(reg, bit)
#define set_csri(reg, imm)  __write_csr(reg, imm)
#define clear_csr(reg, bit) __clear_bits_csr(reg, bit)

#endif /* __ASSEMBLER__ */

/* Unified macros */

#define RV_CSR_MIE     _CSR_MIE
#define RV_CSR_MTVEC   _CSR_MTVEC
#define RV_CSR_MEPC    _CSR_MEPC
#define RV_CSR_MCAUSE  _CSR_MCAUSE
#define RV_CSR_MSTATUS _CSR_MSTATUS
#define RV_CSR_TIME    _CSR_TIME
#define RV_CSR_CYCLE   _CSR_CYCLE
#define RV_CSR_INSTRET _CSR_INSTRET
#define RV_MSTATUS_MPP (0x00001800)
#define RV_MSTATUS_MIE (0x00000008)
#define RV_MIE_MEIE    (0x00000800)

#endif /* RV_CSR_IAR_H */
