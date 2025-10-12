#SRSDK drivers tests - image proc - CMakeLists.txt

if(CONFIG_MODULE_IMAGE_PROC_ENABLED)

    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/image_proc_test.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
