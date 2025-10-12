#SRSDK Drivers - io_expander - CMakeLists.txt

if(CONFIG_MODULE_I2C_ENABLED)
    if(NOT CONFIG_PROJECT_SR110_BOOTLOADER)
        target_sources(${TARGET} PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/io_expander.c
        )

        target_include_directories(${TARGET} PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}
        )
    endif()
endif()
