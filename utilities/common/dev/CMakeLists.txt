#SRSDK Utilities - common - dev - CMakeLists.txt

if(NOT CONFIG_PROJECT_SR110_BOOTLOADER)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/hal_common.c
    )
endif()

target_include_directories(${TARGET} PUBLIC
${CMAKE_CURRENT_LIST_DIR}
)
