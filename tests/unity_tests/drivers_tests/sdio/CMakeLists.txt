#SRSDK Tests - unity_tests - drivers_test - sdio - CMakeLists.txt

if(CONFIG_MODULE_SDIO_ENABLED)
    if(NOT CONFIG_PROJECT_SR110_BOOTLOADER)
        target_sources(${TARGET} PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/sdio_unity_test.c
        )
    endif()

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
