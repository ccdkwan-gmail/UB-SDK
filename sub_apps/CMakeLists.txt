set(_DIR ${CMAKE_CURRENT_LIST_DIR})
set(_SRC_DIR ${_DIR}/src)
set(_INC_DIR ${_DIR}/inc)
set(LNAME sub_apps)

set(_SRCS
    sub_app.c
    max98091.c
    wave.c
)

set(LIBS)

add_subdirectory_ifdef(ALWAYS_ON ui_wifi) # always on cause it contains sta_eval_menu containing the tb and other non mac ft
list_append_ifdef(ALWAYS_ON LIBS ui_wifi)

add_subdirectory_ifdef(CONFIG_MAC_LAYER_EN ui_wlan)
list_append_ifdef(CONFIG_MAC_LAYER_EN LIBS ui_wlan)

add_subdirectory_ifdef(CONFIG_MAC_LAYER_EN ui_power)
list_append_ifdef(CONFIG_MAC_LAYER_EN LIBS ui_power)

add_subdirectory_ifdef(CONFIG_NETWORK_EN ui_network)
list_append_ifdef(CONFIG_NETWORK_EN LIBS ui_network)

add_subdirectory_ifdef(CONFIG_OTA_EN ui_ota)
list_append_ifdef(CONFIG_OTA_EN LIBS ui_ota)

add_subdirectory_ifdef(CONFIG_HW_PERF_EN ui_hw_meas)
list_append_ifdef(CONFIG_HW_PERF_EN LIBS ui_hw_meas)

add_subdirectory_ifdef(CONFIG_EVAL_RATE_ADAPT_EN ui_rate_adapt)
list_append_ifdef(CONFIG_EVAL_RATE_ADAPT_EN LIBS ui_rate_adapt)

add_subdirectory_ifdef(CONFIG_FLASH_ENCRYPTION_SUPPORT_EN ui_encrypt)
list_append_ifdef(CONFIG_FLASH_ENCRYPTION_SUPPORT_EN LIBS ui_encrypt)

add_subdirectory_ifdef(ALWAYS_ON wu_status)
list_append_ifdef(ALWAYS_ON LIBS wu_status)

add_subdirectory_ifdef(ALWAYS_OFF at_commands)
list_append_ifdef(ALWAYS_OFF LIBS at_commands)

add_subdirectory_ifdef(CONFIG_HOST_AT_EN host_at_data)
list_append_ifdef(CONFIG_HOST_AT_EN LIBS host_at_data)

add_subdirectory_ifdef(CONFIG_PROVISION_EN sta_provisioning)
list_append_ifdef(CONFIG_PROVISION_EN LIBS sta_provisioning)

block_add(
    TARGET_NAME
    ${LNAME}
    TYPE
    "STATIC_LIB"
    SRCS
    ${_SRCS}
    INCLUDE_DIRS
    ${_INC_DIR}
    RETRIEVE_INCS
    true
    COMPILE_OPTS
    ${COMP_OPTS}
    COMPILE_DEFS
    ${COMP_DEFS}
    LINK_LIBS
    ${LIBS}
    LDFRAGMENTS
    "RAM_APP_libs")

add_custom_command(
    TARGET ${LNAME}
    POST_BUILD
    COMMAND ${SCRIPTS_DIR}/post_build/lib_reports.sh ${LNAME}
    WORKING_DIRECTORY ${lib_build_dir})
