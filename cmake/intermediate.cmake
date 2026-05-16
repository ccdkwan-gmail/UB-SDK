get_hw_ver_board(hw_ver ub_board)

set(PLATFORM_PATH lib/hw_if/platform)
set(PLATFORM_NAME riscv)


# Linker scripts
if(${hw_ver} STREQUAL "titan")
  set(linker_scripts_dir ${FW_ROOT_DIR}/${PLATFORM_PATH}/${PLATFORM_NAME}/scripts/titan/Linker)
  set(postbuild_scripts_dir ${SCRIPTS_DIR}/post_build/titan)
endif()

# append hw if lib since it doesnt exist in main fw (it is intermediate)
set(STATIC_LIBS_NAMES ${STATIC_LIBS_NAMES} hwif_hal main_static)
set(STATIC_LIBS_REL_DIR ${STATIC_LIBS_REL_DIR} lib/hw_if main)

# Create array variables in CMake from APP_LIST
string(REPLACE ";" " " APP_LIST_ARGUMENT_STRING "${APP_LIST}")

add_custom_target(clear_builds
  COMMAND bash ${FW_ROOT_DIR}/scripts/build/clear_builds.sh ${FW_ROOT_DIR} ${hw_ver} "${APP_LIST_ARGUMENT_STRING}"
  WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
  COMMENT "Clearing builds")
