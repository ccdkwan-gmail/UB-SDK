set(_DIR ${CMAKE_CURRENT_LIST_DIR})
set(_SRC_DIR ${_DIR}/src)
set(_INC_DIR ${_DIR}/inc ${mac80211_hdrs} ${ub_sdk_lib_hdrs}
             ${ub_sdk_sub_apps_hdrs} ${ub_sdk_hdrs})

set(LNAME wifi2i2s)

set(_SRCS app_main.c app_intr.c app_menu.c wifi2i2s_pbuf_no_reject.c eval.c)

block_add(
  TARGET_NAME
  ${LNAME}
  TYPE
  "STATIC_LIB"
  SRCS
  ${_SRCS}
  INCLUDE_DIRS
  ${_INC_DIR}
  COMPILE_OPTS
  ${COMP_OPTS}
  COMPILE_DEFS
  ${COMP_DEFS}
  LINK_LIBS
  network sub_apps ui_wlan ui_network ui_power
  LDFRAGMENTS
  "RAM_USER_APP_libs")

add_custom_command(
  TARGET ${LNAME}
  POST_BUILD
  COMMAND ${SCRIPTS_DIR}/post_build/lib_reports.sh ${LNAME}
  WORKING_DIRECTORY ${lib_build_dir})
