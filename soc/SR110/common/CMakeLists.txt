#SRSDK SOC - SR110 - common - CMakeLists.txt

add_subdirectory(include)

if(NOT CONFIG_PROJECT_SR110_BOOTLOADER)
 
    add_subdirectory(source)

    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/syna_system_init.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()