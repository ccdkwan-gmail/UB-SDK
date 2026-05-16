foreach(app ${APPS_LIST})
execute_process(COMMAND rm -rf ${FW_ROOT_DIR}/apps/${app}/build
                WORKING_DIRECTORY ${FW_ROOT_DIR})
endforeach(app ${APPS_LIST})

execute_process(COMMAND rm -rf ${FW_ROOT_DIR}/build)