# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Utilities - image_processing - post_process - CMakeLists.txt

target_sources(utilities PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/nms.c
    ${CMAKE_CURRENT_LIST_DIR}/motion_detector.c
    ${CMAKE_CURRENT_LIST_DIR}/tracker_manager.c
    ${CMAKE_CURRENT_LIST_DIR}/post_process.c
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/utilities/image_processing/post_process>
)