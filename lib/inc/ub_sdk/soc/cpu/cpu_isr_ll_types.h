#ifndef CPU_ISR_LL_TYPES_H
#define CPU_ISR_LL_TYPES_H

#include "ub_sdk/platform/common.h"

typedef void (*cpu_isr_fn)();

/**
 * @brief CPU exceptions enum
 * @param CPU_EXP_INSTRUCTION_ADDRESS_MISALIGNED
 * @param CPU_EXP_INSTRUCTION_ACCESS_FAULT
 * @param CPU_EXP_ILLEGAL_INSTRUCTION
 * @param CPU_EXP_BREAKPOINT
 * @param CPU_EXP_LOAD_ADDRESS_MISALIGNED
 * @param CPU_EXP_LOAD_ACCESS_FAULT
 * @param CPU_EXP_STORE_AMO_ADDRESS_MISALIGNED
 * @param CPU_EXP_STORE_AMO_ACCESS_FAULT
 * @param CPU_EXP_ENVIRONMENT_CALL_FROM_U_MODE
 * @param CPU_EXP_ENVIRONMENT_CALL_FROM_S_MODE
 * @param CPU_EXP_ENVIRONMENT_CALL_FROM_M_MODE
 * @param CPU_EXP_INSTRUCTION_PAGE_FAULT
 * @param CPU_EXP_LOAD_PAGE_FAULT
 * @param CPU_EXP_STORE_AMO_PAGE_FAULT
 *
 */
typedef enum cpu_exceptions_e {
	CPU_EXP_INSTRUCTION_ADDRESS_MISALIGNED = 0,
	CPU_EXP_INSTRUCTION_ACCESS_FAULT,
	CPU_EXP_ILLEGAL_INSTRUCTION,
	CPU_EXP_BREAKPOINT,
	CPU_EXP_LOAD_ADDRESS_MISALIGNED,
	CPU_EXP_LOAD_ACCESS_FAULT,
	CPU_EXP_STORE_AMO_ADDRESS_MISALIGNED,
	CPU_EXP_STORE_AMO_ACCESS_FAULT,
	CPU_EXP_ENVIRONMENT_CALL_FROM_U_MODE,
	CPU_EXP_ENVIRONMENT_CALL_FROM_S_MODE,
	CPU_EXP_RESERVED1,
	CPU_EXP_ENVIRONMENT_CALL_FROM_M_MODE,
	CPU_EXP_INSTRUCTION_PAGE_FAULT,
	CPU_EXP_LOAD_PAGE_FAULT,
	CPU_EXP_RESERVED2,
	CPU_EXP_STORE_AMO_PAGE_FAULT,
	CPU_EXP_NUM,
	CPU_EXP_CRYPTO_TRAP = 24
} cpu_exceptions_t;

#define CPU_EXP_STR(_E)                                                   \
	_E == CPU_EXP_INSTRUCTION_ADDRESS_MISALIGNED                          \
		? "INSTRUCTION_ADDRESS_MISALIGNED"                                \
	: _E == CPU_EXP_INSTRUCTION_ACCESS_FAULT ? "INSTRUCTION_ACCESS_FAULT" \
	: _E == CPU_EXP_ILLEGAL_INSTRUCTION      ? "ILLEGAL_INSTRUCTION"      \
	: _E == CPU_EXP_BREAKPOINT               ? "BREAKPOINT"               \
	: _E == CPU_EXP_LOAD_ADDRESS_MISALIGNED  ? "LOAD_ADDRESS_MISALIGNED"  \
	: _E == CPU_EXP_LOAD_ACCESS_FAULT        ? "LOAD_ACCESS_FAULT"        \
	: _E == CPU_EXP_STORE_AMO_ADDRESS_MISALIGNED                          \
		? "STORE_AMO_ADDRESS_MISALIGNED"                                  \
	: _E == CPU_EXP_STORE_AMO_ACCESS_FAULT ? "STORE_AMO_ACCESS_FAULT"     \
	: _E == CPU_EXP_ENVIRONMENT_CALL_FROM_U_MODE                          \
		? "ENVIRONMENT_CALL_FROM_U_MODE"                                  \
	: _E == CPU_EXP_ENVIRONMENT_CALL_FROM_S_MODE                          \
		? "ENVIRONMENT_CALL_FROM_S_MODE"                                  \
	: _E == CPU_EXP_RESERVED1 ? "RESERVED1"                               \
	: _E == CPU_EXP_ENVIRONMENT_CALL_FROM_M_MODE                          \
		? "ENVIRONMENT_CALL_FROM_M_MODE"                                  \
	: _E == CPU_EXP_INSTRUCTION_PAGE_FAULT ? "INSTRUCTION_PAGE_FAULT"     \
	: _E == CPU_EXP_LOAD_PAGE_FAULT        ? "LOAD_PAGE_FAULT"            \
	: _E == CPU_EXP_RESERVED2              ? "RESERVED2"                  \
	: _E == CPU_EXP_STORE_AMO_PAGE_FAULT   ? "STORE_AMO_PAGE_FAULT"       \
	: _E == CPU_EXP_CRYPTO_TRAP            ? "CRYPTO_TRAP"                \
										   : "unknown"

/**
 * @brief CPU interrupts enum
 * @param CPU_INTR_UART
 * @param CPU_INTR_SPI
 * @param CPU_INTR_TICK_TIMER
 * @param CPU_INTR_CPU
 * @param CPU_INTR_I2C_MASTER
 * @param CPU_INTR_I2C_SLAVE
 * @param CPU_INTR_USPI
 * @param CPU_INTR_GPIO
 * @param CPU_INTR_I2S
 * @param CPU_INTR_CRYPTO
 * @param CPU_INTR_PWM0
 * @param CPU_INTR_DATAPATH
 * @param CPU_INTR_PWM1
 * @param CPU_INTR_WAKEUP_LOGIC
 * @param CPU_INTR_DMAC
 * @param CPU_INTR_TMR
 * @param CPU_INTR_NUM
 */
typedef enum cpu_interrupts_e {
	CPU_INTR_UART = CPU_EXP_NUM,
	CPU_INTR_SPI,
	CPU_INTR_WD,
	CPU_INTR_CPU,
	CPU_INTR_I2C_MASTER,
	CPU_INTR_I2C_SLAVE,
	CPU_INTR_USPI,
	CPU_INTR_GPIO,
	CPU_INTR_I2S,
	CPU_INTR_CRYPTO,
	CPU_INTR_PWM0,
	CPU_INTR_DATAPATH,
	CPU_INTR_PWM1,
	CPU_INTR_WAKEUP_LOGIC,
	CPU_INTR_DMAC,
	CPU_INTR_TMR,
	CPU_INTR_MMU,
	CPU_INTR_NUM
} cpu_intr_id_t;

/* define these for each soc */
#define SPI_LL_DEV_INTR_SPI0 CPU_INTR_USPI

typedef union {
	struct {
		uint32_t intr_ext_uart      : 1;
		uint32_t intr_ext_spi       : 1;
		uint32_t intr_ext_wd        : 1;
		uint32_t intr_ext_cpu       : 1;
		uint32_t intr_ext_i2cmaster : 1;
		uint32_t intr_ext_i2c_slave : 1;
		uint32_t intr_ext_uspi      : 1;
		uint32_t intr_ext_gpio      : 1;
		uint32_t intr_ext_i2s       : 1;
		uint32_t intr_ext_crypto    : 1;
		uint32_t intr_ext_pwm0      : 1;
		uint32_t intr_ext_hwmac     : 1;
		uint32_t intr_ext_pwm1      : 1;
		uint32_t intr_ext_wul       : 1;
		uint32_t intr_ext_dmac      : 1;
		uint32_t intr_ext_tmr       : 1;
	};
	uint32_t val;
} cpu_sr_t;

#endif /* CPU_ISR_LL_TYPES_H */
