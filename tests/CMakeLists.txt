#SRSDK Tests CMakeLists.txt

if(CONFIG_BUILD_TYPE_UNITESTDEBUG)

    add_subdirectory(unity_tests)
    add_subdirectory(components_tests)

endif()
