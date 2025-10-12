# SRSDK Unity tests - CMakeLists.txt

if(CONFIG_BUILD_TYPE_UNITESTDEBUG)

    add_subdirectory(dmem)
    add_subdirectory(logger)
    add_subdirectory(mailbox)
    add_subdirectory(reg_logger)

    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/services_unity_test.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )

endif()
