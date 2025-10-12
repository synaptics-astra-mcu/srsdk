#SRSDK Utilities - host_api - service_i2s - CMakeLists.txt

if(CONFIG_MODULE_I2S_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/service_i2s_opcodes.c
    ${CMAKE_CURRENT_LIST_DIR}/service_i2s.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
