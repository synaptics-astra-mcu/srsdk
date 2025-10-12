#SRSDK Tests - unity_tests - drivers_test - watchdog - CMakeLists.txt

if(CONFIG_MODULE_WATCHDOG_ENABLED)
    if(NOT CONFIG_PROJECT_SR110_BOOTLOADER)
        target_sources(${TARGET} PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/watchdog_unity_test.c
        )
    endif()

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
