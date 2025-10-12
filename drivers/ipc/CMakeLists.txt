#SRSDK Drivers - ipc - CMakeLists.txt

if(CONFIG_MODULE_IPC_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/services/ipc_service_ipc.c
    ${CMAKE_CURRENT_LIST_DIR}/ipc.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    ${CMAKE_CURRENT_LIST_DIR}/services
    )
endif()
