# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK - BOOTLOADER_SL2610 - CMakeLists.txt

add_subdirectory(drivers)

target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/bootloader/hw/${CONFIG_BOARD_UPPER}/hw_init.c
    ${CMAKE_CURRENT_LIST_DIR}/bootloader/source/main.c
    ${CMAKE_CURRENT_LIST_DIR}/bootloader/source/mpu.c
    ${CMAKE_CURRENT_LIST_DIR}/bootloader/source/utils.c
    ${CMAKE_CURRENT_LIST_DIR}/bootloader/source/dev_xspi.c
    ${CMAKE_CURRENT_LIST_DIR}/device/startup_sl2610_hw_platform.c
    ${CMAKE_CURRENT_LIST_DIR}/device/system_sl2610_hw_platform.c
    ${CMAKE_SOURCE_DIR}/soc/${CONFIG_PROJECT_UPPER}/common/source/sl2610_clk.c
    ${CMAKE_SOURCE_DIR}/soc/${CONFIG_PROJECT_UPPER}/common/source/sl2610_device.c
    ${CMAKE_SOURCE_DIR}/soc/${CONFIG_PROJECT_UPPER}/common/security/secure_definition.c
)

target_include_directories(sdk_includes INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}/config>
    $<INSTALL_INTERFACE:include/bootloader/SL2619>
)

target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}/
    ${CMAKE_CURRENT_LIST_DIR}/device
    ${CMAKE_CURRENT_LIST_DIR}/config
    ${CMAKE_CURRENT_LIST_DIR}/bootloader/include
    ${CMAKE_CURRENT_LIST_DIR}/bootloader/hw/${CONFIG_BOARD_UPPER}
    ${CMAKE_SOURCE_DIR}/soc/${CONFIG_PROJECT_UPPER}/common/security/
    ${CMAKE_SOURCE_DIR}/soc/${CONFIG_PROJECT_UPPER}/ca55/include
    ${CMAKE_SOURCE_DIR}/drivers/crypto/seclib/inc
    ${CMAKE_SOURCE_DIR}/drivers/crypto/seclib/inc/seclib
    ${CMAKE_SOURCE_DIR}/drivers/crypto/seclib/inc/psa
    ${CMAKE_SOURCE_DIR}/utilities/logger
)

if(CONFIG_SECLIB_ENABLED)
    set(SEC_LIB_FILES
        "${CMAKE_SOURCE_DIR}/drivers/crypto/seclib/lib/libseclib.a"
        CACHE STRING "seclib library"
    )

    set(SEC_LIB_FILES "${SEC_LIB_FILES}" CACHE STRING "seclib library")
else()
    set(SEC_LIB_FILES "" CACHE STRING "seclib library")
endif()

add_dependencies(${TARGET} utilities os drivers off_chip_components third_party board)

target_link_options(${TARGET} PRIVATE -Wl,--start-group)

target_link_libraries(${TARGET} PRIVATE
    -Wl,--whole-archive
    drivers utilities third_party sdk_includes off_chip_components board os ${SEC_LIB_FILES}
    -Wl,--no-whole-archive
)

target_link_options(${TARGET} PRIVATE -Wl,--end-group)
