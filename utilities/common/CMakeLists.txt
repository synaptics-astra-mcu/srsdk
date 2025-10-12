#SRSDK Utilities - common - CMakeLists.txt

add_subdirectory(dev)
add_subdirectory(api)
add_subdirectory(fw_error)

target_sources(${TARGET} PRIVATE
${CMAKE_CURRENT_LIST_DIR}/sys_override.c
)

if(NOT CONFIG_PROJECT_SR110_BOOTLOADER)
    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
