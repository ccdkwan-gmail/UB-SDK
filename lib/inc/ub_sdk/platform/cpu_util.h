#ifndef CPU_UTIL_H
#define CPU_UTIL_H

#include "ub_sdk/platform/common.h"
#include "ub_sdk/platform/cpu_caps.h"
#include "ub_sdk/platform/encoding.h"

#define UTILS_UNUSED_ARG(x) ((void)x)

/* Peripheral register (memory) access macros */
#define REG8(addr)  *((volatile unsigned char *)(addr))
#define REG16(addr) *((volatile unsigned short *)(addr))
#define REG32(addr) *((volatile unsigned long *)(addr))

#if CONFIG_HW_PRESENT_EN
#define SET8(x_, y_)  (REG8(x_) = y_)
#define SET16(x_, y_) (REG16(x_) = y_)
#define SET32(x_, y_) (REG32(x_) = y_)
#define GET8(x_)      (REG8(x_))
#define GET16(x_)     (REG16(x_))
#define GET32(x_)     (REG32(x_))
#else
#define SET8(x_, y_)  (UTILS_UNUSED_ARG((x_)), UTILS_UNUSED_ARG((y_)))
#define SET16(x_, y_) (UTILS_UNUSED_ARG((x_)), UTILS_UNUSED_ARG((y_)))
#define SET32(x_, y_) (UTILS_UNUSED_ARG((x_)), UTILS_UNUSED_ARG((y_)))
#define GET8(x_)      (0)
#define GET16(x_)     (0)
#define GET32(x_)     (0)
#endif

/**
 * @brief Macro to convert time in microseconds to clock ticks based on CPU
 * clock frequency.
 *
 * @param us Time in microseconds to convert to clock ticks.
 * @return The equivalent number of clock ticks.
 */
#define UTILS_US_TO_CPU_TICKS(us) ((us) * CPU_CLOCK_FREQ_MHZ)

/**
 * @brief Macro to convert clock ticks to microseconds.
 *
 * @param ticks CPU clock ticks.
 * @return The equivalent number of microseconds.
 */
#define UTILS_CPU_TICKS_TO_US(ticks) ((ticks) / CPU_CLOCK_FREQ_MHZ)

/**
 * @brief Macro to convert clock ticks to milliseconds.
 *
 * @param ticks CPU clock ticks.
 * @return The equivalent number of milliseconds.
 */
#define UTILS_CPU_TICKS_TO_MS(ticks) ((ticks) / (CPU_CLOCK_FREQ_MHZ * 1000))

/**
 * @brief Returns the current CPU tick count in clock cycles.
 */
#define UTILS_CPU_TICK() rdcycle()

/**
 * @brief Returns the current CPU tick count in microseconds.
 */
#define UTILS_CPU_TICK_US() UTILS_CPU_TICKS_TO_US(rdcycle())

/**
 * @brief Returns the current CPU tick count in milliseconds.
 */
#define UTILS_CPU_TICK_MS() UTILS_CPU_TICKS_TO_MS(rdcycle())

/**
 * @brief NOP operation
 */
void cpu_nop();

/**
 * @brief 
 * @param cycles 

 */
void cpu_delay_cycles(uint32_t cycles);

/**
 * @brief Delay for @p duration microseconds
 *
 * @param duration in microseconds
 */
void cpu_delay_us(uint32_t duration);

#endif /* CPU_UTIL_H */
