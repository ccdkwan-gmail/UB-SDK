INCLUDE rmem_common.ld

dmem_lwip_pools_bss_end = DEFINED(_dram_lwip_pools_bss_end) ? _dram_lwip_pools_bss_end : 0;
dmem_lwip_pools_bss_start = DEFINED(_dram_lwip_pools_bss_start) ? _dram_lwip_pools_bss_start : 0;

SECTIONS
{
	.rmem_rom (NOLOAD) :
	{
		KEEP(*(.rmem_rom))

	 } > rmem_rom

	.rmem_cal (NOLOAD) :
	{
		KEEP(*(.rmem_cal))

	 } > rmem_cal

	.rmem_bl (NOLOAD) :
	{
		KEEP(*(.rmem_bl))

	 } > rmem_bl

	rmem_lwip_start = ORIGIN(rmem_lwip);

    .rmem.lwip_pools (NOLOAD): ALIGN(4) {
        rmem_lwip_pools_start = .;
        . = . + (dmem_lwip_pools_bss_end - dmem_lwip_pools_bss_start);
        rmem_lwip_pools_end = .;
    } > rmem_lwip

    .rmem.lwip_data (NOLOAD): ALIGN(4) {
        rmem_lwip_data_start = .;
        . = . + (dmem_lwip_data_end - dmem_lwip_data_start);
        rmem_lwip_data_end = .;
    } > rmem_lwip

    .rmem.lwip_bss (NOLOAD): ALIGN(4) {
        rmem_lwip_bss_start = .;
        . = . + (dmem_lwip_bss_end - dmem_lwip_bss_start);
        rmem_lwip_bss_end = .;
    } > rmem_lwip

    rmem_lwip_end = ABSOLUTE(.);

    rmem_lwip_ld_len = rmem_lwip_end - rmem_lwip_start;

	.rmem_app (NOLOAD): ALIGN(4)
	{
		KEEP(*(.rmem_app))
	} > rmem_app

	.rmem_fw (NOLOAD) :
	{
		KEEP(*(.rmem_fw))

	} > rmem_fw
}
