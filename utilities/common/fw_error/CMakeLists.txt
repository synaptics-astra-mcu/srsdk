#SRSDK Utilities - common - fw_error - CMakeLists.txt

if(NOT CONFIG_PROJECT_SR110_BOOTLOADER)

    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/fw_error.c
    )

endif()
