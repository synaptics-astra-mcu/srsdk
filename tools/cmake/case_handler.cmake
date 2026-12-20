# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

# ==============================================================================
#  Case Normalization Utilities
# ------------------------------------------------------------------------------
#  Normalizes key configuration variables to enforce consistent naming across
#  the build system. This avoids case-related mismatches in comparisons,
#  directory names, and generated artifacts.
# ==============================================================================

# ------------------------------------------------------------------------------
# Canonical lowercase representations
# ------------------------------------------------------------------------------
string(TOLOWER "${CONFIG_PROJECT}"     CONFIG_PROJECT)
string(TOLOWER "${CONFIG_BUILD_TYPE}"  CONFIG_BUILD_TYPE)
string(TOLOWER "${CONFIG_BUILD_MODE}"  CONFIG_BUILD_MODE)
string(TOLOWER "${CONFIG_COMPILER}"    CONFIG_COMPILER)
string(TOLOWER "${CONFIG_BOARD}"       CONFIG_BOARD)

# ------------------------------------------------------------------------------
# Canonical uppercase representations
# ------------------------------------------------------------------------------
string(TOUPPER "${CONFIG_PROJECT}" CONFIG_PROJECT_UPPER)
string(TOUPPER "${CONFIG_BOARD}"   CONFIG_BOARD_UPPER)
