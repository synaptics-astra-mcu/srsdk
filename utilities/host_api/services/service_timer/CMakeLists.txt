#SRSDK Utilities - host_api - service_timer - CMakeLists.txt

if(CONFIG_MODULE_TIMERS_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/service_timer_opcodes.c
    ${CMAKE_CURRENT_LIST_DIR}/service_timer.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
