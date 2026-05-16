macro(_block_check_target_name)
  if(NOT _TARGET_NAME)
    message(FATAL_ERROR "Block_add: Target name not specidied.")
  endif()
endmacro()

# Create block. OPTS: EXECUTABLE, STATIC_LIB, SHARED_LIB, INTERFACE_LIB
function(block_create)
  if(_TYPE)
    if("${_TYPE}" STREQUAL "EXECUTABLE")
      add_executable(${_TARGET_NAME})

    elseif("${_TYPE}" STREQUAL "STATIC_LIB")
      if(${COMPONENTS_BLOCK})
        set_property(GLOBAL APPEND PROPERTY STATIC_COMPONENTS "${_TARGET_NAME}")
      endif()

      add_library(${_TARGET_NAME} STATIC)
      file(APPEND ${installed_static_libs} "${_BUILD_DIR}\n")

      # save relative paths and names of static libs in a file to be exported to sdk
      if(EXPORT_SDK AND(NOT ${_relative_path} STREQUAL ""))
        if((NOT "${_LDFRAGMENTS}" IN_LIST _LDFRAGMENTS_EXCLUDE_LIST) AND(NOT "${_TARGET_NAME}" IN_LIST _TARGET_NAME_EXCLUDES))
          # file(APPEND "${SDK_DIR}/${hw_ver}/sdk_libs.cmake" "set(STATIC_LIBS_REL_DIR \${STATIC_LIBS_REL_DIR} ${_relative_path})\n")
          file(APPEND "${SDK_DIR}/${hw_ver}/sdk_libs.cmake" "set(STATIC_LIBS_NAMES \${STATIC_LIBS_NAMES} ${_TARGET_NAME})\n")
        endif()
      endif()

    elseif("${_TYPE}" STREQUAL "SHARED_LIB")
      add_library(${_TARGET_NAME} SHARED)
    elseif("${_TYPE}" STREQUAL "INTERFACE_LIB")
      add_library(${_TARGET_NAME} INTERFACE)
      file(APPEND ${installed_interface_libs} "${_BUILD_DIR}\n")
    endif()
  else()
    message(
      FATAL_ERROR "Block_add: Block type not specified for ${TARGET_NAME}")
  endif()
endfunction()

macro(block_add_sources sources)
  set(sources "")

  if(_SRCS)
    if(_SRC_DIRS)
      message(
        WARNING "SRCS and SRC_DIRS are both specified; ignoring SRC_DIRS.")
    endif()

    foreach(src ${_SRCS})
      get_filename_component(src "${src}" ABSOLUTE BASE_DIR ${_SRC_DIR})
      list(APPEND sources ${src})
    endforeach()
  else()
    if(_SRC_DIRS)
      foreach(dir ${_SRC_DIRS})
        get_filename_component(abs_dir ${dir} ABSOLUTE BASE_DIR ${_SRC_DIR})

        if(NOT IS_DIRECTORY ${abs_dir})
          message(FATAL_ERROR "SRC_DIRS entry '${dir}' does not exist.")
        endif()

        file(GLOB dir_sources "${abs_dir}/*.c" "${abs_dir}/*.S")
        list(SORT dir_sources)

        if(dir_sources)
          foreach(src ${dir_sources})
            get_filename_component(src "${src}" ABSOLUTE BASE_DIR ${_SRC_DIR})
            list(APPEND sources "${src}")
          endforeach()
        else()
          message(WARNING "No source files found for SRC_DIRS entry '${dir}'.")
        endif()
      endforeach()
    endif()

    if(_EXCLUDE_SRCS)
      foreach(src ${_EXCLUDE_SRCS})
        get_filename_component(src "${src}" ABSOLUTE)
        list(REMOVE_ITEM sources "${src}")
      endforeach()
    endif()
  endif()

  list(REMOVE_DUPLICATES sources)
endmacro()

macro(block_add_incs lib dirs type)
  target_include_directories(${lib} ${type} ${cmn_hdrs})

  if(NOT "${lib}" IN_LIST PRECOMPILED_HDRS_LIBS_EXCEPTIONS)
    if(${CONFIG_SAVE_TEMPS_})
      target_compile_options(${lib} ${type} -include ${app_config_features_hdr})

      if(${CONFIG_TB_EN} OR ${CONFIG_TB_AUTO_EN})
        target_compile_options(${lib} ${type} -include ${app_config_tb_features_hdr})
      endif()

    else()
      target_precompile_headers(${lib} ${type} ${app_config_features_hdr})

      if(${CONFIG_TB_EN} OR ${CONFIG_TB_AUTO_EN})
        target_precompile_headers(${lib} ${type} ${app_config_tb_features_hdr})
      endif()
    endif()
  endif()

  foreach(dir ${dirs})
    get_filename_component(_dir ${dir} ABSOLUTE BASE_DIR ${_INC_DIR})

    if(NOT IS_DIRECTORY ${_dir})
      message(FATAL_ERROR "Include directory '${_dir}' is not a directory.")
    endif()

    target_include_directories(${lib} ${type} ${_dir})
  endforeach()
endmacro()

macro(block_add_link_libs)
  if(_LINK_LIBS)
    if("${_TYPE}" STREQUAL "INTERFACE_LIB")
      target_link_libraries(${_TARGET_NAME} INTERFACE ${_LINK_LIBS})
    else()
      target_link_libraries(${_TARGET_NAME} PRIVATE ${_LINK_LIBS})
    endif()
  endif()
endmacro()

macro(block_add_link_opts)
  if("${_TYPE}" STREQUAL "INTERFACE_LIB")
    target_link_options(${_TARGET_NAME} INTERFACE $<$<LINK_LANGUAGE:C>:${_LINK_OPTS}>)
  else()
    target_link_options(${_TARGET_NAME} PRIVATE $<$<LINK_LANGUAGE:C>:${_LINK_OPTS}>)
  endif()
endmacro()

macro(block_add_comp_opts)
  if("${_TYPE}" STREQUAL "INTERFACE_LIB")
    target_compile_options(${_TARGET_NAME} INTERFACE $<$<COMPILE_LANGUAGE:C>:${_COMPILE_OPTS}>)
  else()
    target_compile_options(${_TARGET_NAME} PRIVATE $<$<COMPILE_LANGUAGE:C>:${_COMPILE_OPTS}>)
  endif()
endmacro()

macro(block_add_comp_defs)
  if("${_TYPE}" STREQUAL "INTERFACE_LIB")
    target_compile_definitions(${_TARGET_NAME} INTERFACE ${_COMPILE_DEFS})
  else()
    target_compile_definitions(${_TARGET_NAME} PRIVATE ${_COMPILE_DEFS})
  endif()
endmacro()

macro(block_add_dependency)
  if(_DEPENDENCY)
    add_dependencies(${_TARGET_NAME} ${_DEPENDENCY})
  endif()
endmacro()

function(block_append_ldfragments)
  if(_LDFRAGMENTS)
    if(("${_LDFRAGMENTS}" STREQUAL "RAM_COMMON_libs") AND(${_TYPE} MATCHES
      "LIB"))
      set_property(GLOBAL APPEND PROPERTY RAM_COMMON_libs "${_TARGET_NAME}")

    elseif(("${_LDFRAGMENTS}" STREQUAL "RAM_WIFI_libs") AND(${_TYPE} MATCHES
      "LIB"))
      set_property(GLOBAL APPEND PROPERTY RAM_WIFI_libs "${_TARGET_NAME}")

    elseif(("${_LDFRAGMENTS}" STREQUAL "RAM_BL_libs") AND(${_TYPE} MATCHES
      "LIB"))
      set_property(GLOBAL APPEND PROPERTY RAM_BL_libs "${_TARGET_NAME}")

    elseif(("${_LDFRAGMENTS}" STREQUAL "RAM_APP_libs") AND(${_TYPE} MATCHES
      "LIB"))
      set_property(GLOBAL APPEND PROPERTY RAM_APP_libs "${_TARGET_NAME}")

    elseif(("${_LDFRAGMENTS}" STREQUAL "RAM_USER_APP_libs") AND(${_TYPE} MATCHES
      "LIB"))
      set_property(GLOBAL APPEND PROPERTY RAM_USER_APP_libs "${_TARGET_NAME}")

    elseif(("${_LDFRAGMENTS}" STREQUAL "TB_libs") AND(${_TYPE} MATCHES
      "LIB"))
      set_property(GLOBAL APPEND PROPERTY TB_libs "${_TARGET_NAME}")

    elseif(("${_LDFRAGMENTS}" STREQUAL "FPGA_libs") AND(${_TYPE} MATCHES
      "LIB"))
      set_property(GLOBAL APPEND PROPERTY FPGA_libs "${_TARGET_NAME}")
    endif()
  else()
    # default is RAM COMMON APP
  endif()
endfunction()

function(block_check_link_rom)
  if(_INCLUDE_ROM)
    # check if true
    if(${_INCLUDE_ROM})
      set_property(GLOBAL APPEND PROPERTY INCLUDE_ROM "${_TARGET_NAME}")
    endif(${_INCLUDE_ROM})
  else()
  endif()
endfunction(block_check_link_rom)

# ! block_add : add a new block
#
# block_add takes the following args:
# TYPE : STATIC/INTERFACE/EXECUTABLE
# SRCS: Compiles specified srcs in dir
# SRC_DIRS: Compiles all srcs in dir
# EXCLUDE_SRCS
# INCLUDE_DIRS
# PRIV_INCLUDE_DIRS
# RETRIEVE_INCS
# LINK_LIBS
# LINK_OPTS
# COMPILE_OPTS
# COMPILE_DEFS
# DEPENDENCY
# LDFRAGMENTS: RAM_COMMON_libs/RAM_WIFI_libs/RAM_BL_libs/RAM_APP_libs/RAM_USER_APP_libs/TB_libs/FPGA_libs
# INCLUDE_ROM: Link ROM with current lib
function(block_add)
  set(single_value TARGET_NAME)
  set(multi_value
    TYPE
    SRCS
    SRC_DIRS
    EXCLUDE_SRCS
    INCLUDE_DIRS
    PRIV_INCLUDE_DIRS
    RETRIEVE_INCS
    LINK_LIBS
    LINK_OPTS
    COMPILE_OPTS
    COMPILE_DEFS
    DEPENDENCY
    LDFRAGMENTS
    INCLUDE_ROM)

  cmake_parse_arguments("" "" "${single_value}" "${multi_value}" ${ARGN})

  file(RELATIVE_PATH _relative_path ${FW_ROOT_DIR} ${CMAKE_CURRENT_SOURCE_DIR})

  set(_BUILD_DIR ${BUILD_DIR}/${_relative_path})

  set(lib_build_dir)
  get_directory_property(hasParent PARENT_DIRECTORY)

  if(hasParent)
    set(lib_build_dir ${_BUILD_DIR} PARENT_SCOPE)
  endif()

  _block_check_target_name()
  block_create()
  block_add_sources(sources)

  if(sources)
    if("${_TYPE}" STREQUAL "INTERFACE_LIB")
      target_sources(${_TARGET_NAME} INTERFACE ${sources})
    else()
      target_sources(${_TARGET_NAME} PRIVATE ${sources})
    endif()
  endif()

  if("${_TYPE}" STREQUAL "INTERFACE_LIB")
    block_add_incs(${_TARGET_NAME} "${_INCLUDE_DIRS}" INTERFACE)
    block_add_incs(${_TARGET_NAME} "${_PRIV_INCLUDE_DIRS}" INTERFACE)
  else()
    block_add_incs(${_TARGET_NAME} "${_INCLUDE_DIRS}" PUBLIC)

    if(_PRIV_INCLUDE_DIRS)
      block_add_incs(${_TARGET_NAME} "${_PRIV_INCLUDE_DIRS}" PRIVATE)
    endif()
  endif()

  block_add_link_opts()
  block_add_link_libs()

  block_add_comp_opts()
  block_add_comp_defs()

  block_add_dependency()

  block_append_ldfragments()

  block_check_link_rom()
endfunction()
