#SRSDK SOC - CMakeLists.txt

if(CONFIG_SOC_SR110)
    add_subdirectory(SR110)
endif()

if(NOT CONFIG_PROJECT_SR110_BOOTLOADER)
    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
