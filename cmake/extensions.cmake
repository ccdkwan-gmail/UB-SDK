function(add_subdirectory_ifdef feature_toggle source_dir)
  if(${${feature_toggle}})
    add_subdirectory(${source_dir} ${ARGN})
  endif()
endfunction()

function(list_append_ifdef feature_toggle list)
  if(${${feature_toggle}})
    list(APPEND ${list} ${ARGN})
    set(${list}
        ${${list}}
        PARENT_SCOPE)
  endif()
endfunction()

macro(list_append_ifndef feature_toggle list)
  if(NOT ${feature_toggle})
    list(APPEND ${list} ${ARGN})
  endif()
endmacro()

# _recursively_get_include_directories
function(_recursively_get_include_directories _src_target)
  get_target_property(type ${_src_target} TYPE)

  if(${type} STREQUAL "INTERFACE_LIBRARY")
    get_target_property(libs ${_src_target} INTERFACE_LINK_LIBRARIES)
    get_target_property(incs ${_src_target} INTERFACE_INCLUDE_DIRECTORIES)
  else()
    get_target_property(libs ${_src_target} LINK_LIBRARIES)
    get_target_property(incs ${_src_target} INCLUDE_DIRECTORIES)
  endif()

  if(NOT "${incs}" MATCHES "incs-NOTFOUND")
    set(inc_list
        ${inc_list} ${incs}
        CACHE STRING "" FORCE)
  endif()

  if(NOT "${libs}" MATCHES "libs-NOTFOUND")
    foreach(lib ${libs})
      _recursively_get_include_directories(${lib})
    endforeach()
  endif()
endfunction()

# target_recursively_include_directories
function(target_recursively_get_include_directories _src_target _incs
         save_properties filename)
  # initialize
  set(inc_list
      ""
      CACHE STRING "" FORCE)

  # populate include directories
  _recursively_get_include_directories(${_src_target})

  # write to incs
  set(${_incs}
      ${inc_list}
      PARENT_SCOPE)

  if(${save_properties})
    foreach(inc ${inc_list})
      if(NOT "${inc}" MATCHES "inc-NOTFOUND")
        file(GLOB_RECURSE var "${inc}/*.h")

        foreach(file_ ${var})
          write_file(${filename} ${file_} APPEND)
        endforeach(file_ in ${var})
      endif()
    endforeach(inc ${inc_list})
  endif()
endfunction()

# Get compiled sources and compile them or/and save them to filename
function(_get_use_src_properties _src_target _dest_target use_properties
         save_properties filename)
  # Dirs
  get_target_property(srcs ${_src_target} INTERFACE_SOURCES)

  if(NOT "${srcs}" MATCHES "srcs-NOTFOUND")
    if(${use_properties})
      target_sources(${_dest_target} INTERFACE ${srcs})
    endif()

    if(${save_properties})
      foreach(src ${srcs})
        write_file(${filename} ${src} APPEND)
      endforeach(src ${srcs})
    endif()
  endif()
endfunction()

# Get included dirs and include them or/and save them to filename
function(_get_inc_properties _src_target _dest_target use_properties
         save_properties filename)
  get_target_property(type ${_src_target} TYPE)

  if(${type} STREQUAL "INTERFACE_LIBRARY")
    get_target_property(incs ${_src_target} INTERFACE_INCLUDE_DIRECTORIES)
  else()
    get_target_property(incs ${_src_target} INCLUDE_DIRECTORIES)
  endif()

  if(NOT "${incs}" MATCHES "incs-NOTFOUND")
    if(${use_properties})
      if(${type} STREQUAL "INTERFACE_LIBRARY")
        target_include_directories(${_dest_target} INTERFACE ${incs})
      else()
        target_include_directories(${_dest_target} PRIVATE ${incs})
      endif()
    endif()

    if(${save_properties})
      foreach(inc ${incs})
        if(NOT "${inc}" MATCHES "inc-NOTFOUND")
          file(GLOB_RECURSE var "${inc}/*.h")

          foreach(file_ ${var})
            write_file(${filename} ${file_} APPEND)
          endforeach(file_ in ${var})
        endif()
      endforeach()
    endif()
  endif()
endfunction()

# FOR ROM PURPOSES

# Get recusrive libs srcs & save them to file
function(save_recursive_libs_srcs _target filename)
  get_target_property(type ${_target} TYPE)

  if(${type} STREQUAL "INTERFACE_LIBRARY")
    get_target_property(libs ${_target} INTERFACE_LINK_LIBRARIES)
  else()
    get_target_property(libs ${_target} LINK_LIBRARIES)
  endif()

  if(NOT "${libs}" MATCHES "libs-NOTFOUND")
    foreach(lib ${libs})
      get_target_property(srcs ${lib} INTERFACE_SOURCES)

      if(NOT "${srcs}" MATCHES "srcs-NOTFOUND")
        foreach(src ${srcs})
          write_file(${filename} ${src} APPEND)
        endforeach(src ${srcs})
      endif()

      save_recursive_libs_srcs(${lib} ${filename})
    endforeach()
  endif()
endfunction()

function(validate_self_addr _addr)
  string(LENGTH ${_addr} _len)

  if(NOT ${_len} EQUAL 14)
    message(FATAL_ERROR "\nWrong address length " ${_len} "\n")
  endif()

  math(EXPR _lsb "${_addr} & 1" OUTPUT_FORMAT DECIMAL)

  if(NOT ${_lsb} EQUAL 0)
    message(FATAL_ERROR "\nYou have entered a Multicast Address ${_addr}!!\n")
  endif()
endfunction()

# function that reads APPS dir list and returns list of apps by name
function(get_apps_names DIR APPS_LIST)
  set(APPS_LIST)
  file(GLOB DIRS "${DIR}/*")

  foreach(DIR_PATH ${DIRS})
    if(IS_DIRECTORY ${DIR_PATH})
      get_filename_component(DIR_NAME ${DIR_PATH} NAME)
      set(APPS_LIST ${APPS_LIST} ${DIR_NAME})
    endif()
  endforeach()

  set(APPS_LIST
      ${APPS_LIST}
      PARENT_SCOPE)
endfunction()

function(target_present_checker)
  file(READ ${usercmakefile} fileContents)
  set(regex "set\\(CONFIG_FW_TARGET_VERSION\\s*([^)]+)\\s*\\)")
  set(regex_ "set\\(USER_TARGET_VERSION\\s*([^)]+)\\s*\\)")

  if((NOT ("${fileContents}" MATCHES ${regex})) OR ("${fileContents}" MATCHES
                                                    ${regex_}))
    # => old Userconfig
    file(REMOVE ${usercmakefile})

    # call this to generate default Userconfig since it doesn't exist
    execute_process(
      COMMAND
        python3 ${FW_ROOT_DIR}/scripts/configuration/user_settings/ub_kconfig.py
        "GEN_DEFAULT"
      WORKING_DIRECTORY ${FW_ROOT_DIR})
  else()

  endif()
endfunction()

function(execute_processes)
  # Copy board specific flash elf to flash dir to use it in the current build
  execute_process(
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${FLASHER_SCRIPT_DIR}/${hw_ver}_${ub_board} ${FLASHER_SCRIPT_DIR}/
    WORKING_DIRECTORY ${FW_ROOT_DIR})

  # Copy board specific bl build folder to bootloader path to use its reports
  # for the current build cp both cpu0 and cpu1
  execute_process(
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${BL_DIR}/build/${hw_ver}_${ub_board}/cpu0 ${BL_DIR}/build/cpu0
    WORKING_DIRECTORY ${FW_ROOT_DIR})

  if(EXISTS "${BL_DIR}/build/${hw_ver}_${ub_board}/cpu1")
    execute_process(
      COMMAND ${CMAKE_COMMAND} -E copy_directory
              ${BL_DIR}/build/${hw_ver}_${ub_board}/cpu1 ${BL_DIR}/build/cpu1
      WORKING_DIRECTORY ${FW_ROOT_DIR})
  endif()
endfunction()

function(init_partitions)
  # Copy board specific bl build folder to partition table
  execute_process(
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${SCRIPTS_DIR}/partition/ub_${hw_ver} ${SCRIPTS_DIR}/partition
    WORKING_DIRECTORY ${FW_ROOT_DIR})

  if(NOT DEFINED GITLAB_CICD)
    set(JSONFILE ${SCRIPTS_DIR}/partition/metadata.json)

    if(EXISTS ${JSONFILE})
      execute_process(
        COMMAND jq -r ".partition_table_address.start_address" ${JSONFILE}
        RESULT_VARIABLE result
        OUTPUT_VARIABLE partition_start_addr
        ERROR_VARIABLE error_output)

      # Check if `jq` successfully parsed the flash size
      if(result EQUAL 0)
        set(CONFIG_FLASH_PARTITION_TABLE_ADDR
            ${partition_start_addr}
            PARENT_SCOPE)
      else()
        message(FATAL_ERROR "Failed to read JSON file: ${error_output}")
      endif()

    else()
      message(FATAL_ERROR "The file ${my_file} does not exist.")
    endif()
  endif()
endfunction()

function(get_hw_ver_board hw_ver ub_board)
  if(${CONFIG_TARGET_VERSION} EQUAL ${TITAN_FPGA})
    set(${hw_ver}
        "titan"
        PARENT_SCOPE)
    set(${ub_board}
        "fpga"
        PARENT_SCOPE)
  elseif(${CONFIG_TARGET_VERSION} EQUAL ${TITAN_SOC})
    set(${hw_ver}
        "titan"
        PARENT_SCOPE)
    set(${ub_board}
        "soc"
        PARENT_SCOPE)
  elseif(${CONFIG_TARGET_VERSION} EQUAL ${ZORO_FPGA})
    set(${hw_ver}
        "zoro"
        PARENT_SCOPE)
    set(${ub_board}
        "fpga"
        PARENT_SCOPE)
  elseif(${CONFIG_TARGET_VERSION} EQUAL ${ZORO_SOC})
    set(${hw_ver}
        "zoro"
        PARENT_SCOPE)
    set(${ub_board}
        "soc"
        PARENT_SCOPE)
  elseif(${CONFIG_TARGET_VERSION} EQUAL ${NAMI_FPGA})
    set(${hw_ver}
        "nami"
        PARENT_SCOPE)
    set(${ub_board}
        "fpga"
        PARENT_SCOPE)
  endif()
endfunction()

function(get_rom_version rom_version)
  # Use regular expression to extract the version number
  string(REGEX MATCH "rom_v([0-9]+\\.[0-9]+)" rom_version "${CONFIG_ROM_DIR}")

  # Check if the match was successful
  if(NOT rom_version)
    message(FATAL_ERROR "Failed to extract the version number")
  endif()

  set(rom_version ${CMAKE_MATCH_1})
  set(rom_version
      ${rom_version}
      PARENT_SCOPE)
endfunction()

function(write_config_features_intermediate_file file features)
  write_file(${file} "#pragma once\n")

  foreach(feature_ ${features})
    write_file(${file} "#define ${feature_}" APPEND)
  endforeach(feature_ ${features})
endfunction()

function(clear_sdk_libs)
  file(WRITE ${SDK_DIR}/${hw_ver}/sdk_libs.cmake "")
endfunction(clear_sdk_libs)
