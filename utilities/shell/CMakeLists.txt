#SRSDK Utilities - shell - CMakeLists.txt

if(NOT CONFIG_PROJECT_SR110_BOOTLOADER)
    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
