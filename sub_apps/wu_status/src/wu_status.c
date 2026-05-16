#include "ub_sdk/wlan/wlan_defs.h"
#include "ub_sdk/wu_status.h"
#include "ub_sdk/flash.h"

#include "ub_sdk/gpio.h"

#include "ub_sdk/bsp.h"

#include "ub_sdk/ub_spi_ctrl.h"
#include "ub_sdk/soc/soc_blks.h"

#include "ub_sdk/ub_partition.h"

#include "ub_sdk/debug/dbglvl.h"
#define DBGLOG_LEVEL CONFIG_DBGLVL_WU_STATUS
#define BLOCK        "WU STATUS"
#include "ub_sdk/debug/dbglog.h"

static flash_wu_status_t wu_status = { 0 };

#ifndef SOC_BLK_FSPI
extern spi_handle_t spi_winbond_handle;
#endif /* SOC_BLK_FSPI */

/* DMEM getters */

flash_wu_status_t *wu_get_status()
{
	return &wu_status;
}

uint8_t wu_get_oper_mode()
{
	return wu_status.oper_mode;
}

uint8_t wu_get_sta_oper_mode()
{
	return wu_status.oper_mode_station;
}

uint8_t wu_get_crc8()
{
	return wu_status.crc8;
}

/* DMEM setters - probably shouldnt use them since */

void wu_set_status(flash_wu_status_t _wu_status)
{
	memcpy(&wu_status, &_wu_status, sizeof(flash_wu_status_t));
}

void wu_set_oper_mode(uint8_t _oper_mode)
{
	wu_status.oper_mode = _oper_mode;
}

void wu_set_sta_oper_mode(enum wlan_station_mode _oper_mode_sta)
{
	wu_status.oper_mode_station = _oper_mode_sta;
}

void wu_set_crc8(uint8_t crc8)
{
	wu_status.crc8 = crc8;
}

bool wu_crc8_is_valid()
{
	return wu_get_crc8() ==
	       flash_calculate_crc8((uint8_t *)&wu_status,
	                            sizeof(flash_wu_status_t) - 1);
}

/* flash read wu_status*/
void wu_flash_read_status()
{
#ifndef SOC_BLK_FSPI
#if CONFIG_SPI_CTRL_EN
	/* Acquire SPI bus */
	bool _ret = spi_ctrl_acquire(&spi_winbond_handle);
	if (!_ret) {
		// ToDo: Handle this case properly
		DBGLOG_WARNING("wu_flash_read_status: spi_ctrl_acquire() failed!\n");
	}
#endif
#endif /* SOC_BLK_FSPI */

	flash_init();

	flash_user_read(partition_get_user_data()->header_addr, (uint8_t *)&wu_status,
	                sizeof(flash_wu_status_t));

	DBGLOG_HEXDUMP_VERBOSE((uint8_t *)&wu_status, sizeof(flash_wu_status_t));
	/* todo verify crc8 */

#ifndef SOC_BLK_FSPI
#if CONFIG_SPI_CTRL_EN
	/* Release SPI bus */
	spi_ctrl_release(&spi_winbond_handle);
#endif
#endif /* SOC_BLK_FSPI */
}

/* flash write wu_status */
void wu_flash_write()
{
#ifndef SOC_BLK_FSPI
#if CONFIG_SPI_CTRL_EN
	/* Acquire SPI bus */
	bool _ret = spi_ctrl_acquire(&spi_winbond_handle);
	if (!_ret) {
		// ToDo: Handle this case properly
		DBGLOG_WARNING("wu_flash_write: spi_ctrl_acquire() failed!\n");
	}
#endif
#endif /* SOC_BLK_FSPI */

	flash_init();

	/* Recalculate new crc8 */
	wu_set_crc8(flash_calculate_crc8((uint8_t *)&wu_status,
	                                 sizeof(flash_wu_status_t) - 1));

	ub_err_t err_t =
		flash_user_write(partition_get_user_data()->header_addr,
	                     (uint8_t *)&wu_status, sizeof(flash_wu_status_t));

#ifndef SOC_BLK_FSPI
#if CONFIG_SPI_CTRL_EN
	/* Release SPI bus */
	spi_ctrl_release(&spi_winbond_handle);
#endif
#endif /* SOC_BLK_FSPI */
}

void wu_flash_set_station_mode(enum wlan_station_mode oper_mode_sta)
{
	if ((wu_get_oper_mode() != WLAN_ROLE_STATION) ||
	    (wu_get_sta_oper_mode() != oper_mode_sta)) {
		/* only rewrite if different */
		wu_set_oper_mode(WLAN_ROLE_STATION);
		wu_set_sta_oper_mode(oper_mode_sta);

		wu_flash_write();
	}
}

void wu_flash_set_ap_mode()
{
	if (wu_get_oper_mode() != WLAN_ROLE_AP) {
		/* only rewrite if different */
		wu_set_oper_mode(WLAN_ROLE_AP);
		wu_flash_write();
	}
}
