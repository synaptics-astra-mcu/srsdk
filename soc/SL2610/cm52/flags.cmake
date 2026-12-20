# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

# ==============================================================================
# CORE-SPECIFIC COMPILER FLAGS - CM52
# ==============================================================================

# Warning suppressions common to all configurations
set(COMMON_WARNING_SUPPRESSIONS
    -Wno-packed
    -Wno-missing-noreturn
    -Wno-sign-conversion
    -Wno-sign-compare
    -Wno-unused-macros
    -Wno-unused-variable
    -Wno-unused-parameter
    -Wno-unused-function
    -Wno-error=type-limits
    -Wno-shadow
    -Wno-uninitialized
    -Wno-parentheses
    -Wno-missing-braces
)

# GCC COMPILER FLAGS

# Base flags for GCC C compiler
set(CC_FLAGS_GCC_BASE
    -std=c11
    -fshort-enums
    -ffunction-sections
    -DARM_MATH_AUTOVECTORIZE
    -Wno-missing-prototypes
    ${COMMON_WARNING_SUPPRESSIONS}
)

# Base flags for GCC C++ compiler
set(CXX_FLAGS_GCC_BASE
    -std=c++11
    -fno-exceptions
    -fno-threadsafe-statics
    -fno-rtti
    -fshort-enums
    -ffunction-sections
    -DARM_MATH_AUTOVECTORIZE
    ${COMMON_WARNING_SUPPRESSIONS}
)

# Base linker flags for GCC
set(LD_FLAGS_GCC_BASE
    --entry=Reset_Handler
    -Wl,-Map,${TARGET}.map
    -Wl,--print-memory-usage
    -Wl,--cref
    -Wl,--gc-sections
    -Wl,--no-warn-rwx-segment
)

# GCC RELEASE
set(CC_FLAGS_CORE_GCC_RELEASE
    ${CC_FLAGS_GCC_BASE}
    -O2
)

set(CXX_FLAGS_CORE_GCC_RELEASE
    ${CXX_FLAGS_GCC_BASE}
    -O2
)

set(LD_FLAGS_CORE_GCC_RELEASE
    ${LD_FLAGS_GCC_BASE}
    --specs=nosys.specs
)

# GCC DEBUG
set(CC_FLAGS_CORE_GCC_DEBUG
    ${CC_FLAGS_GCC_BASE}
    -Og
    -gdwarf-4
)

set(CXX_FLAGS_CORE_GCC_DEBUG
    ${CXX_FLAGS_GCC_BASE}
    -Og
    -gdwarf-4
)

set(LD_FLAGS_CORE_GCC_DEBUG
    ${LD_FLAGS_GCC_BASE}
    --specs=nosys.specs
)
# NOTE: Semihosting disabled by default for DEBUG
# Enable by including rdimon library

# GCC UNITESTDEBUG
set(CC_FLAGS_CORE_GCC_UNITESTDEBUG
    ${CC_FLAGS_GCC_BASE}
    -Og
    -gdwarf-4
)

set(CXX_FLAGS_CORE_GCC_UNITESTDEBUG
    ${CXX_FLAGS_GCC_BASE}
    -Og
    -gdwarf-4
)

set(LD_FLAGS_CORE_GCC_UNITESTDEBUG
    ${LD_FLAGS_GCC_BASE}
    --specs=rdimon.specs
)
