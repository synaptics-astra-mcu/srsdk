# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK - Board - CMakeLists.txt

add_library(board STATIC)
add_library(syna::board ALIAS board)

set_target_properties(board PROPERTIES
    OUTPUT_NAME "board"
    ARCHIVE_OUTPUT_DIRECTORY "${OUT_DIR}/lib"
)

# Set extension based on Kconfig compiler
if(CONFIG_COMPILER STREQUAL "ac6")
    set_target_properties(board PROPERTIES PREFIX "" SUFFIX ".lib")
elseif(CONFIG_COMPILER STREQUAL "gcc")
    set_target_properties(board PROPERTIES PREFIX "lib" SUFFIX ".a")
elseif(CONFIG_COMPILER STREQUAL "llvm")
    set_target_properties(board PROPERTIES PREFIX "lib" SUFFIX ".a")
endif()

# Automatically add board subdirectories based on config
file(GLOB board_dirs LIST_DIRECTORIES true "${CMAKE_CURRENT_LIST_DIR}/*")

foreach(dir ${board_dirs})
    if(IS_DIRECTORY "${dir}")
        get_filename_component(board_name "${dir}" NAME)

        if(CONFIG_BOARD_UPPER STREQUAL ${board_name})
            message(STATUS "Including board directory: ${board_name}")
            add_subdirectory(${dir})
        else()
            message(STATUS "Skipping board directory: ${board_name}")
        endif()
    endif()
endforeach()

target_link_libraries(board PUBLIC sdk_includes)

# --------------------------------------------------------------
# Collect real board sources (added by subdirectories earlier)
# --------------------------------------------------------------
get_target_property(collected_sources board SOURCES)

set(real_sources "")
foreach(src IN LISTS collected_sources)
    if(src MATCHES "\\.(c|cpp|cc|cxx)$")
        list(APPEND real_sources "${src}")
    endif()
endforeach()

# --------------------------------------------------------------
# If no real C/C++ sources exist → generate dummy file
# --------------------------------------------------------------
if(NOT real_sources)
    message(STATUS "BOARD: No real sources found. Generating board_stub.c …")

    set(dummy_file "${CMAKE_CURRENT_BINARY_DIR}/board_stub.c")

    file(WRITE "${dummy_file}"
        "// Auto-generated BOARD source for empty-build configuration\n
        void __board_stub(void) {}\n")

    target_sources(board PRIVATE "${dummy_file}")
endif()

# -------------------------------
# Export + Install
# -------------------------------
install(TARGETS board
    EXPORT SynapticsSDKTargets
    ARCHIVE DESTINATION lib
    INCLUDES DESTINATION include
    LIBRARY DESTINATION lib
)

# Install headers (board-specific headers)
if(DEFINED CONFIG_BOARD_UPPER)
    set(selected_board "${CONFIG_BOARD_UPPER}")
else()
    set(selected_board "${CONFIG_BOARD}")
endif()

set(selected_board_dir "${CMAKE_CURRENT_LIST_DIR}/${selected_board}")
if(IS_DIRECTORY "${selected_board_dir}")
    message(STATUS "Installing headers for selected board: ${selected_board}")
    install(DIRECTORY
        ${selected_board_dir}/
        DESTINATION include/board/${selected_board}
        FILES_MATCHING
        PATTERN "*.h"
        PATTERN "*.hpp"
        PATTERN "kconfig"
        PATTERN "kconfig.revision"
    )
else()
    message(FATAL_ERROR "Selected board directory not found: ${selected_board_dir}")
endif()

target_link_libraries(board PUBLIC sdk_includes)
