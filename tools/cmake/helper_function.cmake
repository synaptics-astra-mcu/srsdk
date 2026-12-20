# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

# ==============================================================================
#  Configuration & Module Helper Functions
# ------------------------------------------------------------------------------
#  Provides utilities for:
#    - Parsing Kconfig-style defconfig files
#    - Discovering enabled modules
#    - Querying module enablement status from CMake
# ==============================================================================

# ==============================================================================
#  Defconfig Parser
# ------------------------------------------------------------------------------
#  Parses a Kconfig-style defconfig file and extracts enabled modules and
#  configuration symbols.
#
#  Notes:
#      - Commented and empty lines are ignored
#      - Modules are normalized to lowercase for consistent lookup
# ==============================================================================

function(parse_defconfig DEFCONFIG_FILE)

    # --------------------------------------------------------------------------
    # Input Validation
    # --------------------------------------------------------------------------
    if(NOT EXISTS "${DEFCONFIG_FILE}")
        message(WARNING
            "Defconfig file not found: ${DEFCONFIG_FILE}"
        )
        return()
    endif()

    # --------------------------------------------------------------------------
    # Read and Tokenize File
    # --------------------------------------------------------------------------
    file(READ "${DEFCONFIG_FILE}" CONFIG_CONTENT)
    string(REPLACE "\n" ";" CONFIG_LINES "${CONFIG_CONTENT}")

    # --------------------------------------------------------------------------
    # Reset Exported State
    # --------------------------------------------------------------------------
    set(ENABLED_MODULES     "" PARENT_SCOPE)
    set(ENABLED_CONFIG_MAP  "" PARENT_SCOPE)

    set(MODULES_LIST "")
    set(CONFIG_MAP   "")

    # --------------------------------------------------------------------------
    # Parse Configuration Entries
    # --------------------------------------------------------------------------
    foreach(LINE ${CONFIG_LINES})

        string(STRIP "${LINE}" LINE)

        # Skip empty or commented lines
        if(LINE STREQUAL "" OR LINE MATCHES "^#")
            continue()
        endif()

        # Match CONFIG_<KEY>=<VALUE>
        if(LINE MATCHES "^CONFIG_([A-Za-z0-9_]+)=(y|m|n|[0-9]+)$")

            string(REGEX REPLACE "^CONFIG_([A-Za-z0-9_]+)=(.+)$" "\\1" KEY   "${LINE}")
            string(REGEX REPLACE "^CONFIG_([A-Za-z0-9_]+)=(.+)$" "\\2" VALUE "${LINE}")

            # ------------------------------------------------------------------
            # Explicit module enable flags: MODULE_<X>_ENABLED=y
            # ------------------------------------------------------------------
            if(KEY MATCHES "^MODULE_(.+)_ENABLED$"
                AND (VALUE STREQUAL "y" OR VALUE STREQUAL "1"))

                string(REGEX REPLACE "^MODULE_(.+)_ENABLED$" "\\1" MODULE_NAME "${KEY}")
                string(TOLOWER "${MODULE_NAME}" MODULE_LOWER)

                list(APPEND MODULES_LIST "${MODULE_LOWER}")
                list(APPEND CONFIG_MAP   "${MODULE_LOWER}:${KEY}")

            # ------------------------------------------------------------------
            # Generic CONFIG_<X>=y treated as module enablement
            # ------------------------------------------------------------------
            elseif(VALUE STREQUAL "y")

                string(TOLOWER "${KEY}" KEY_LOWER)
                list(APPEND MODULES_LIST "${KEY_LOWER}")
                list(APPEND CONFIG_MAP   "${KEY_LOWER}:${VALUE}")

            # ------------------------------------------------------------------
            # Non-module configuration entry
            # ------------------------------------------------------------------
            else()
                list(APPEND CONFIG_MAP "${KEY}:${VALUE}")
            endif()

        endif()
    endforeach()

    # --------------------------------------------------------------------------
    # Export Parsed State
    # --------------------------------------------------------------------------
    set(ENABLED_MODULES     "${MODULES_LIST}" PARENT_SCOPE)
    set(ENABLED_CONFIG_MAP "${CONFIG_MAP}"   PARENT_SCOPE)

    message(STATUS
        "Enabled modules from defconfig: ${MODULES_LIST}"
    )

endfunction()


# ==============================================================================
#  Module Enablement Query
# ------------------------------------------------------------------------------
#  Checks whether a given module name exists in ENABLED_MODULES.
#
#  Usage:
#      is_module_enabled(foo RESULT)
# ==============================================================================

function(is_module_enabled MODULE_NAME RESULT_VAR)

    set(${RESULT_VAR} FALSE PARENT_SCOPE)

    foreach(ENABLED_MODULE ${ENABLED_MODULES})
        if(ENABLED_MODULE STREQUAL MODULE_NAME)
            set(${RESULT_VAR} TRUE PARENT_SCOPE)
            break()
        endif()
    endforeach()

endfunction()
