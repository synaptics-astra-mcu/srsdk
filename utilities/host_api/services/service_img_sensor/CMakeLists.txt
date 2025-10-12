#SRSDK Utilities - host_api - service_image_sensor - CMakeLists.txt

if(CONFIG_MODULE_IMAGE_SENSOR_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/service_img_sensor_opcodes.c
    ${CMAKE_CURRENT_LIST_DIR}/service_img_sensor.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
