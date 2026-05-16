set(_DIR ${CMAKE_CURRENT_LIST_DIR})
set(_SRC_DIR ${_DIR}/src)
set(_INC_DIR ${_DIR}/inc ${mac80211_hdrs} ${sub_apps_hdrs} ${ub_sdk_lib_hdrs} ${ub_sdk_sub_apps_hdrs})

set(LNAME ui_power)

set(_SRCS ui_power.c)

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
    LDFRAGMENTS
    "RAM_APP_libs")

add_custom_command(
    TARGET ${LNAME}
    POST_BUILD
    COMMAND ${SCRIPTS_DIR}/post_build/lib_reports.sh ${LNAME}
    WORKING_DIRECTORY ${lib_build_dir})
