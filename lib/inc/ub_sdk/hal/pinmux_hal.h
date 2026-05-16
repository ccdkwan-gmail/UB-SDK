#ifndef PINMUX_HAL_H
#define PINMUX_HAL_H

#include "ub_sdk/platform/common.h"

#include "ub_sdk/soc/pinmux/pinmux_caps.h"
#include "ub_sdk/soc/pinmux/pinmux_types.h"

/**
 * @brief This function sets the IO mode and peripheral mode to the specified
 *      multiplexed pin number pmux_pin.
 *
 * @param pin Muxxed pin number (one of PMUX_PIN_*)
 * @param io_mode I/O mode (one of PMUX_IO_MODE_*)
 * @param per_mode Peripheral mode (one of PMUX_LL_*_PER*)
 */
void pmux_hal_pinmode(pmux_pin_t pin, pmux_io_mode_t io_mode,
                      pmux_per_mode_t per_mode);

#endif /* PINMUX_HAL_H */
