#SRSDK Drivers - ethosu_core_driver - CMakeLists.txt

if(CONFIG_MODULE_ARM_NPU_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/ethosu_device_u55_u65.c
    ${CMAKE_CURRENT_LIST_DIR}/ethosu_driver.c
    ${CMAKE_CURRENT_LIST_DIR}/ethosu_pmu.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
