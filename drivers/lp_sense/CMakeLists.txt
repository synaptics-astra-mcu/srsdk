# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Drivers - lp_sense - CMakeLists.txt

target_sources(drivers PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/fvf_sense.c
    ${CMAKE_CURRENT_LIST_DIR}/image_sense.c
    ${CMAKE_CURRENT_LIST_DIR}/memory_if_sense.c
    ${CMAKE_CURRENT_LIST_DIR}/sense_data_flow.c
    ${CMAKE_CURRENT_LIST_DIR}/programmer_sense.c
    ${CMAKE_CURRENT_LIST_DIR}/lp_sense.c
    ${CMAKE_CURRENT_LIST_DIR}/cdm_sense.c
    ${CMAKE_CURRENT_LIST_DIR}/block2x2_sense.c
    ${CMAKE_CURRENT_LIST_DIR}/iif_sense.c
    ${CMAKE_CURRENT_LIST_DIR}/lp_sense_reset_defaults.c
)

if(CONFIG_MODULE_JPEG_ENCODER_ENABLED)
    target_sources(drivers PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/jpeg_encoder.c
    )
endif()

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/drivers/lp_sense>
)
