# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK SOC - SR110 - common - source - CMakeLists.txt

target_sources(soc PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/sr110_device.c
    ${CMAKE_CURRENT_LIST_DIR}/sr110_clk.c
)
