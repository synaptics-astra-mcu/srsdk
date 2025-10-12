#SRSDK Utilities - host_api - service_gpio - CMakeLists.txt

if(CONFIG_MODULE_GPIO_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/service_gpio_opcodes.c
    ${CMAKE_CURRENT_LIST_DIR}/service_gpio.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
