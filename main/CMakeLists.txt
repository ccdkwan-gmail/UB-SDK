set(_DIR ${CMAKE_CURRENT_LIST_DIR})
set(_SRC_DIR ${_DIR}/src)
set(_INC_DIR ${_DIR}/inc ${CONFIG_APP_DIR}/inc ${ub_sdk_hdrs} ${hwif_hdrs})

set(LNAME UBILITE)

set(_SRCS ${exposed_srcs})

# get libs properties
get_property(l_ram_common_libs GLOBAL PROPERTY RAM_COMMON_libs)
get_property(l_ram_wifi_libs GLOBAL PROPERTY RAM_WIFI_libs)
get_property(l_ram_bl_libs GLOBAL PROPERTY RAM_BL_libs)
get_property(l_ram_app_libs GLOBAL PROPERTY RAM_APP_libs)
get_property(l_ram_user_app_libs GLOBAL PROPERTY RAM_USER_APP_libs)
get_property(l_tb_libs GLOBAL PROPERTY TB_libs)
get_property(l_fpga_libs GLOBAL PROPERTY FPGA_libs)
get_property(l_include_rom_libs GLOBAL PROPERTY INCLUDE_ROM)

get_property(CONST_LIBS GLOBAL PROPERTY STATIC_COMPONENTS)

set(LIBS
    ${CONST_LIBS}
    ${CONFIG_APP_NAME}
)

set(LINK_OPTS
    ${CMN_LINKER_FLAGS}
    ${OVRD_LINKER_FLAGS}
    -nostartfiles
    -Wl,-Map=${CONFIG_APP_NAME}.map
    -L${SCRIPTS_DIR}/linker
    -L${CONFIG_ROM_SCRIPTS_DIR}/linker
    -L${linker_scripts_dir}
)

# need to link everything before linker.ld
list(APPEND LINK_OPTS -Wl,-T,linker.ld)
list_append_ifdef(CONFIG_RMEM_EN LINK_OPTS -Wl,-T,rmem.ld)

if(${CONFIG_ROM_TARGETS_AVAILABLE})
    list(APPEND l_include_rom_libs ub_lwipcore QPC_LIB)
    list(APPEND COMP_DEFS  "ROM_EN")
else()
    list(APPEND l_ram_common_libs ub_lwipcore QPC_LIB)
endif()

set(ld_fragments ${SCRIPTS_DIR}/linker/linker.ld)


block_add(
    TARGET_NAME
    ${LNAME}
    TYPE
    "EXECUTABLE"
    SRCS
    ${_SRCS}
    INCLUDE_DIRS
    ${_INC_DIR}
    LINK_OPTS
    ${LINK_OPTS}
    LINK_LIBS
    ${LINKED_LIBS}
    COMPILE_OPTS
    ${COMP_OPTS}
    COMPILE_DEFS
    ${COMP_DEFS}
    DEPENDENCY
    ${LIBS}
    LDFRAGMENTS
    "RAM_USER_APP_libs")

target_link_libraries(${LNAME} PRIVATE -Wl,--whole-archive)

foreach(lib ${LIBS})
    target_link_libraries(${LNAME} PRIVATE ${lib})
endforeach(lib ${LIBS})

foreach(_arch ${STATIC_LIBS_NAMES})
    target_link_libraries(${LNAME} PRIVATE ${_arch})
endforeach(_arch ${STATIC_LIBS_NAMES})

target_link_libraries(${LNAME} PRIVATE -Wl,--no-whole-archive)

# link against lib dirs
target_link_options(${LNAME} PRIVATE -L${FW_ROOT_DIR}/lib/${hw_ver})
target_link_options(${LNAME} PRIVATE -L${FW_ROOT_DIR}/main/${hw_ver})


string(REPLACE ";" "," l_include_rom_libs "${l_include_rom_libs}")
string(REPLACE ";" "," l_ram_common_libs "${l_ram_common_libs}")
string(REPLACE ";" "," l_ram_wifi_libs "${l_ram_wifi_libs}")
string(REPLACE ";" "," l_ram_bl_libs "${l_ram_bl_libs}")
string(REPLACE ";" "," l_ram_app_libs "${l_ram_app_libs}")
string(REPLACE ";" "," l_ram_user_app_libs "${l_ram_user_app_libs}")
string(REPLACE ";" "," l_fpga_libs "${l_fpga_libs}")
string(REPLACE ";" "," l_tb_libs "${l_tb_libs}")

add_custom_command(
    TARGET ${LNAME}
    POST_BUILD
    COMMAND rm -rf ${REPORTS_DIR}/* && ${SCRIPTS_DIR}/post_build/reports.sh
    ${LNAME} ${FW_ROOT_DIR}
    WORKING_DIRECTORY ${lib_build_dir})

    add_custom_command(
        TARGET ${LNAME}
        POST_BUILD
        COMMAND ${postbuild_scripts_dir}/flash_gen_app.sh ${LNAME} ${FW_ROOT_DIR} ${CONFIG_FLASH_ENCRYPTED} ${CONFIG_CPU_NUM} ${CONFIG_XIP_EN} ${CONFIG_XIP_ENCRYPTED}
        WORKING_DIRECTORY ${lib_build_dir})

add_custom_command(
    TARGET ${LNAME}
    PRE_LINK
    COMMAND python3 ${SCRIPTS_DIR}/tools/partition_parser.py
    WORKING_DIRECTORY ${FW_ROOT_DIR})

# Move app build to its dir
add_custom_command(
    TARGET ${LNAME}
    POST_BUILD
    COMMAND rm -rf ${CONFIG_APP_DIR}/build && cp -rf ${BUILD_DIR} ${CONFIG_APP_DIR}/build
    && rm ${lib_build_dir}/${LNAME}
    WORKING_DIRECTORY ${FW_ROOT_DIR})

# Copy linker folder to its dir
add_custom_command(
    TARGET ${LNAME}
    POST_BUILD
    COMMAND rm -rf ${CONFIG_APP_DIR}/scripts/linker && mkdir -p ${CONFIG_APP_DIR}/scripts && cp -r ${SCRIPTS_DIR}/linker ${CONFIG_APP_DIR}/scripts/linker
    WORKING_DIRECTORY ${FW_ROOT_DIR})
