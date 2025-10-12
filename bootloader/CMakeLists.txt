#SRSDK - BOOTLOADER - CMakeLists.txt

if(CONFIG_PROJECT_SR110_BOOTLOADER)
    if(CONFIG_SOC_SR110)
        add_subdirectory(SR110)
    endif()

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
