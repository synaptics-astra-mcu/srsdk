# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK - BOOTLOADER_SR110 - CMakeLists.txt

add_subdirectory(bootloader)
add_subdirectory(drivers)
add_subdirectory(device)

target_include_directories(${TARGET} PUBLIC
${CMAKE_CURRENT_SOURCE_DIR}
${CMAKE_CURRENT_SOURCE_DIR}/config
${CMAKE_CURRENT_SOURCE_DIR}/include
${CMAKE_SOURCE_DIR}/utilities/logger
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/config>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/include>
    $<INSTALL_INTERFACE:include/bootloader/SR110>
)

add_dependencies(${TARGET} utilities drivers os third_party)

target_link_options(${TARGET} PRIVATE -Wl,--start-group)

target_link_libraries(${TARGET} PRIVATE
    -Wl,--whole-archive
    drivers os utilities third_party sdk_includes
    -Wl,--no-whole-archive
)

target_link_options(${TARGET} PRIVATE -Wl,--end-group)
