#ifndef CPU_ISR_H
#define CPU_ISR_H

#include "ub_sdk/platform/common.h"
#include "ub_sdk/soc/cpu/cpu_isr_ll_types.h"

typedef unsigned int cpu_crit_t;

void cpu_isr_dummy_handler_0();

void cpu_isr_dummy_handler_n(void *arg0, ...);

/**
 * @brief Reads mcause
 * @return mcause value
 */
int cpu_get_interrupt();

/**
 * @brief Reads MIE
 *
 * @return mie value
 */
unsigned int cpu_get_intr_status();

/**
 * @brief Whether global interrupt is enabled
 *
 * @return true if mstatus.mie is 1
 * @return false if 0
 */
bool cpu_is_global_intr_enabled();

/**
 * @brief Enables global interrupts
 * @details Sets mstatus.mie to 1
 */
void cpu_enable_global_intr();

/**
 * @brief Disables global interrupts
 * @details Sets mstatus.mie to 0
 */
void cpu_disable_global_intr();

/**
 * @brief Checks whether a certain interrupt is enabled
 *
 * @param value from @p cpu_intr_id_t enumeration
 * @return true enabled
 * @return false disabled
 */
bool cpu_is_intr_enabled(unsigned int value);

/**
 * @brief Enable a certain interrupt
 *
 * @param value from @p cpu_intr_id_t enumeration
 */
void cpu_enable_intr(unsigned int value);

/**
 * @brief Disable a certain interrupt
 *
 * @param value from @p cpu_intr_id_t enumeration
 */
void cpu_disable_intr(unsigned int value);

#if CONFIG_CPU_INTERRUPTS_EN
/**
 * @brief Declare state variable before entering critical section
 */
#define CPU_CRIT_DECLARE() bool is_intr_enabled;

/**
 * @brief Save state in the declared variable
 */
#define CPU_CRIT_SAVE(is_intr_enabled) \
	is_intr_enabled = cpu_is_global_intr_enabled()

/**
 * @brief Disable interrupts
 */
#define CPU_CRIT_DISABLE_INTR() cpu_disable_global_intr()

/**
 * @brief Enable interrupts if they were previously enabled
 */
#define CPU_CRIT_CHCK_ENABLE_INTR(is_intr_enabled) \
	if (is_intr_enabled) {                         \
		cpu_enable_global_intr();                  \
	}

/**
 * @brief Enter critical section
 */
#define CPU_CRIT_START()            \
	CPU_CRIT_SAVE(is_intr_enabled); \
	CPU_CRIT_DISABLE_INTR();

/**
 * @brief Exit critical section
 */
#define CPU_CRIT_STOP() CPU_CRIT_CHCK_ENABLE_INTR(is_intr_enabled)

#else

/**
 * @brief Declare state variable before entering critical section
 */
#define CPU_CRIT_DECLARE()

/**
 * @brief Save state in the declared variable
 */
#define CPU_CRIT_SAVE(is_intr_enabled)

/**
 * @brief Disable interrupts
 */
#define CPU_CRIT_DISABLE_INTR()

/**
 * @brief Enable interrupts if they were previously enabled
 */
#define CPU_CRIT_CHCK_ENABLE_INTR(is_intr_enabled)

/**
 * @brief Enter critical section
 */
#define CPU_CRIT_START()

/**
 * @brief Exit critical section
 */
#define CPU_CRIT_STOP()

#endif /* CONFIG_CPU_INTERRUPTS_EN */

/**
 * @brief Set exception handler callback
 *
 * @param num exception number (defined by @p cpu_exceptions_t)
 * @param handler handler callback
 */
void cpu_exp_handler_set(cpu_exceptions_t num, void (*handler)());

/**
 * @brief              Sets the handler for the ISR specified
 *
 * @param  num         CPU interrupt number
 * @param  handler     pointer to the ISR handler
 */
void cpu_isr_handler_set(cpu_intr_id_t num, void (*handler)());

/**
 * @brief Handles incoming trap
 *
 * @param intr
 * @param epc
 */
void cpu_isr_handle(int intr, int epc);

/**
 * @brief
 *
 * @param num
 * @return void*
 */
cpu_isr_fn cpu_isr_handler_get(cpu_intr_id_t num);

void cpu_exception_handle(int trap_num, int epc);

/**
 * @brief custom startup isrcode
 *
 */
void cpu_isr_startup_custom();

#endif /* CPU_ISR_H */
