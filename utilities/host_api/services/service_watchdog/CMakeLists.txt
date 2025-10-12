#SRSDK Utilities - host_api - service_watchdog - CMakeLists.txt

if(CONFIG_MODULE_WATCHDOG_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/service_watchdog_opcodes.c
    ${CMAKE_CURRENT_LIST_DIR}/service_watchdog.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
