#SRSDK SOC - SR110 - common - include - CMakeLists.txt
 
add_subdirectory(registers)
 
if(NOT CONFIG_PROJECT_SR110_BOOTLOADER)
    target_include_directories(${TARGET} PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}
        )
endif()