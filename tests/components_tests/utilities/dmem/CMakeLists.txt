#SRSDK Tests - components_test - services - dmem - CMakeLists.txt

if(CONFIG_MODULE_DMEM_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/dmem_test.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}/
    )
endif()