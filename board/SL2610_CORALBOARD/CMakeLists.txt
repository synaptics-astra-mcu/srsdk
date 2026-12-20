# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK - Board - SL2610_CORALBOARD - CMakeLists.txt

target_sources(board PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/board.c
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/board/SL2610_CORALBOARD>
)
