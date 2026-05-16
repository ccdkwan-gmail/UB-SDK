#ifndef UB_PRINTF_SW_H
#define UB_PRINTF_SW_H

#include "ub_sdk/gpio.h"

/**
 * @brief Initializes software printf over a GPIO port (Tx only).
 *
 * @param pin GPIO pin number.
 * @param baud_rate Baud rate.
 *
 * @note Buffering is enabled by default.
 */
void ub_printf_sw_init(gpio_pin_t pin, uint32_t baud_rate);

/**
 * @brief Enables buffering characters into the FIFO.
 *
 */
void ub_printf_sw_buffer_enable();

/**
 * @brief Disables buffering characters into the FIFO.
 * Characters will be pushed to the GPIO port directly.
 *
 */
void ub_printf_sw_buffer_disable();

/**
 * @brief Flushes all buffered characters into the FIFO to the GPIO port.
 *
 */
void ub_printf_sw_flush();

/**
 * @brief Checks whether software printf is initialized.
 * 
 * @return true If software printf is initialized
 * @return false If software printf is not initialized
 */
bool ub_printf_sw_is_initialized();

#endif /* UB_PRINTF_SW_H */
