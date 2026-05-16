INCLUDE common.ld

_dbg_assist_stack_size = 0;
_stack_size = 4096;

ENTRY (_start)

SECTIONS
{
	/* Vectors & entry point */
	.iram.vectors :
	{
		. = ALIGN(4);

		_init_start = ABSOLUTE(.);

		KEEP(*(.vectors*))
		*(.text.init)
		*(.text.entry)

		. = ALIGN(16);

		_init_end = ABSOLUTE(.);

	} > iram_seg

	/* IRAM BL */
	.iram.bl.text :
	{
		_iram_bl_text_start = ABSOLUTE(.);


		_iram_bl_text_end = ABSOLUTE(.);

	} > iram_seg

	/* IRAM COMMON */
	. = _iram_bl_text_end;

	.iram.common.text :
	{
		_iram_common_text_start = ABSOLUTE(.);

		_iram_common_gcc_text_start = ABSOLUTE(.);
		*gcc*:*(.text .text.*)
		_iram_common_gcc_text_end = ABSOLUTE(.);

		_iram_common_ub_lwipcore_text_start = ABSOLUTE(.);
		*libub_lwipcore.a:(.text .text.*)
		*libub_lwipcore.a:(.rom.text.keep.*)
		_iram_common_ub_lwipcore_text_end = ABSOLUTE(.);

		_iram_common_QPC_LIB_text_start = ABSOLUTE(.);
		*libQPC_LIB.a:(.text .text.*)
		*libQPC_LIB.a:(.rom.text.keep.*)
		_iram_common_QPC_LIB_text_end = ABSOLUTE(.);

		_iram_common_text_end = ABSOLUTE(.);

	} > iram_seg

	/* IRAM wifi stack */
	.iram.wifi_stack.text :
	{
		_iram_wifi_stack_text_start = ABSOLUTE(.);

		_iram_wifi_stack_text_end = ABSOLUTE(.);

	} > iram_seg

	/* IRAM APP */
	.iram.app.text :
	{
		_iram_app_text_start = ABSOLUTE(.);

		_iram_app_ui_wifi_text_start = ABSOLUTE(.);
		*libui_wifi.a:(.text .text.*)
		*libui_wifi.a:(.rom.text.keep.*)
		_iram_app_ui_wifi_text_end = ABSOLUTE(.);

		_iram_app_ui_wlan_text_start = ABSOLUTE(.);
		*libui_wlan.a:(.text .text.*)
		*libui_wlan.a:(.rom.text.keep.*)
		_iram_app_ui_wlan_text_end = ABSOLUTE(.);

		_iram_app_ui_power_text_start = ABSOLUTE(.);
		*libui_power.a:(.text .text.*)
		*libui_power.a:(.rom.text.keep.*)
		_iram_app_ui_power_text_end = ABSOLUTE(.);

		_iram_app_ui_network_text_start = ABSOLUTE(.);
		*libui_network.a:(.text .text.*)
		*libui_network.a:(.rom.text.keep.*)
		_iram_app_ui_network_text_end = ABSOLUTE(.);

		_iram_app_wu_status_text_start = ABSOLUTE(.);
		*libwu_status.a:(.text .text.*)
		*libwu_status.a:(.rom.text.keep.*)
		_iram_app_wu_status_text_end = ABSOLUTE(.);

		_iram_app_sta_provisioning_text_start = ABSOLUTE(.);
		*libsta_provisioning.a:(.text .text.*)
		*libsta_provisioning.a:(.rom.text.keep.*)
		_iram_app_sta_provisioning_text_end = ABSOLUTE(.);

		_iram_app_sub_apps_text_start = ABSOLUTE(.);
		*libsub_apps.a:(.text .text.*)
		*libsub_apps.a:(.rom.text.keep.*)
		_iram_app_sub_apps_text_end = ABSOLUTE(.);

		_iram_app_text_end = ABSOLUTE(.);

	} > iram_seg

	/* IRAM user app */
	.iram.user_app.text :
	{
		_iram_user_app_text_start = ABSOLUTE(.);

		_iram_user_app_dev_app_text_start = ABSOLUTE(.);
		*libdev_app.a:(.text .text.*)
		_iram_user_app_dev_app_text_end = ABSOLUTE(.);


		_iram_user_app_text_end = ABSOLUTE(.);

	} > iram_seg

	/* IRAM fpga */
	.iram.fpga.text :
	{
		_iram_fpga_text_start = ABSOLUTE(.);


		_iram_fpga_text_end = ABSOLUTE(.);

	} > iram_seg

	/* IRAM tb */
	.iram.tb.text :
	{
		_iram_tb_text_start = ABSOLUTE(.);


		_iram_tb_text_end = ABSOLUTE(.);

	} > iram_seg

	/* IRAM others */
	.iram.other.text :
	{
		_iram_other_text_start = ABSOLUTE(.);

		*(.text .text.* .eh_frame .eh_frame*)
		. = ALIGN(16);

		_iram_other_text_end = ABSOLUTE(.);

	} > iram_seg

	/* DRAM section */
	_dram_data_start = ORIGIN(dram_seg);

	/* DRAM stack */
	.dram.stack (NOLOAD): ALIGN(4) {
		. = ABSOLUTE(.);
		. =  . + _dbg_assist_stack_size;

		/* reserved for dbg assist if enabled, _stack_end marks actual stack end of the app */
		_stack_end = ABSOLUTE(.);
		. =  . + _stack_size;
		. = ALIGN(4);
		stack =  . ;
		_stack =  . ;
	} > dram_seg 
	__stack_start = ABSOLUTE(.);

	PROVIDE( __bss_start = ABSOLUTE(.) );

	/* DRAM BL BSS */
	.dram.bl.bss (NOLOAD):
	{
		_bss_start = ABSOLUTE(.);
		_bss_bl_start = ABSOLUTE(.);


		_bss_bl_end = ABSOLUTE(.);

	} > dram_seg

	/* DRAM RETAINED BSS */
	.dram.retained.bss (NOLOAD):
	{
		_bss_retained_start = ABSOLUTE(.);

		*(.retained_mac80211_data_bss) 
		*(.retained_lwip_data_bss) 

		_bss_retained_end = ABSOLUTE(.);

	} > dram_seg

	/* retained lwip bss */
	.dram.lwip.bss (NOLOAD): 
	{

		_dram_lwip_bss_start = ABSOLUTE(.);

		*libub_lwipcore.a:*netif*(.bss .bss.* .sbss .sbss.* .shbss)
		*libub_lwipcore.a:*etharp*(.bss .bss.* .sbss .sbss.* .shbss)
		*libub_lwipcore.a:*ipv4*(.bss .bss.* .sbss .sbss.* .shbss)
		*libub_lwipcore.a:*udp*(.bss .bss.* .sbss .sbss.* .shbss)
		*libub_lwipcore.a:*dhcp*(.bss .bss.* .sbss .sbss.* .shbss)
		*libub_lwipcore.a:*tcp*(.bss .bss.* .sbss .sbss.* .shbss)

		_dram_lwip_bss_end = ABSOLUTE(.);

	} > dram_seg

	/* retained lwip pools bss */
	.dram.lwip_pools_bss (NOLOAD): 
	{

		_dram_lwip_pools_bss_start = ABSOLUTE(.);

		*(.lwip.pools)

		_dram_lwip_pools_bss_end = ABSOLUTE(.);


	} > dram_seg

	/* DRAM COMMON BSS */
	.dram.common.bss (NOLOAD):
	{
		_bss_common_start = ABSOLUTE(.);

		_dram_common_gcc_bss_start = ABSOLUTE(.);
		*gcc*:*(.bss .bss.* .sbss .sbss.* .shbss)
		_dram_common_gcc_bss_end = ABSOLUTE(.);

		/* ram common bss */
		_dram_common_ub_lwipcore_bss_start = ABSOLUTE(.);
		*libub_lwipcore.a:(.bss .bss.* .sbss .sbss.* .shbss)
		_dram_common_ub_lwipcore_bss_end = ABSOLUTE(.);

		_dram_common_QPC_LIB_bss_start = ABSOLUTE(.);
		*libQPC_LIB.a:(.bss .bss.* .sbss .sbss.* .shbss)
		_dram_common_QPC_LIB_bss_end = ABSOLUTE(.);


		_bss_common_end = ABSOLUTE(.);

	} > dram_seg

	/* DRAM wifi stack BSS */
	.dram.wifi_stack.bss (NOLOAD):
	{
		_bss_wifi_stack_start = ABSOLUTE(.);

		_bss_wifi_stack_end = ABSOLUTE(.);

	} > dram_seg

	/* DRAM APP BSS */
	.dram.app.bss (NOLOAD):
	{
		_bss_app_start = ABSOLUTE(.);

		_dram_app_ui_wifi_bss_start = ABSOLUTE(.);
		*libui_wifi.a:(.bss .bss.* .sbss .sbss.* .shbss)
		_dram_app_ui_wifi_bss_end = ABSOLUTE(.);

		_dram_app_ui_wlan_bss_start = ABSOLUTE(.);
		*libui_wlan.a:(.bss .bss.* .sbss .sbss.* .shbss)
		_dram_app_ui_wlan_bss_end = ABSOLUTE(.);

		_dram_app_ui_power_bss_start = ABSOLUTE(.);
		*libui_power.a:(.bss .bss.* .sbss .sbss.* .shbss)
		_dram_app_ui_power_bss_end = ABSOLUTE(.);

		_dram_app_ui_network_bss_start = ABSOLUTE(.);
		*libui_network.a:(.bss .bss.* .sbss .sbss.* .shbss)
		_dram_app_ui_network_bss_end = ABSOLUTE(.);

		_dram_app_wu_status_bss_start = ABSOLUTE(.);
		*libwu_status.a:(.bss .bss.* .sbss .sbss.* .shbss)
		_dram_app_wu_status_bss_end = ABSOLUTE(.);

		_dram_app_sta_provisioning_bss_start = ABSOLUTE(.);
		*libsta_provisioning.a:(.bss .bss.* .sbss .sbss.* .shbss)
		_dram_app_sta_provisioning_bss_end = ABSOLUTE(.);

		_dram_app_sub_apps_bss_start = ABSOLUTE(.);
		*libsub_apps.a:(.bss .bss.* .sbss .sbss.* .shbss)
		_dram_app_sub_apps_bss_end = ABSOLUTE(.);

		_bss_app_end = ABSOLUTE(.);

	} > dram_seg

	/* DRAM tb BSS */
	.dram.tb.bss (NOLOAD):
	{
		_bss_tb_start = ABSOLUTE(.);

		_bss_tb_end = ABSOLUTE(.);

	} > dram_seg

	/* DRAM fpga BSS */
	.dram.fpga.bss (NOLOAD):
	{
		_bss_fpga_start = ABSOLUTE(.);

		_bss_fpga_end = ABSOLUTE(.);

	} > dram_seg

	/* DRAM OTHER BSS */
	.dram.other.bss (NOLOAD):
	{
		_bss_other_start = ABSOLUTE(.);

		*(.bss .bss.* .sbss .sbss.* .shbss)

		. = ALIGN(16);

		_bss_other_end = ABSOLUTE(.);
		_bss_end = ABSOLUTE(.);

	} > dram_seg

	_data_start = ABSOLUTE(.);

	/* BL DRAM */
	.dram.bl.data :
	{
		_bl_data_start = ABSOLUTE(.);

		_bl_data_end = ABSOLUTE(.);

	} > dram_seg

	/* retained lwip data */
	.dram.lwip.data : 
	{

		_dram_lwip_rwdata_start = ABSOLUTE(.);

		*libub_lwipcore.a:*netif*(.data .data.* .sdata .sdata.* .tohost .tohost.*)
		*libub_lwipcore.a:*etharp*(.data .data.* .sdata .sdata.* .tohost .tohost.*)
		*libub_lwipcore.a:*ipv4*(.data .data.* .sdata .sdata.* .tohost .tohost.*)
		*libub_lwipcore.a:*udp*(.data .data.* .sdata .sdata.* .tohost .tohost.*)
		*libub_lwipcore.a:*dhcp*(.data .data.* .sdata .sdata.* .tohost .tohost.*)
		*libub_lwipcore.a:*tcp*(.data .data.* .sdata .sdata.* .tohost .tohost.*)

		_dram_lwip_rwdata_end = ABSOLUTE(.);


	} > dram_seg

	/* COMMON DRAM */
	.dram.common.data :
	{
		_common_data_start = ABSOLUTE(.);

		_dram_common_gcc_data_start = ABSOLUTE(.);
		*gcc*:*(.data .data.* .sdata .sdata.* .tohost .tohost.* .rodata .srodata .rodata.* .srodata.* .eh_frame .eh_frame.*)
		_dram_common_gcc_data_end = ABSOLUTE(.);

		/* ram data */
		_dram_common_ub_lwipcore_data_start = ABSOLUTE(.);
		*libub_lwipcore.a:(.rodata .srodata .rodata.* .srodata.* .data .data.* .sdata .sdata.* .tohost .tohost.*)
		*libub_lwipcore.a:(.rom.ro.keep.*)
		_dram_common_ub_lwipcore_data_end = ABSOLUTE(.);

		_dram_common_QPC_LIB_data_start = ABSOLUTE(.);
		*libQPC_LIB.a:(.rodata .srodata .rodata.* .srodata.* .data .data.* .sdata .sdata.* .tohost .tohost.*)
		*libQPC_LIB.a:(.rom.ro.keep.*)
		_dram_common_QPC_LIB_data_end = ABSOLUTE(.);

		__global_pointer$ = . + 0x800;
		*(.rodata.fast.*)

		_common_data_end = ABSOLUTE(.);

	} > dram_seg

	/* wifi stack DRAM */
	.dram.wifi_stack.data :
	{
		_wifi_stack_data_start = ABSOLUTE(.);


		_wifi_stack_data_end = ABSOLUTE(.);

	} > dram_seg

	/* APP DRAM */
	.dram.app.data :
	{
		_app_data_start = ABSOLUTE(.);

		_dram_app_ui_wifi_data_start = ABSOLUTE(.);
		*libui_wifi.a:(.rodata .srodata .rodata.* .srodata.* .data .data.* .sdata .sdata.* .tohost .tohost.*)
		*libui_wifi.a:(.rom.ro.keep.*)
		_dram_app_ui_wifi_data_end = ABSOLUTE(.);

		_dram_app_ui_wlan_data_start = ABSOLUTE(.);
		*libui_wlan.a:(.rodata .srodata .rodata.* .srodata.* .data .data.* .sdata .sdata.* .tohost .tohost.*)
		*libui_wlan.a:(.rom.ro.keep.*)
		_dram_app_ui_wlan_data_end = ABSOLUTE(.);

		_dram_app_ui_power_data_start = ABSOLUTE(.);
		*libui_power.a:(.rodata .srodata .rodata.* .srodata.* .data .data.* .sdata .sdata.* .tohost .tohost.*)
		*libui_power.a:(.rom.ro.keep.*)
		_dram_app_ui_power_data_end = ABSOLUTE(.);

		_dram_app_ui_network_data_start = ABSOLUTE(.);
		*libui_network.a:(.rodata .srodata .rodata.* .srodata.* .data .data.* .sdata .sdata.* .tohost .tohost.*)
		*libui_network.a:(.rom.ro.keep.*)
		_dram_app_ui_network_data_end = ABSOLUTE(.);

		_dram_app_wu_status_data_start = ABSOLUTE(.);
		*libwu_status.a:(.rodata .srodata .rodata.* .srodata.* .data .data.* .sdata .sdata.* .tohost .tohost.*)
		*libwu_status.a:(.rom.ro.keep.*)
		_dram_app_wu_status_data_end = ABSOLUTE(.);

		_dram_app_sta_provisioning_data_start = ABSOLUTE(.);
		*libsta_provisioning.a:(.rodata .srodata .rodata.* .srodata.* .data .data.* .sdata .sdata.* .tohost .tohost.*)
		*libsta_provisioning.a:(.rom.ro.keep.*)
		_dram_app_sta_provisioning_data_end = ABSOLUTE(.);

		_dram_app_sub_apps_data_start = ABSOLUTE(.);
		*libsub_apps.a:(.rodata .srodata .rodata.* .srodata.* .data .data.* .sdata .sdata.* .tohost .tohost.*)
		*libsub_apps.a:(.rom.ro.keep.*)
		_dram_app_sub_apps_data_end = ABSOLUTE(.);


		_app_data_end = ABSOLUTE(.);

	} > dram_seg

	/* TB DRAM */
	.dram.tb.data :
	{
		_tb_data_start = ABSOLUTE(.);


		_tb_data_end = ABSOLUTE(.);

	} > dram_seg

	/* fpga DRAM */
	.dram.fpga.data :
	{
		_fpga_data_start = ABSOLUTE(.);


		_fpga_data_end = ABSOLUTE(.);

	} > dram_seg

	/* Other DRAM */
	.dram.other.data :
	{
		_other_data_start = ABSOLUTE(.);

		 *(.rodata .srodata .rodata.* .srodata.* .data .data.* .sdata .sdata.* .tohost .tohost.* .rom.ro.keep.*)

		. = ALIGN(16);

		_other_data_end = ABSOLUTE(.);

	} > dram_seg

	/* CRC section */
	.dram.crc.data :
	{
		. = ALIGN(16);

		/* Add 8  bytes for padding and crc */
		. =  . + 8;

		_dram_data_end = .;

	} > dram_seg 

	_dram_data_len = _dram_data_end - _dram_data_start;

	.flash (NOLOAD):
	{
		. = ORIGIN(flash_seg);
		_flash_data_start = ABSOLUTE(.);

		. = ABSOLUTE(.) + (_dram_data_end - _data_start  + _iram_other_text_end - ORIGIN(iram_seg));

		_flash_data_end = ABSOLUTE(.);

	} > flash_seg

	.stab  0 (NOLOAD) :
	{
		 *(.stab*) 
	}

	.stabstr  0 (NOLOAD) :
	{
		 *(.stabstr*) 
	}

	/* Discarding these section after linking so they are not loaded when sourcing */
	/DISCARD/ : { *(.iram.xip.text) }
	/DISCARD/ : { *(.dram.xip.data) }

	_end = .;
}
