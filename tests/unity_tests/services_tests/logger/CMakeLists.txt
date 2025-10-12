#SRSDK Tests - unity tests - services test - logger - CMakeLists.txt

if(CONFIG_MODULE_LOGGER_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/logger_unity_test.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}/
    )
endif()