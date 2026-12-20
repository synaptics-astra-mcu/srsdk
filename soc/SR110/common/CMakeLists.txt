# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK SOC - SR110 - common - CMakeLists.txt

add_subdirectory(include)
add_subdirectory(source)

# target_sources(soc PRIVATE
#     ${CMAKE_CURRENT_LIST_DIR}/syna_system_init.c
# )

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/soc/SR110/common>
)
