#SRSDK Utilities - host_api - service_flash_aux - CMakeLists.txt

if(CONFIG_MODULE_FLASH_AUX_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/service_flash_aux.c
    ${CMAKE_CURRENT_LIST_DIR}/service_flash_aux_opcodes.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
