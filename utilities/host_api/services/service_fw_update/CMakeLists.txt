#SRSDK Utilities - host_api - service_fw_update - CMakeLists.txt

if(CONFIG_MODULE_FW_UPDATE_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/service_fw_update_opcodes.c
    ${CMAKE_CURRENT_LIST_DIR}/service_fw_update.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
