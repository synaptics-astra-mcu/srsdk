# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

# ==============================================================================
#  Configuration Header Parser
# ------------------------------------------------------------------------------
#  Extracts preprocessor macros from a generated C configuration header and
#  exposes them as CMake variables in the caller's scope.
# ==============================================================================

function(parse_config_header HEADER_FILE)

    # --------------------------------------------------------------------------
    # Input Validation
    # --------------------------------------------------------------------------
    if(NOT EXISTS "${HEADER_FILE}")
        message(FATAL_ERROR
            "Configuration header not found: ${HEADER_FILE}"
        )
    endif()

    # --------------------------------------------------------------------------
    # Read Header Contents
    # --------------------------------------------------------------------------
    file(READ "${HEADER_FILE}" HEADER_CONTENT)

    # --------------------------------------------------------------------------
    # Extract Macro Definitions
    # --------------------------------------------------------------------------
    # Matches both quoted and unquoted macro values
    string(
        REGEX MATCHALL
        "#define[ \t]+([A-Za-z0-9_]+)[ \t]+\"?([^\"\n]*)\"?"
        MACRO_MATCHES
        "${HEADER_CONTENT}"
    )

    # --------------------------------------------------------------------------
    # Promote Macros to CMake Variables
    # --------------------------------------------------------------------------
    foreach(MATCH ${MACRO_MATCHES})

        string(
            REGEX REPLACE
            "#define[ \t]+([A-Za-z0-9_]+)[ \t]+\"?([^\"\n]*)\"?"
            "\\1"
            MACRO_NAME
            "${MATCH}"
        )

        string(
            REGEX REPLACE
            "#define[ \t]+([A-Za-z0-9_]+)[ \t]+\"?([^\"\n]*)\"?"
            "\\2"
            MACRO_VALUE
            "${MATCH}"
        )

        # Export macro into the caller's scope
        set(${MACRO_NAME} "${MACRO_VALUE}" PARENT_SCOPE)

    endforeach()

endfunction()
