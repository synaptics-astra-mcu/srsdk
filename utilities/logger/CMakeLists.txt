#SRSDK Utilities - logger - CMakeLists.txt

if(CONFIG_MODULE_LOGGER_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/logger.c
    )
endif()

target_include_directories(${TARGET} PUBLIC
${CMAKE_CURRENT_LIST_DIR}
)