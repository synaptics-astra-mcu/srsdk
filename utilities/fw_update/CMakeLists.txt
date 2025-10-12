#SRSDK Utilities - fw_update - CMakeLists.txt

if(CONFIG_MODULE_FW_UPDATE_ENABLED)
    if(NOT CONFIG_PROJECT_SR110_BOOTLOADER)
        target_sources(${TARGET} PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/fw_update.c
        )
    endif()

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
