# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

# =============================================================================
# Git Metadata and Build Timestamp Configuration
# Sets: GIT_COMMIT_HASH, BUILD_DATE, BUILD_TIME
# Assumes: Project is a Git repository and git is in the system PATH.
# =============================================================================

function(get_git_info)
    get_property(_git_info_applied GLOBAL PROPERTY SRSDK_GIT_INFO_APPLIED)
    if(_git_info_applied)
        return()
    endif()

    # Get Git commit hash
    execute_process(
        COMMAND git rev-parse --short HEAD
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
        OUTPUT_VARIABLE GIT_COMMIT_HASH
        OUTPUT_STRIP_TRAILING_WHITESPACE
        ERROR_QUIET
    )

    # Fallback if git is not available or not a repo
    if(NOT GIT_COMMIT_HASH)
        set(GIT_COMMIT_HASH "unknown")
    endif()

    # Get build date and time
    string(TIMESTAMP BUILD_DATE "%d-%m-%Y")
    string(TIMESTAMP BUILD_TIME "%H:%M:%S")

    # Pass them as definitions to the compiler
    add_compile_definitions(
        GIT_COMMIT_HASH="${GIT_COMMIT_HASH}"
        BUILD_DATE="${BUILD_DATE}"
        BUILD_TIME="${BUILD_TIME}"
    )

    set_property(GLOBAL PROPERTY SRSDK_GIT_INFO_APPLIED TRUE)
endfunction()
