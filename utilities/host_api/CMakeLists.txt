#SRSDK Utilities - host_api - CMakeLists.txt

if(CONFIG_MODULE_HOST_API_ENABLED)
    add_subdirectory(services/service_flash_aux)
    add_subdirectory(services/service_fw_update)
    add_subdirectory(services/service_gpio)
    add_subdirectory(services/service_i2s)
    add_subdirectory(services/service_img_sensor)
    add_subdirectory(services/service_logger)
    add_subdirectory(services/service_pinmux)
    add_subdirectory(services/service_pwr_mng)
    add_subdirectory(services/service_system)
    add_subdirectory(services/service_timer)
    add_subdirectory(services/service_uc_manager)
    add_subdirectory(services/service_watchdog)

    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/host_api.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
