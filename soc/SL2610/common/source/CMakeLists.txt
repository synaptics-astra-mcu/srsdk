# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK SOC - SL2610 - common - source - CMakeLists.txt

target_sources(soc PRIVATE
${CMAKE_CURRENT_LIST_DIR}/sl2610_device.c
${CMAKE_CURRENT_LIST_DIR}/sl2610_clk.c
)
