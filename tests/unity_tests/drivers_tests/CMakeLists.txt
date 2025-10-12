# SRSDK tests - Unity tests - drivers tests - CMakeLists.txt

if (CONFIG_DRIVERS_TEST_ENABLED)

    add_subdirectory(aon)
    add_subdirectory(cache)
    add_subdirectory(clk)
    add_subdirectory(gpio)
    add_subdirectory(i2c)
    add_subdirectory(image_proc)
    add_subdirectory(ipc)
    add_subdirectory(irq)
    add_subdirectory(lp_sense)
    add_subdirectory(mpu)
    add_subdirectory(pinmux)
    add_subdirectory(pmu)
    add_subdirectory(timer)
    add_subdirectory(uart)
    add_subdirectory(watchdog)
    add_subdirectory(sdio)
    add_subdirectory(spi)

    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/drivers_unity_test.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )

endif()
