# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK Drivers - dma - CMakeLists.txt

target_sources(${TARGET} PRIVATE
${CMAKE_CURRENT_LIST_DIR}/dma.c
${CMAKE_CURRENT_LIST_DIR}/dma_channel.c
${CMAKE_CURRENT_LIST_DIR}/mem_attrib_tt.c
)

target_include_directories(${TARGET} PUBLIC
${CMAKE_CURRENT_LIST_DIR}
)
