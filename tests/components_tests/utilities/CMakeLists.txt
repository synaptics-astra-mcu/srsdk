# SRSDK Component - Servics tests - CMakeLists.txt

if(CONFIG_SERVICES_TEST_ENABLED)

    add_subdirectory(dmem)
    add_subdirectory(logger)
    add_subdirectory(mailbox)
    add_subdirectory(reg_logger)

endif()
