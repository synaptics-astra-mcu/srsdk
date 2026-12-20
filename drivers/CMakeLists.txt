# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

# SRSDK Drivers - CMakeLists.txt

# ------------------------------------------------------------------------------
# Gate drivers module based on selected components
# ------------------------------------------------------------------------------
set(_DRIVERS_ENABLED FALSE)

if(DEFINED CONFIG_MODULE_ADC_ENABLED AND CONFIG_MODULE_ADC_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_AON_ENABLED AND CONFIG_MODULE_AON_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_CACHE_ENABLED AND CONFIG_MODULE_CACHE_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_CAN_ENABLED AND CONFIG_MODULE_CAN_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_CLK_ENABLED AND CONFIG_MODULE_CLK_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_CRYPTO_ENABLED AND CONFIG_MODULE_CRYPTO_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_DMA_ENABLED AND CONFIG_MODULE_DMA_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_LCDC_ENABLED AND CONFIG_MODULE_LCDC_ENABLED)
    set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_DMIC_ENABLED AND CONFIG_MODULE_DMIC_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_EMMC_ENABLED AND CONFIG_MODULE_EMMC_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_ETHOSU_ENABLED AND CONFIG_MODULE_ETHOSU_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_ETHOSU_CORE_DRIVER_ENABLED AND CONFIG_MODULE_ETHOSU_CORE_DRIVER_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_FC_ENABLED AND CONFIG_MODULE_FC_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_GPIO_ENABLED AND CONFIG_MODULE_GPIO_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_HW_SEM_ENABLED AND CONFIG_MODULE_HW_SEM_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_I2C_ENABLED AND CONFIG_MODULE_I2C_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_I2S_ENABLED AND CONFIG_MODULE_I2S_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_IMAGE_PROC_ENABLED AND CONFIG_MODULE_IMAGE_PROC_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_IPC_ENABLED AND CONFIG_MODULE_IPC_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_IPC_V2_ENABLED AND CONFIG_MODULE_IPC_V2_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_IRQ_ENABLED AND CONFIG_MODULE_IRQ_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_LP_SENSE_ENABLED AND CONFIG_MODULE_LP_SENSE_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_MIC_ENABLED AND CONFIG_MODULE_MIC_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_MPU_ENABLED AND CONFIG_MODULE_MPU_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_PINMUX_ENABLED AND CONFIG_MODULE_PINMUX_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_PMU_ENABLED AND CONFIG_MODULE_PMU_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_PPU_ENABLED AND CONFIG_MODULE_PPU_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_PWR_MNG_ENABLED AND CONFIG_MODULE_PWR_MNG_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_SDIO_ENABLED AND CONFIG_MODULE_SDIO_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_SPI_ENABLED AND CONFIG_MODULE_SPI_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_SPWM_ENABLED AND CONFIG_MODULE_SPWM_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_TIMER_ENABLED AND CONFIG_MODULE_TIMER_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_UART_ENABLED AND CONFIG_MODULE_UART_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_USB_ENABLED AND CONFIG_MODULE_USB_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_WATCHDOG_ENABLED AND CONFIG_MODULE_WATCHDOG_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
elseif(DEFINED CONFIG_MODULE_XSPI_ENABLED AND CONFIG_MODULE_XSPI_ENABLED)
	set(_DRIVERS_ENABLED TRUE)
endif()

if(NOT _DRIVERS_ENABLED)
	message(STATUS "Skipping drivers directory; all supported modules are disabled")
	return()
endif()

message(STATUS "Including drivers module (at least one driver component enabled)")

# Always create drivers library (allow empty)
add_library(drivers STATIC)
add_library(syna::drivers ALIAS drivers)

set_target_properties(drivers PROPERTIES
    OUTPUT_NAME "drivers"
    ARCHIVE_OUTPUT_DIRECTORY "${OUT_DIR}/lib"
)

# Set extension based on Kconfig compiler
if(CONFIG_COMPILER STREQUAL "ac6")
    set_target_properties(drivers PROPERTIES PREFIX "" SUFFIX ".lib")
elseif(CONFIG_COMPILER STREQUAL "gcc")
    set_target_properties(drivers PROPERTIES PREFIX "lib" SUFFIX ".a")
elseif(CONFIG_COMPILER STREQUAL "llvm")
    set_target_properties(drivers PROPERTIES PREFIX "lib" SUFFIX ".a")
endif()

target_include_directories(drivers PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_LIST_DIR}>
    $<INSTALL_INTERFACE:include/drivers>
)

include(${CMAKE_CURRENT_LIST_DIR}/driver_include.cmake)

# ------ Driver auto-discovery ------
file(GLOB driver_dirs LIST_DIRECTORIES true "${CMAKE_CURRENT_LIST_DIR}/*")
set(_driver_header_install_dirs "")

foreach(driver_dir ${driver_dirs})

    if(NOT IS_DIRECTORY "${driver_dir}")
        continue()
    endif()

    get_filename_component(driver_name "${driver_dir}" NAME)

    if(driver_name MATCHES "^(CMakeFiles|build|out)$")
        continue()
    endif()

    string(TOUPPER "${driver_name}" DRIVER_UC)

    set(CONFIG_VAR "CONFIG_MODULE_${DRIVER_UC}_ENABLED")

    set(DRIVER_ENABLED FALSE)
    if(DEFINED ${CONFIG_VAR} AND ${CONFIG_VAR})
        set(DRIVER_ENABLED TRUE)
    endif()

    set(DRIVER_STUB_FILE "${driver_dir}/${driver_name}_stub.c")

    if(DRIVER_ENABLED)
        # If it has a CMakeLists.txt, include it
        if(EXISTS "${driver_dir}/CMakeLists.txt")
            add_subdirectory("${driver_dir}")
            list(APPEND _driver_header_install_dirs "${driver_dir}")
            message(STATUS "Including driver: ${driver_name}")
        endif()
    elseif(EXISTS "${DRIVER_STUB_FILE}")
        target_sources(drivers PRIVATE
            ${DRIVER_STUB_FILE}
        )
        target_include_directories(sdk_includes INTERFACE
            $<BUILD_INTERFACE:${driver_dir}>
            $<INSTALL_INTERFACE:include/drivers/${driver_name}>
        )
        list(APPEND _driver_header_install_dirs "${driver_dir}")
        message(STATUS "Including driver stub: ${driver_name} (${driver_name}_stub.c)")
    else()
        message(STATUS "Skipping driver: ${driver_name} (CONFIG_MODULE_${DRIVER_UC}_ENABLED=OFF)")
        continue()
    endif()

endforeach()

target_link_libraries(drivers PUBLIC sdk_includes)

# Add stub only if no real source files were added
get_target_property(collected_sources drivers SOURCES)

set(real_sources "")
foreach(src IN LISTS collected_sources)
    if(src MATCHES "\\.(c|cpp|cc|cxx)$")
        list(APPEND real_sources "${src}")
    endif()
endforeach()

if(NOT real_sources)
    target_sources(drivers PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/drivers_stub.c
    )
endif()

# ---- Export + Install ----
install(TARGETS drivers
    EXPORT SynapticsSDKTargets
    ARCHIVE DESTINATION lib
    INCLUDES DESTINATION include
    LIBRARY DESTINATION lib
)

list(REMOVE_DUPLICATES _driver_header_install_dirs)
foreach(_driver_header_dir IN LISTS _driver_header_install_dirs)
    get_filename_component(_driver_name "${_driver_header_dir}" NAME)
    install(DIRECTORY
        "${_driver_header_dir}/"
        DESTINATION "include/drivers/${_driver_name}"
        FILES_MATCHING
        PATTERN "*.h"
        PATTERN "*.hpp"
    )
endforeach()
