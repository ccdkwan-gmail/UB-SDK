OUTPUT_ARCH(riscv)

INCLUDE RAM/memory_specs.ld
INCLUDE ROM/memory_specs.ld

SEARCH_DIR(.)
__DYNAMIC  =  0;

INCLUDE partition.ld

/* compatibility_offset: to be removed when rom 3.1 is stable with latest bitfile */
compatibility_offset = DEFINED(compatibility_offset) ? compatibility_offset : 0;

MEMORY
{
    /* ROM */
    irom_seg    : ORIGIN = ROM_IMEM_ORIGIN,                                                             LENGTH = ROM_IMEM_LENGTH
    drom_seg    : ORIGIN = ROM_DMEM_ORIGIN,                                                             LENGTH = ROM_DMEM_LENGTH

    /* RAM */
    iram_seg    : ORIGIN = RAM_IMEM_ORIGIN + iram_loader_size,                                          LENGTH = RAM_IMEM_LENGTH - iram_loader_size
    dram_seg    : ORIGIN = RAM_DMEM_ORIGIN + compatibility_offset + rom_dram_size + dram_loader_size,   LENGTH = RAM_DMEM_LENGTH - compatibility_offset - rom_dram_size - dram_loader_size

    flash_seg   : ORIGIN = 0x000A0000,                                                                  LENGTH = RAM_IMEM_LENGTH + RAM_DMEM_LENGTH
}
