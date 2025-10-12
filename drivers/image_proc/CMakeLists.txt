#SRSDK Drivers - image_proc - CMakeLists.txt

if(CONFIG_MODULE_IMAGE_PROC_ENABLED)

    add_subdirectory(bcm)
    add_subdirectory(csihost)
    add_subdirectory(demo_task)
    add_subdirectory(dhub)
    add_subdirectory(osal)
    add_subdirectory(pipe)
    add_subdirectory(source)
    add_subdirectory(util)

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}/include
    ${CMAKE_CURRENT_LIST_DIR}/fw_include
    )
endif()
