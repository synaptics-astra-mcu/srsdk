#SRSDK Common Drivers - I2S - CMakeLists.txt

if(CONFIG_MODULE_I2S_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/i2s.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
