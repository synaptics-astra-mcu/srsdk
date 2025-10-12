#SRSDK Drivers - gpio - CMakeLists.txt

if(CONFIG_MODULE_GPIO_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/gpio_test.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}/
    )
endif()
