cmake_minimum_required(VERSION 3.10)

set(CMAKE_C_STANDARD 99)
project(Ubilite C ASM)

set(CMAKE_DIR ${CMAKE_CURRENT_SOURCE_DIR}/cmake)
set(FW_ROOT_DIR ${CMAKE_CURRENT_SOURCE_DIR})
set(SDK_DIR ${FW_ROOT_DIR}/sdk)
set(FLASH_DIR ${FW_ROOT_DIR}/lib/flash)
set(BL_DIR ${FW_ROOT_DIR}/lib/bootloader)
set(SCRIPTS_DIR ${FW_ROOT_DIR}/scripts)
set(FLASHER_SCRIPT_DIR ${SCRIPTS_DIR}/flasher)
set(BUILD_DIR ${CMAKE_CURRENT_BINARY_DIR})
set(REPORTS_DIR ${BUILD_DIR}/reports)

set(EXPORT_SDK 0)
set(EXCLUDE_USER_CONFIG 0)

include(${CMAKE_DIR}/GitVersion.cmake)
set(FW_VERSION \"${GIT_TAG}\")
message(STATUS "Ubilite FW version: ${FW_VERSION}")

include(${CMAKE_DIR}/modules.cmake)
include(${CMAKE_DIR}/extensions.cmake)
include(${CMAKE_DIR}/Constants.cmake)
include(${CMAKE_DIR}/Deduced.cmake)
include(${CMAKE_DIR}/compiler.cmake)
include(${CMAKE_DIR}/block_create.cmake)

validate_self_addr(${CONFIG_SELF_ADDR})

set(CMN_DEFS "__TARGET_ARCH_THUMB=3" "Q_EVT_CTOR" "VERSION=${FW_VERSION}")

set(COMP_DEFS
  CACHEHW_VERSION=\"${hw_ver}_${ub_board}\"
  HW_VERSION=\"${hw_ver}_${ub_board}\"
  ${CMN_DEFS})


if(${UBI_BUILD_TYPE} STREQUAL "Release")
  set(COMP_OPTS ${CMN_COMP_FLAGS} ${DEBUG_NONE})
else()
  set(COMP_OPTS ${CMN_COMP_FLAGS} ${DEBUG_OPT})
endif()

set(installed_static_libs ${CONFIG_APP_DIR}/installed_static_libs.txt)
file(WRITE ${installed_static_libs} "${SCRIPTS_DIR}/linker\n")
file(APPEND ${installed_static_libs} "${BUILD_DIR}\n")
set(installed_interface_libs ${CONFIG_APP_DIR}/installed_interface_libs.txt)
file(WRITE ${installed_interface_libs} "${SCRIPTS_DIR}/linker\n")

# Set a var t 1 to know we're listing libs and not main apps
set(COMPONENTS_BLOCK 1)

include(${SDK_DIR}/sdk_hdrs_list.cmake)
include(${SDK_DIR}/sdk_srcs_list.cmake)
include(${SDK_DIR}/${hw_ver}/sdk_libs.cmake)

# intermediate
include(${CMAKE_DIR}/intermediate.cmake)

# subdirs
set(subdirs
  ${PLATFORM_PATH}/${PLATFORM_NAME}
  sub_apps
)

# Create subdirs' blocks
foreach(subdir ${subdirs})
  add_subdirectory(${subdir})
endforeach(subdir ${subdirs})

set(COMPONENTS_BLOCK 0)

add_subdirectory(${CONFIG_APP_DIR})

# Add main app
add_subdirectory(main)

execute_processes()