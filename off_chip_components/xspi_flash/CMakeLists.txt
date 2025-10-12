#SRSDK Off-Chip-Components - xspi_flash - CMakeLists.txt

if(CONFIG_MODULE_XSPI_ENABLED)
    if(NOT CONFIG_PROJECT_SR110_BOOTLOADER)
        target_sources(${TARGET} PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/xspi_flash.c
        ${CMAKE_CURRENT_LIST_DIR}/xspic.c
        )

        target_include_directories(${TARGET} PUBLIC
        ${CMAKE_CURRENT_LIST_DIR}
        )
    endif()
endif()
