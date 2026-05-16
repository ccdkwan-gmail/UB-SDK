#ifndef WPS_OPTION_H
#define WPS_OPTION_H

#include "ub_sdk/config/active_config.h"

/* #### Options Configuration Check, Don't touch below, leads to unexpected
 * behavior ####*/

#if CONFIG_WPS_EN

#if !(CONFIG_WPS_OPT_CONF_METHOD_PIN_EN ^ CONFIG_WPS_OPT_CONF_METHOD_PBC_EN)
#error \
	"WPS: Can't disable/enable PBC & PIN at the same time, --not supported yet"
#endif

#endif /* CONFIG_WPS_EN */

#endif /* WPS_OPTION_H */
