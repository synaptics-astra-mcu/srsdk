#SRSDK Utilities - host_api - service_pinmux - CMakeLists.txt

if(CONFIG_MODULE_PINMUX_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/service_pinmux_opcodes.c
    ${CMAKE_CURRENT_LIST_DIR}/service_pinmux.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
