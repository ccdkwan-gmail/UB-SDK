set(_DIR ${CMAKE_CURRENT_LIST_DIR})
set(_SRC_DIR ${_DIR}/src)
set(_INC_DIR ${_DIR}/inc ${ub_sdk_lib_hdrs} ${ub_sdk_sub_apps_hdrs} ${tb_hdrs} ${ub_sdk_hdrs})

set(LNAME main_app_sta)

set(_SRCS app_main.c eval.c)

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
  LDFRAGMENTS
  "RAM_USER_APP_libs")

add_custom_command(
  TARGET ${LNAME}
  POST_BUILD
  COMMAND ${SCRIPTS_DIR}/post_build/lib_reports.sh ${LNAME}
  WORKING_DIRECTORY ${lib_build_dir})
