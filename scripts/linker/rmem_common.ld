OUTPUT_ARCH(riscv)

INCLUDE RAM/memory_specs.ld
INCLUDE ROM/memory_specs.ld

dmem_lwip_bss_end = DEFINED(_dram_lwip_bss_end) ? _dram_lwip_bss_end : 0;
dmem_lwip_bss_start = DEFINED(_dram_lwip_bss_start) ? _dram_lwip_bss_start : 0;
dmem_lwip_data_end = DEFINED(_dram_lwip_rwdata_end) ? _dram_lwip_rwdata_end : 0;
dmem_lwip_data_start = DEFINED(_dram_lwip_rwdata_start) ? _dram_lwip_rwdata_start : 0;

MEMORY
{
    rmem_rom        : ORIGIN = RMEM_ROM_ORIGIN,		LENGTH = RMEM_ROM_LENGTH

    rmem_cal        : ORIGIN = RMEM_CAL_ORIGIN,		LENGTH = RMEM_CAL_LENGTH

    rmem_bl         : ORIGIN = RMEM_BL_ORIGIN,		LENGTH = RMEM_BL_LENGTH

    rmem_lwip       : ORIGIN = RMEM_FW_LWIP_ORIGIN,	LENGTH =  RMEM_FW_LWIP_LENGTH 

    rmem_fw         : ORIGIN = RMEM_FW_ORIGIN,		LENGTH = RMEM_FW_LENGTH

    rmem_app        : ORIGIN = RMEM_APP_ORIGIN,		LENGTH = RMEM_APP_LENGTH
}
