# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

# ==============================================================================
#  Configuration Setup Module
# ------------------------------------------------------------------------------
#  Handles configuration header parsing for both SDK and Example builds.
#  
#  For SDK builds:
#      - Parses SDK config.h from build directory
#  
#  For Example builds:
#      - Sets up INSTALL_ROOT based on BOARD and BUILD_TYPE configuration
#      - Parses SDK config.h from installed SDK
#      - Optionally parses example-specific config if available
#
#  Exports variables:
#      - INSTALL_ROOT (for Example builds)
#      - CONFIG_HEADER (path to SDK config)
#      - All parsed configuration variables from config headers
# ==============================================================================

macro(setup_configs)
    if(${BUILD} STREQUAL "SRSDK")
        # =====================================================================
        # SDK Build: Only parse SDK config
        # =====================================================================
        set(CONFIG_HEADER "${CMAKE_SOURCE_DIR}/build/config.h")
        
        if(NOT EXISTS "${CONFIG_HEADER}")
            message(FATAL_ERROR "SDK config.h not found at ${CONFIG_HEADER}")
        endif()
        
        message(STATUS "Parsing SDK config: ${CONFIG_HEADER}")
        parse_config_header(${CONFIG_HEADER})

    else()
        # =====================================================================
        # Example Build: Parse both SDK config and example config
        # =====================================================================

        # ----------------------------------------------------------
        # Step 1: Determine board name
        # ----------------------------------------------------------
        if(BOARD_NAME)
            set(_sdk_board "${CONFIG_BOARD_UPPER}")
        elseif(DEFINED BOARD)
            set(_sdk_board "${BOARD}")
        else()
            message(FATAL_ERROR 
                "Neither BOARD_NAME nor BOARD is defined.\n"
                "Please run board configuration setup before config parsing."
            )
        endif()

        # When BOARD is passed as empty from Make, recover board from generated config
        if(NOT _sdk_board)
            set(_example_cfg "${CMAKE_SOURCE_DIR}/build/config.h")
            if(EXISTS "${_example_cfg}")
                file(STRINGS "${_example_cfg}" _cfg_board_line
                    REGEX "^#define CONFIG_BOARD \"[^\"]+\"")
                if(_cfg_board_line)
                    string(REGEX REPLACE "^#define CONFIG_BOARD \"([^\"]+)\"$" "\\1"
                        _sdk_board "${_cfg_board_line}")
                endif()
            endif()
        endif()
        if(_sdk_board)
            string(TOUPPER "${_sdk_board}" _sdk_board)
        endif()

        # ----------------------------------------------------------
        # Step 2: Determine build type (NEW)
        # ----------------------------------------------------------
        set(_sdk_build_type "")
        set(_sdk_build_type "${CURRENT_BUILD_TYPE}")

        # ----------------------------------------------------------
        # Step 3: Construct install root paths
        # ----------------------------------------------------------
        if(USE_PREINSTALLED_SDK)
            if(_sdk_build_type)
                set(_primary_install_root  "${SRSDK_DIR}/install/${_sdk_board}/${_sdk_build_type}")
                set(_fallback_install_root "${CMAKE_CURRENT_LIST_DIR}/install/${_sdk_board}/${_sdk_build_type}")
                # Also try without build type subdirectory for backward compatibility
                set(_legacy_primary_root   "${SRSDK_DIR}/install/${_sdk_board}")
                set(_legacy_fallback_root  "${CMAKE_CURRENT_LIST_DIR}/install/${_sdk_board}")
            else()
                set(_primary_install_root  "${SRSDK_DIR}/install/${_sdk_board}")
                set(_fallback_install_root "${CMAKE_CURRENT_LIST_DIR}/install/${_sdk_board}")
            endif()
        else()
            if(_sdk_build_type)
                set(_primary_install_root  "${CMAKE_CURRENT_LIST_DIR}/install/${_sdk_board}/${_sdk_build_type}")
                set(_fallback_install_root "${SRSDK_DIR}/install/${_sdk_board}/${_sdk_build_type}")
                set(_legacy_primary_root   "${CMAKE_CURRENT_LIST_DIR}/install/${_sdk_board}")
                set(_legacy_fallback_root  "${SRSDK_DIR}/install/${_sdk_board}")
            else()
                set(_primary_install_root  "${CMAKE_CURRENT_LIST_DIR}/install/${_sdk_board}")
                set(_fallback_install_root "${SRSDK_DIR}/install/${_sdk_board}")
            endif()
        endif()

        # ----------------------------------------------------------
        # Step 4: Validate install root
        # ----------------------------------------------------------
        set(_sdk_required_files
            "config.h"
            "lib/cmake/SynapticsSDK/SynapticsSDKTargets.cmake"
            "include/board/${_sdk_board}"
        )

        # Check primary path
        set(_primary_valid TRUE)
        foreach(_rel IN LISTS _sdk_required_files)
            if(NOT EXISTS "${_primary_install_root}/${_rel}")
                set(_primary_valid FALSE)
                break()
            endif()
        endforeach()

        if(_primary_valid)
            set(INSTALL_ROOT "${_primary_install_root}")
        else()
            # Check fallback path
            set(_fallback_valid TRUE)
            foreach(_rel IN LISTS _sdk_required_files)
                if(NOT EXISTS "${_fallback_install_root}/${_rel}")
                    set(_fallback_valid FALSE)
                    break()
                endif()
            endforeach()

            if(_fallback_valid)
                set(INSTALL_ROOT "${_fallback_install_root}")
                message(WARNING
                    "Primary INSTALL_ROOT is incomplete: ${_primary_install_root}\n"
                    "Falling back to: ${_fallback_install_root}"
                )
            # Check legacy paths (backward compatibility)
            elseif(DEFINED _legacy_primary_root)
                set(_legacy_primary_valid TRUE)
                foreach(_rel IN LISTS _sdk_required_files)
                    if(NOT EXISTS "${_legacy_primary_root}/${_rel}")
                        set(_legacy_primary_valid FALSE)
                        break()
                    endif()
                endforeach()

                if(_legacy_primary_valid)
                    set(INSTALL_ROOT "${_legacy_primary_root}")
                    message(STATUS
                        "Using legacy INSTALL_ROOT (without build type subdirectory): ${_legacy_primary_root}"
                    )
                else()
                    set(_legacy_fallback_valid TRUE)
                    foreach(_rel IN LISTS _sdk_required_files)
                        if(NOT EXISTS "${_legacy_fallback_root}/${_rel}")
                            set(_legacy_fallback_valid FALSE)
                            break()
                        endif()
                    endforeach()

                    if(_legacy_fallback_valid)
                        set(INSTALL_ROOT "${_legacy_fallback_root}")
                        message(WARNING
                            "Using legacy fallback INSTALL_ROOT: ${_legacy_fallback_root}"
                        )
                    else()
                        set(INSTALL_ROOT "${_primary_install_root}")
                        message(WARNING
                            "All SDK install roots look incomplete.\n"
                            "Primary:         ${_primary_install_root}\n"
                            "Fallback:        ${_fallback_install_root}\n"
                            "Legacy Primary:  ${_legacy_primary_root}\n"
                            "Legacy Fallback: ${_legacy_fallback_root}\n"
                            "Continuing with primary path."
                        )
                    endif()
                endif()
            else()
                set(INSTALL_ROOT "${_primary_install_root}")
                message(WARNING
                    "Both SDK install roots look incomplete.\n"
                    "Primary:  ${_primary_install_root}\n"
                    "Fallback: ${_fallback_install_root}\n"
                    "Continuing with primary path."
                )
            endif()
        endif()

        set(CONFIG_HEADER "${INSTALL_ROOT}/config.h")
        message(STATUS "Using INSTALL_ROOT: ${INSTALL_ROOT}")
        if(_sdk_build_type)
            message(STATUS "    Board:      ${_sdk_board}")
            message(STATUS "    Build Type: ${_sdk_build_type}")
        endif()

        # ----------------------------------------------------------
        # Step 5: Parse configurations
        # ----------------------------------------------------------
        # Parse SDK config from installed SDK
        if(EXISTS "${CONFIG_HEADER}")
            message(STATUS "Parsing SDK config: ${CONFIG_HEADER}")
            parse_config_header(${CONFIG_HEADER})
        else()
            message(WARNING 
                "SDK config.h not found at ${CONFIG_HEADER}\n"
                "This may indicate SDK installation is incomplete."
            )
        endif()

        # Always parse example-specific config for example builds
        set(EXAMPLE_CONFIG_HEADER "${CMAKE_SOURCE_DIR}/build/config.h")
        if(EXISTS "${EXAMPLE_CONFIG_HEADER}")
            message(STATUS "Parsing example-specific config: ${EXAMPLE_CONFIG_HEADER}")
            parse_config_header(${EXAMPLE_CONFIG_HEADER})
        else()
            message(STATUS "No example-specific config.h found at ${EXAMPLE_CONFIG_HEADER}")
            message(STATUS "Using SDK config only")
        endif()
    endif()
endmacro()