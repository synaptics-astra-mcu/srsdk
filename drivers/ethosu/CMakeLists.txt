#SRSDK Drivers - ethosu - CMakeLists.txt

if(CONFIG_MODULE_ETHOS_U_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/ethosu_drv_init.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
