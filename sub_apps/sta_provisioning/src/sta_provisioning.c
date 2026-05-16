
#include "ub_sdk/sta_provisioning.h"

#include "ub_sdk/config/active_config.h"

#include "ub_sdk/gpio.h"
#include "ub_sdk/pinmux/ub_pinmux.h"
#include "ub_sdk/platform/cpu_isr.h"
#include "ub_sdk/flash.h"
#include "ub_sdk/ub_device.h"

#if CONFIG_PROVISION_EN

static void _prov_ctrl_intr()
{
	flash_switch_apps();
}

void sta_provisioning_ctrl_intr_init()
{
	/* btn is connected to gpio 11 */
	gpio_init();
	/*set pin as input*/
	pmux_gpio_conf(GPIO_PIN_11, GPIO_MODE_INPUT);
	gpio_mode_set(GPIO_PIN_11, GPIO_MODE_INPUT);

	/* Enable GPIO11 interrupt to switch between AP/STA modes */
	gpio_intr_enable(GPIO_PIN_11, GPIO_TRIG_EDGE_RISE, _prov_ctrl_intr);

	cpu_enable_intr(CPU_INTR_GPIO);
}

#endif /* CONFIG_PROVISION_EN */