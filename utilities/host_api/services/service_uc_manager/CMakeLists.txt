#SRSDK Utilities - host_api - service_uc_manager - CMakeLists.txt

if(CONFIG_MODULE_UC_MANAGER_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/service_uc_manager_opcodes.c
    ${CMAKE_CURRENT_LIST_DIR}/service_uc_manager.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
