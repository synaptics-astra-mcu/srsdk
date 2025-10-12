#SRSDK Drivers - lp_sense - CMakeLists.txt

if(CONFIG_MODULE_LP_SENSE_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/fvf_sense.c
    ${CMAKE_CURRENT_LIST_DIR}/image_sense.c
    ${CMAKE_CURRENT_LIST_DIR}/memory_if_sense.c
    ${CMAKE_CURRENT_LIST_DIR}/sense_data_flow.c
    ${CMAKE_CURRENT_LIST_DIR}/programmer_sense.c
    ${CMAKE_CURRENT_LIST_DIR}/lp_sense.c
    ${CMAKE_CURRENT_LIST_DIR}/cdm_sense.c
    ${CMAKE_CURRENT_LIST_DIR}/block2x2_sense.c
    ${CMAKE_CURRENT_LIST_DIR}/iif_sense.c
    )
if(CONFIG_MODULE_JPEG_ENCODER_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/jpeg_encoder.c
    )
endif()
    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
