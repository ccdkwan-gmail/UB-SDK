INCLUDE RAM/memory_specs.ld
INCLUDE memory_addr.ld

dmem_rom_rw_length = (DEFINED(dmem_rom_rw_length) ? dmem_rom_rw_length : 0);
imem_ram_bl_length = (DEFINED(imem_ram_bl_length) ? imem_ram_bl_length : DEFINED(imem_ram_length) ? imem_ram_length : 0);
dmem_ram_offset = (DEFINED(dmem_ram_utils_length) ? dmem_ram_utils_length : DEFINED(dmem_ram_length) ? dmem_ram_length : 0);

MEMORY
{
    /* IRAM */
    imem_ram        : ORIGIN = RAM_IMEM_ORIGIN + imem_ram_bl_length + imem_ram_entry_length     , LENGTH = RAM_IMEM_LENGTH - imem_ram_bl_length - imem_ram_entry_length

    /* stack */
    dmem_stack      : ORIGIN = RAM_DMEM_ORIGIN                                                  , LENGTH = _min_stack

    /* DRAM */
    dmem_ram        : ORIGIN = RAM_DMEM_ORIGIN + _min_stack + dmem_rom_rw_length                , LENGTH = RAM_DMEM_LENGTH - dmem_rom_rw_length

    /* RMEM */
    rmem_cal     : ORIGIN = RMEM_CAL_ORIGIN, LENGTH = RMEM_CAL_LENGTH
    rmem_fw      : ORIGIN = RMEM_FW_ORIGIN,  LENGTH = RMEM_FW_LENGTH
}
