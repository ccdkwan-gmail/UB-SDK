# Compiler Flags Constants

# Compiler Flags

# 32-bit flag
set(COMP_FLAG_32BIT)

if(CMAKE_C_COMPILER MATCHES ".*/gcc")
  set(COMP_FLAG_32BIT "-m32")
endif()

if(CMAKE_C_COMPILER MATCHES ".*/ubi_elf-ia-clang")
  # override riscv value
  set(CONFIG_OPT_SIZE -Oz)
endif()

set(COMP_FLAG_DEFAULTS ${COMP_FLAG_32BIT})
set(LINKER_FLAGS_DEFAULTS)
set(OVRD_LINKER_FLAGS)

if(DEFINED OVRD_RAM_IMEM_ORIGIN)
  set(OVRD_LINKER_FLAGS ${OVRD_LINKER_FLAGS}
    -Wl,--defsym=RAM_IMEM_ORIGIN=${OVRD_RAM_IMEM_ORIGIN})
endif()

if(DEFINED OVRD_RAM_IMEM_LENGTH)
  set(OVRD_LINKER_FLAGS ${OVRD_LINKER_FLAGS}
    -Wl,--defsym=RAM_IMEM_LENGTH=${OVRD_RAM_IMEM_LENGTH})
endif()

if(DEFINED OVRD_RAM_DMEM_ORIGIN)
  set(OVRD_LINKER_FLAGS ${OVRD_LINKER_FLAGS}
    -Wl,--defsym=RAM_DMEM_ORIGIN=${OVRD_RAM_DMEM_ORIGIN})
endif()

if(DEFINED OVRD_RAM_DMEM_LENGTH)
  set(OVRD_LINKER_FLAGS ${OVRD_LINKER_FLAGS}
    -Wl,--defsym=RAM_DMEM_LENGTH=${OVRD_RAM_DMEM_LENGTH})
endif()

# SoC
set(TITAN_FPGA 0)
set(TITAN_SOC 1)
set(ZORO_FPGA 2)
set(ZORO_SOC 3)
set(NAMI_FPGA 4)

set(ALWAYS_ON ON)
set(ALWAYS_OFF OFF)

set(usercmakefile ${CMAKE_DIR}/Userconfig.cmake)
set(appscmakefile ${CMAKE_DIR}/applications.cmake)

set(auto_config ${CMAKE_DIR}/generated_cmake/auto_gen_configs.cmake)
set(auto_user_config ${CMAKE_DIR}/generated_cmake/gen_user_configs.cmake)
set(auto_build_opts_config ${CMAKE_DIR}/generated_cmake/build_opts_configs.cmake)

set(app_config_features_intermediate ${CMAKE_DIR}/generated_cmake/config_features.h.in)
set(app_config_tb_features_intermediate ${CMAKE_DIR}/generated_cmake/config_tb_features.h.in)
set(app_config_features_hdr ${CMAKE_DIR}/generated_cmake/config_features.h)
set(app_config_tb_features_hdr ${CMAKE_DIR}/generated_cmake/config_tb_features.h)

set(APPS_DIR ${FW_ROOT_DIR}/apps)
set(CONFIG_DIR config)
set(CONFIG_FILENAME ${CONFIG_DIR}/config.cmake)
set(CONFIG_DEFAULTS_DIRNAME ${CONFIG_DIR}/default)

if(NOT EXISTS ${usercmakefile})
  file(TOUCH ${usercmakefile})
endif()

set(CMN_COMP_FLAGS ${COMP_FLAG_DEFAULTS}
  # -fstack-usage
  # -fcallgraph-info
  # -fdump-rtl-dfinish
  # -pg
)
set(CMN_LINKER_FLAGS ${LINKER_FLAGS_DEFAULTS})
