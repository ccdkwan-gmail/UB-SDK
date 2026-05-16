#include "app_intr.h"
#include "ub_sdk/hal/dmac_hal.h"

#include "ub_sdk/platform/cpu_isr.h"

void app_init_intr()
{
	dmac_hal_init(true);
}