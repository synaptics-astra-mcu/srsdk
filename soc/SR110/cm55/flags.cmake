# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

# ==============================================================================
# CORE-SPECIFIC COMPILER FLAGS - CM55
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

# LLVM COMPILER FLAGS

# Base flags for LLVM C compiler
set(CC_FLAGS_LLVM_BASE
    -std=c11
    -fshort-enums
    -ffunction-sections
    -DARM_MATH_AUTOVECTORIZE
    ${LLVM_ARCH_FLAGS}
    ${COMMON_WARNING_SUPPRESSIONS}
)

# Base flags for LLVM C++ compiler
set(CXX_FLAGS_LLVM_BASE
    -std=c++11
    -fno-exceptions
    -fno-threadsafe-statics
    -fno-rtti
    -fshort-enums
    -ffunction-sections
    -DARM_MATH_AUTOVECTORIZE
    ${LLVM_ARCH_FLAGS}
    -nostdinc++
    -isystem \"${GCC_TOOLCHAIN_ROOT}/arm-none-eabi/include/c++/13.2.1\"
    -isystem \"${GCC_TOOLCHAIN_ROOT}/arm-none-eabi/include/c++/13.2.1/arm-none-eabi\"
    ${COMMON_WARNING_SUPPRESSIONS}
)

# Base linker flags for LLVM
set(LD_FLAGS_LLVM_BASE
    -nostdlib
    -nodefaultlibs
    -fuse-ld=lld
    -Wl,--entry=Reset_Handler
    -Wl,--no-dynamic-linker
    -Wl,-Map,${TARGET}.map
    -Wl,--print-memory-usage
    -Wl,--cref
    -Wl,--gc-sections
    -Wl,--start-group
    -lstdc++
    -Wl,--end-group
    -Wl,-z,max-page-size=0x1000
    -Wl,-z,common-page-size=0x1000
)

# LLVM linker flags - RUNTIME
set(LD_FLAGS_LLVM_RUNTIME
    -Wl,--wrap=malloc
    -Wl,--wrap=free
    -Wl,--wrap=calloc
    -Wl,--wrap=_calloc_r
    -Wl,--wrap=memset
    -Wl,--wrap=__aeabi_memset
)

# LLVM semihosting flags (optional)
set(LLVM_LD_FLAGS_SEMIHOSTING
    -Wl,--wrap=__wrap_printf
    -Wl,--wrap=printf
    -Wl,--wrap=snprintf
    -Wl,--wrap=vsnprintf
)

# LLVM RELEASE
set(CC_FLAGS_CORE_LLVM_RELEASE
    ${CC_FLAGS_LLVM_BASE}
    -O2
)

set(CXX_FLAGS_CORE_LLVM_RELEASE
    ${CXX_FLAGS_LLVM_BASE}
    -O2
    ${SRSDK_INCLUDES}
)

set(LD_FLAGS_CORE_LLVM_RELEASE
    ${LD_FLAGS_LLVM_BASE}
    ${LD_FLAGS_LLVM_RUNTIME}
)

# LLVM DEBUG
set(CC_FLAGS_CORE_LLVM_DEBUG
    ${CC_FLAGS_LLVM_BASE}
    -Og
)

set(CXX_FLAGS_CORE_LLVM_DEBUG
    ${CXX_FLAGS_LLVM_BASE}
    -Og
)

set(LD_FLAGS_CORE_LLVM_DEBUG
    ${LD_FLAGS_LLVM_BASE}
    ${LD_FLAGS_LLVM_RUNTIME}
)
# NOTE: Semihosting disabled by default for DEBUG
# Enable by adding ${LLVM_SEMIHOSTING_FLAGS} to linker flags

# LLVM UNITESTDEBUG
set(CC_FLAGS_CORE_LLVM_UNITESTDEBUG
    ${CC_FLAGS_LLVM_BASE}
    -Og
)

set(CXX_FLAGS_CORE_LLVM_UNITESTDEBUG
    ${CXX_FLAGS_LLVM_BASE}
    -Og
)

set(LD_FLAGS_CORE_LLVM_UNITESTDEBUG
    ${LD_FLAGS_LLVM_BASE}
    ${LD_FLAGS_LLVM_RUNTIME}
    ${LLVM_SEMIHOSTING_FLAGS}
)

# ARM COMPILER 6 (AC6) FLAGS

# AC6-specific warning suppressions
set(AC6_WARNING_SUPPRESSIONS
    ${COMMON_WARNING_SUPPRESSIONS}
    -Wno-missing-variable-declarations
    -Wno-missing-prototypes
    -Wno-nonportable-include-path
    -Wno-reserved-id-macro
    -Wno-reserved-identifier
    -Wno-documentation-unknown-command
    -Wno-documentation
    -Wno-license-management
    -Wno-parentheses-equality
)

# Base flags for AC6 C compiler
set(CC_FLAGS_AC6_BASE
    -std=c11
    -fshort-enums
    -fshort-wchar
    -ffunction-sections
    -fno-rtti
    ${AC6_WARNING_SUPPRESSIONS}
)

# Base flags for AC6 C++ compiler
set(CXX_FLAGS_AC6_BASE
    -std=c++11
    -fno-exceptions
    -fno-threadsafe-statics
    -fno-rtti
    -fshort-enums
    -fshort-wchar
    -ffunction-sections
    ${AC6_WARNING_SUPPRESSIONS}
)

# Base linker flags for AC6
set(LD_FLAGS_AC6_BASE
    --entry=Reset_Handler
    --strict
    --map
    --verbose
    --list=${TARGET}.map
    --summary_stderr
    --load_addr_map_info
    --predefine=\"-I${CMAKE_CONFIG_DIR}/\"
    --info=summarysizes
    --info=sizes
    --info=totals
    --info=unused
    --info=stack
    --diag_suppress=L6314,L6329,L6221E,L6848E
)

# AC6 RELEASE
set(CC_FLAGS_CORE_AC6_RELEASE
    ${CC_FLAGS_AC6_BASE}
    -O2
)

set(CXX_FLAGS_CORE_AC6_RELEASE
    ${CXX_FLAGS_AC6_BASE}
    -O2
)

set(LD_FLAGS_CORE_AC6_RELEASE
    ${LD_FLAGS_AC6_BASE}
    --diag_suppress=6314,6848
)

# AC6 DEBUG
set(CC_FLAGS_CORE_AC6_DEBUG
    ${CC_FLAGS_AC6_BASE}
    -Og
    -gdwarf-4
)

set(CXX_FLAGS_CORE_AC6_DEBUG
    ${CXX_FLAGS_AC6_BASE}
    -Og
    -gdwarf-4
)

set(LD_FLAGS_CORE_AC6_DEBUG
    ${LD_FLAGS_AC6_BASE}
)

# AC6 UNITESTDEBUG
set(CC_FLAGS_CORE_AC6_UNITESTDEBUG
    ${CC_FLAGS_AC6_BASE}
    -Og
    -gdwarf-4
)

set(CXX_FLAGS_CORE_AC6_UNITESTDEBUG
    ${CXX_FLAGS_AC6_BASE}
    -Og
    -gdwarf-4
)

set(LD_FLAGS_CORE_AC6_UNITESTDEBUG
    ${LD_FLAGS_AC6_BASE}
)
