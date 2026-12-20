# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Drivers - image_proc - demo_task - CMakeLists.txt

if (CONFIG_UNITY_TEST)
    target_sources(drivers PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/imgproc_demo_rx.c
    )
endif()
