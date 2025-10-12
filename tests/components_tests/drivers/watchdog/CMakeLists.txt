#SRSDK Drivers - watchdog - CMakeLists.txt

if(CONFIG_MODULE_WATCHDOG_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/watchdog_test.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
