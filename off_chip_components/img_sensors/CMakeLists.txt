#SRSDK Off-Chip-Components - img_sensors - CMakeLists.txt

if(CONFIG_MODULE_IMAGE_SENSOR_ENABLED)
    add_subdirectory(common)
    add_subdirectory(h63)
    add_subdirectory(k251)
    add_subdirectory(k351)
    add_subdirectory(ov02c10)
    add_subdirectory(ov5647)
endif()
