#include "ub_sdk/usr_init.h"
#include "ub_sdk/config/active_config.h"
#include "ub_sdk/ub_mac.h"

#if CONFIG_NETWORK_EN
#include "ub_sdk/ub_network.h"
#endif /* CONFIG_NETWORK_EN */

#if CONFIG_TRAFFIC_GEN_EN
#include "ub_sdk/ub_traffic_gen.h"
#endif /* CONFIG_TRAFFIC_GEN_EN */

#if dot11FineTimingMsmtInitActivated
#include "ub_sdk/ub_ftm.h"
#endif /* dot11FineTimingMsmtInitActivated */

#if CONFIG_OWE_EN
#include "ub_sdk/ub_owe.h"
#endif /* CONFIG_OWE_EN */

#if CONFIG_DPP_EN
#include "ub_sdk/ub_dpp.h"
#endif /* CONFIG_DPP_EN */

#if CONFIG_WPS_EN
#include "ub_sdk/ub_wps_enrollee.h"
#include "ub_sdk/ub_wps_registrar.h"
#endif /* CONFIG_WPS_EN */

#if CONFIG_NETWORK_EN

__attribute__((weak)) void usr_network_config_init()
{
	ub_network_config_t _conf = { 0 };

#if CONFIG_NETWORK_DHCPS_EN /* server */
	_conf.ip_mode               = NET_CONFIG_SERVER;
	_conf.server_config.ipaddr  = network_u32_to_addr(179, 16, 10, 1);
	_conf.server_config.netmask = network_u32_to_addr(255, 255, 255, 0);
	_conf.server_config.gw      = _conf.server_config.ipaddr;

	network_config_init(&_conf, (ub_network_init_f)&ub_dhcps_init);

#else /* !CONFIG_NETWORK_DHCPS_EN */

/* allow DHCPS and DHCP to be simultaneously enabled */
#if CONFIG_NETWORK_DHCP_EN && CONFIG_NETWORK_AUTOIP_EN /* dhcp_autoip */

	_conf.ip_mode = NET_CONFIG_CLIENT_DHCP_AUTOIP;
	network_config_init(&_conf, (ub_network_init_f)&ub_dhcp_autoip_init);

#elif CONFIG_NETWORK_DHCP_EN /* dhcp */

	_conf.ip_mode = NET_CONFIG_CLIENT_DHCP;
	network_config_init(&_conf, (ub_network_init_f)&ub_dhcp_init);

#elif CONFIG_NETWORK_AUTOIP_EN /* autoip */

	_conf.ip_mode = NET_CONFIG_CLIENT_AUTOIP;
	network_config_init(&_conf, (ub_network_init_f)&ub_autoip_init);

#else /* static */

	_conf.ip_mode = NET_CONFIG_CLIENT_STATIC;
	network_config_init(&_conf, (ub_network_init_f)&ub_autoip_init);

#endif
#endif /* CONFIG_NETWORK_DHCPS_EN */
}

#endif /* CONFIG_NETWORK_EN */

void usr_traffic_layer_init()
{
#if CONFIG_NETWORK_EN
	usr_network_config_init();
#endif /* CONFIG_NETWORK_EN */
}

static void usr_mac_init_sta()
{
#if CONFIG_TRAFFIC_GEN_EN
	traffic_gen_feature_enable();
#endif /* CONFIG_TRAFFIC_GEN_EN */

#if dot11FineTimingMsmtInitActivated
	ftm_feature_enable();
#endif /* dot11FineTimingMsmtInitActivated */

#if CONFIG_OWE_EN
	owe_feature_enable();
#endif /* CONFIG_OWE_EN */

#if CONFIG_DPP_EN
	dpp_feature_enable();
#endif /* CONFIG_DPP_EN */

#if CONFIG_WPS_EN
	wps_enrollee_enable();
#endif /* CONFIG_WPS_EN */
}

static void usr_mac_init_ap()
{
#if CONFIG_WPS_EN
	wps_registrar_enable();
#endif /* CONFIG_WPS_EN */
}

__attribute__((weak)) void usr_ft_init()
{
#if CONFIG_NETWORK_DHCPS_EN /* server */
	usr_mac_init_ap();
#endif

#if CONFIG_NETWORK_DHCP_EN /* CONFIG_NETWORK_DHCPS_EN */
	usr_mac_init_sta();
#endif /* CONFIG_NETWORK_DHCPS_EN */
}

void usr_init()
{
	usr_traffic_layer_init();
	usr_ft_init();
}