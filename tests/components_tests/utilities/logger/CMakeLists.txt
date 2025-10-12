#SRSDK Tests - components_test - services - logger - CMakeLists.txt

if(CONFIG_MODULE_LOGGER_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/logger_test.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}/
    )
endif()