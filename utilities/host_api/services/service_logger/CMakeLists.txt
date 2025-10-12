#SRSDK Utilities - host_api - service_logger - CMakeLists.txt

if(CONFIG_MODULE_LOGGER_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/service_logger_opcodes.c
    ${CMAKE_CURRENT_LIST_DIR}/service_logger.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
