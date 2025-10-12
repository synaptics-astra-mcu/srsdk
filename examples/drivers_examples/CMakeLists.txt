#SRSDK Sample Applications - Drivers CMakeLists.txt

if(CONFIG_DRIVER_SAMPLE_APP_ENABLED)
    add_subdirectory(clk_sample_app)

    add_subdirectory(fatfs_sample_app)

    add_subdirectory(gpio_sample_app)

    add_subdirectory(i2c_sample_app)

    add_subdirectory(pinmux_sample_app)

    add_subdirectory(sdio_sample_app)

    add_subdirectory(spi_sample_app)

    add_subdirectory(uart_sample_app)

    add_subdirectory(dma_sample_app)
endif()
