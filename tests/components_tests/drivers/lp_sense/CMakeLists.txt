#SRSDK Drivers - lp_sense - CMakeLists.txt

if(CONFIG_MODULE_LP_SENSE_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/lp_sense_test.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
