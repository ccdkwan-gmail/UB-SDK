
if(NOT DEFINED CONFIG_TARGET_VERSION)
  if(NOT DEFINED CONFIG_FW_TARGET_VERSION)
    message(WARNING "No target version specified, setting default app.")
  else()
    set(CONFIG_TARGET_VERSION ${CONFIG_FW_TARGET_VERSION})
  endif()
endif()

# summarize target version info into hw_ver & ub_board

# summarize target version info into hw_ver & ub_board
get_hw_ver_board(hw_ver ub_board)
init_partitions()

if(NOT DEFINED CONFIG_APP_NAME)
  message(FATAL_ERROR "No app selected")
endif()

if(NOT DEFINED CONFIG_APP_DIR)
  set(CONFIG_APP_DIR ${APPS_DIR}/${CONFIG_APP_NAME})
endif()

# copy default configs to app's active config in case these are not defined yet
if(NOT EXISTS ${CONFIG_APP_DIR}/${CONFIG_FILENAME})
  execute_process(
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CONFIG_APP_DIR}/${CONFIG_DEFAULTS_DIRNAME}/
    ${CONFIG_APP_DIR}/${CONFIG_DIR}
    WORKING_DIRECTORY ${FW_ROOT_DIR}
  )
endif()

if(NOT DEFINED GITLAB_CICD OR(DEFINED GITLAB_CI_FORCE_USE_CONFIG))
    include(${CONFIG_APP_DIR}/config/config.cmake)
  endif()

# set CONFIG_TB_EN to false
if(NOT DEFINED CONFIG_TB_EN)
    set(CONFIG_TB_EN false)
endif()

if(NOT DEFINED CONFIG_TB_AUTO_EN)
    set(CONFIG_TB_AUTO_EN false)
endif()

# include config defaults
# from user & board settings
include(${auto_user_config})

# from features menu
include(${auto_config})

# build opts
include(${auto_build_opts_config})
