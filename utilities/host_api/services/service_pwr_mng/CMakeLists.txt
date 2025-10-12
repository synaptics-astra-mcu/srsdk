#SRSDK Utilities - host_api - service_pwr_mng - CMakeLists.txt

if(CONFIG_MODULE_PWR_MNG_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/service_pwr_mng_opcodes.c
    ${CMAKE_CURRENT_LIST_DIR}/service_pwr_mng.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
