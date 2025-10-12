#SRSDK Utilities - flash_aux - CMakeLists.txt

if(CONFIG_MODULE_FLASH_AUX_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/flash_aux.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
