#SRSDK Tests - unity_tests - drivers_test - image proc - CMakeLists.txt

if(CONFIG_MODULE_IMAGE_PROC_ENABLED)
    if(NOT CONFIG_PROJECT_SR110_BOOTLOADER)
        target_sources(${TARGET} PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/image_proc_unity_test.c
        )
    endif()
    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
