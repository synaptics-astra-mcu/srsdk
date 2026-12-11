# ==============================================================================
# TENSORFLOW LITE MICRO-SPECIFIC COMPILER FLAGS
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

# TensorFlow-specific flags
set(TENSORFLOW_SPECIFIC_FLAGS
    -fmessage-length=0
    -fdata-sections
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
    ${TENSORFLOW_SPECIFIC_FLAGS}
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
    ${TENSORFLOW_SPECIFIC_FLAGS}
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
set(CC_FLAGS_TENSORFLOW_GCC_RELEASE
    ${CC_FLAGS_GCC_BASE}
    -O2
)

set(CXX_FLAGS_TENSORFLOW_GCC_RELEASE
    ${CXX_FLAGS_GCC_BASE}
    -O2
)

set(LD_FLAGS_TENSORFLOW_GCC_RELEASE
    ${LD_FLAGS_GCC_BASE}
)

# GCC DEBUG
set(CC_FLAGS_TENSORFLOW_GCC_DEBUG
    ${CC_FLAGS_GCC_BASE}
    -Og
    -g
)

set(CXX_FLAGS_TENSORFLOW_GCC_DEBUG
    ${CXX_FLAGS_GCC_BASE}
    -Og
    -g
)

set(LD_FLAGS_TENSORFLOW_GCC_DEBUG
    ${LD_FLAGS_GCC_BASE}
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
    ${TENSORFLOW_SPECIFIC_FLAGS}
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
    ${TENSORFLOW_SPECIFIC_FLAGS}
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
    --info=summarysizes
    --info=sizes
    --info=totals
    --info=unused
    --info=stack
    --diag_suppress=L6314,L6329,L6221E,L6848E
)

# AC6 RELEASE
set(CC_FLAGS_TENSORFLOW_AC6_RELEASE
    ${CC_FLAGS_AC6_BASE}
    -O2
)

set(CXX_FLAGS_TENSORFLOW_AC6_RELEASE
    ${CXX_FLAGS_AC6_BASE}
    -O2
)

set(LD_FLAGS_TENSORFLOW_AC6_RELEASE
    ${LD_FLAGS_AC6_BASE}
)

# AC6 DEBUG
set(CC_FLAGS_TENSORFLOW_AC6_DEBUG
    ${CC_FLAGS_AC6_BASE}
    -Og
)

set(CXX_FLAGS_TENSORFLOW_AC6_DEBUG
    ${CXX_FLAGS_AC6_BASE}
    -Og
)

set(LD_FLAGS_TENSORFLOW_AC6_DEBUG
    ${LD_FLAGS_AC6_BASE}
)