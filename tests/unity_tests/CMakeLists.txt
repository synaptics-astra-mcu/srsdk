# SRSDK Unity tests - CMakeLists.txt

if(CONFIG_BUILD_TYPE_UNITESTDEBUG)

    add_subdirectory(drivers_tests)
    add_subdirectory(services_tests)

    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/unity_tests_main.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )

endif()
