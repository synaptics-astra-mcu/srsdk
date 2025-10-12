#SRSDK Tests - unity_tests - drivers_test - ipc - CMakeLists.txt

if(CONFIG_MODULE_IPC_ENABLED)
    if(NOT CONFIG_PROJECT_SR110_BOOTLOADER)
        target_sources(${TARGET} PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/ipc_unity_test.c
        )
    endif()
    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
