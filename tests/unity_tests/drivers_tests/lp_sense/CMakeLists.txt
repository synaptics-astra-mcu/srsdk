#SRSDK Tests - unity_tests - drivers_test - lp_sense - CMakeLists.txt

if(CONFIG_MODULE_LP_SENSE_ENABLED)
    if(NOT CONFIG_PROJECT_SR110_BOOTLOADER)
        target_sources(${TARGET} PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/lp_sense_unity_test.c
        )
    endif()

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
