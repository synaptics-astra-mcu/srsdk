#SRSDK Drivers - timer - CMakeLists.txt

if(CONFIG_MODULE_TIMERS_ENABLED)

    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/timer_test.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )

endif()
