# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

# ==============================================================================
#  flags.cmake
# ------------------------------------------------------------------------------
#  Centralized compiler, assembler, and linker flag definitions.
#  Selects appropriate flag sets based on:
#      - Project type
#      - Compiler
#      - Build mode
# ==============================================================================

# ==============================================================================
# 1. Common Compiler Flags (All Toolchains)
# ==============================================================================

set(COMMON_FLAGS_BASE
    -fshort-enums
    -ffunction-sections
    -Wno-packed
    -Wno-missing-noreturn
    -Wno-sign-conversion
    -Wno-unused-macros
    -Wno-error=type-limits
    -Wno-unused-variable
    -Wno-shadow
    -Wno-uninitialized
    -Wno-parentheses
    -Wno-sign-compare
    -Wno-unused-parameter
    -Wno-unused-function
    -Wno-missing-braces
)

# ==============================================================================
# 2. Toolchain-Specific Compiler Flags
# ==============================================================================

set(COMMON_FLAGS_AC6
    ${COMMON_FLAGS_BASE}
    -fno-rtti
    -fshort-wchar
    -Wno-missing-variable-declarations
    -Wno-missing-prototypes
    -Wno-nonportable-include-path
    -Wno-reserved-id-macro
    -Wno-documentation-unknown-command
    -Wno-documentation
    -Wno-license-management
    -Wno-parentheses-equality
    -Wno-reserved-identifier
)

set(COMMON_FLAGS_GCC
    ${COMMON_FLAGS_BASE}
    -DARM_MATH_AUTOVECTORIZE
)

set(COMMON_FLAGS_LLVM
    ${COMMON_FLAGS_BASE}
    -DARM_MATH_AUTOVECTORIZE
)

# ==============================================================================
# 3. Language standards
# ==============================================================================

# Common C flags
set(COMMON_C_FLAGS
    -std=c11
)

# Common CXX flags
set(COMMON_CXX_FLAGS
    -std=c++11
    -fno-exceptions
    -fno-threadsafe-statics
)

# ==============================================================================
# 4. Toolchain-Specific Linker Flags
# ==============================================================================

# AC6
set(COMMON_LD_FLAGS_AC6
    --summary_stderr
    --info
    summarysizes
    --load_addr_map_info
    --entry=Reset_Handler
    --strict
    --diag_suppress=L6314,L6329,L6221E,L6848E
    --map
    --verbose
    --info=sizes
    --info=totals
    --info=unused
    --info=stack
    --list=${TARGET}.map
)

# GCC
set(COMMON_LD_FLAGS_GCC
    --entry=Reset_Handler
    -Wl,-Map,${TARGET}.map
    -Wl,--print-memory-usage
    -Wl,--cref
    -Wl,--gc-sections
    -Wl,--no-warn-rwx-segment
)

# Common LLVM linker flags
set(COMMON_LD_FLAGS_LLVM_BASE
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
set(LLVM_LD_FLAGS_RUNTIME
    -Wl,--wrap=malloc
    -Wl,--wrap=free
    -Wl,--wrap=calloc
    -Wl,--wrap=_calloc_r
    -Wl,--wrap=memset
    -Wl,--wrap=__aeabi_memset
)

# LLVM linker flags - SEMIHOSTING
set(LLVM_LD_FLAGS_SEMIHOSTING
    -Wl,--wrap=__wrap_printf
    -Wl,--wrap=printf
    -Wl,--wrap=snprintf
    -Wl,--wrap=vsnprintf
)

# Combined LLVM linker flags
set(COMMON_LD_FLAGS_LLVM
    ${COMMON_LD_FLAGS_LLVM_BASE}
    ${LLVM_LD_FLAGS_RUNTIME}
)

# ==============================================================================
# 5. Assembler Flags
# ==============================================================================

set(ASM_FLAGS_AC6
    -masm=auto
)
set(AS_FLAGS_TENSORFLOW
    ${ASM_FLAGS_AC6}
)

# ==============================================================================
# 6. SRSDK Global Includes
# ==============================================================================

set(CONFIG_HEADER
    "${CMAKE_SOURCE_DIR}/build/config.h"
)
set(SRSDK_INCLUDES
    "-include \"${CONFIG_HEADER}\""
)

# Include PLATFORM_DEVICE_CONFIG only if NPU is enabled
if(CONFIG_MODULE_NPU_ENABLED)
    set(PLATFORM_DEVICE_CONFIG
        "${SRSDK_DIR}/soc/${CONFIG_PROJECT_UPPER}/config/platform_device_config.h"
    )

    list(APPEND SRSDK_INCLUDES
        "-include \"${PLATFORM_DEVICE_CONFIG}\""
    )
endif()

# ==============================================================================
# 7. Core Firmware Flag Sets
# ==============================================================================

# AC6 RELEASE
set(CC_FLAGS_CORE_AC6_RELEASE
    ${COMMON_C_FLAGS}
    ${COMMON_FLAGS_AC6}
    -O2
    ${SRSDK_INCLUDES}
)
set(CXX_FLAGS_CORE_AC6_RELEASE
    ${COMMON_CXX_FLAGS}
    ${COMMON_FLAGS_AC6}
    -O2
    ${SRSDK_INCLUDES}
)
set(LD_FLAGS_CORE_AC6_RELEASE
    ${COMMON_LD_FLAGS_AC6}
    --info=unused
    --diag_suppress 6314,6848
    --predefine=\"-I${CMAKE_CONFIG_DIR}/\"
)

# AC6 DEBUG
set(CC_FLAGS_CORE_AC6_DEBUG
    ${COMMON_C_FLAGS}
    ${COMMON_FLAGS_AC6}
    -Og
    -gdwarf-4
    ${SRSDK_INCLUDES}
)
set(CXX_FLAGS_CORE_AC6_DEBUG
    ${COMMON_CXX_FLAGS}
    ${COMMON_FLAGS_AC6}
    -Og
    -gdwarf-4
    ${SRSDK_INCLUDES}
)
set(LD_FLAGS_CORE_AC6_DEBUG
    ${COMMON_LD_FLAGS_AC6}
    --info=unused
    --predefine=\"-I${CMAKE_CONFIG_DIR}/\"
)

# GCC RELEASE
set(CC_FLAGS_CORE_GCC_RELEASE
    ${COMMON_C_FLAGS}
    ${COMMON_FLAGS_GCC}
    -Wno-missing-prototypes
    -O2
    ${SRSDK_INCLUDES}
)
set(CXX_FLAGS_CORE_GCC_RELEASE
    ${COMMON_CXX_FLAGS}
    -fno-rtti
    ${COMMON_FLAGS_GCC}
    -O2
    ${SRSDK_INCLUDES}
)
set(LD_FLAGS_CORE_GCC_RELEASE
    ${COMMON_LD_FLAGS_GCC}
    --specs=nosys.specs
)

# GCC DEBUG
set(CC_FLAGS_CORE_GCC_DEBUG
    ${COMMON_C_FLAGS}
    ${COMMON_FLAGS_GCC}
    -Wno-missing-prototypes
    -Og
    -gdwarf-4
    ${SRSDK_INCLUDES}
)
set(CXX_FLAGS_CORE_GCC_DEBUG
    ${COMMON_CXX_FLAGS}
    -fno-rtti
    ${COMMON_FLAGS_GCC}
    -Og
    -gdwarf-4
    ${SRSDK_INCLUDES}
)
set(LD_FLAGS_CORE_GCC_DEBUG
    ${COMMON_LD_FLAGS_GCC}
    --specs=nosys.specs
) #Removed rdimon library
#Enable it for debug context to redirect logs to the debugger.

#GCC UNITESTDEBUG
set(CC_FLAGS_CORE_GCC_UNITESTDEBUG
    ${COMMON_C_FLAGS}
    ${COMMON_FLAGS_GCC}
    -Wno-missing-prototypes
    -Og
    -gdwarf-4
    ${SRSDK_INCLUDES}
)
set(CXX_FLAGS_CORE_GCC_UNITESTDEBUG
    ${COMMON_CXX_FLAGS}
    -fno-rtti
    ${COMMON_FLAGS_GCC}
    -Og
    -gdwarf-4
    ${SRSDK_INCLUDES}
)
set(LD_FLAGS_CORE_GCC_UNITESTDEBUG
    ${COMMON_LD_FLAGS_GCC}
    --specs=rdimon.specs
)

# LLVM RELEASE
set(CC_FLAGS_CORE_LLVM_RELEASE
    ${COMMON_C_FLAGS}
    ${COMMON_FLAGS_LLVM}
    ${LLVM_ARCH_FLAGS}
    -O2
    ${SRSDK_INCLUDES}
)
set(CXX_FLAGS_CORE_LLVM_RELEASE
    ${COMMON_CXX_FLAGS}
    -fno-rtti
    ${COMMON_FLAGS_LLVM}
    ${LLVM_ARCH_FLAGS}
    -O2
    ${SRSDK_INCLUDES}
    -nostdinc++
    -isystem \"${GCC_TOOLCHAIN_ROOT}/arm-none-eabi/include/c++/13.2.1\"
    -isystem \"${GCC_TOOLCHAIN_ROOT}/arm-none-eabi/include/c++/13.2.1/arm-none-eabi\"
)
set(LD_FLAGS_CORE_LLVM_RELEASE
    ${COMMON_LD_FLAGS_LLVM}
)

# LLVM DEBUG
set(CC_FLAGS_CORE_LLVM_DEBUG
    ${COMMON_C_FLAGS}
    ${COMMON_FLAGS_LLVM}
    ${LLVM_ARCH_FLAGS}
    -Og
    ${SRSDK_INCLUDES}
)
set(CXX_FLAGS_CORE_LLVM_DEBUG
    ${COMMON_CXX_FLAGS}
    -fno-rtti
    ${COMMON_FLAGS_LLVM}
    ${LLVM_ARCH_FLAGS}
    -Og
    ${SRSDK_INCLUDES}
    -nostdinc++
    -isystem \"${GCC_TOOLCHAIN_ROOT}/arm-none-eabi/include/c++/13.2.1\"
    -isystem \"${GCC_TOOLCHAIN_ROOT}/arm-none-eabi/include/c++/13.2.1/arm-none-eabi\"
)
set(LD_FLAGS_CORE_LLVM_DEBUG
    ${COMMON_LD_FLAGS_LLVM}
)
#Semihosting disabled by default
#Enable it and include ${LLVM_LD_FLAGS_SEMIHOSTING} for debug context to redirect logs to the debugger.

# LLVM UNITESTDEBUG
set(CC_FLAGS_CORE_LLVM_UNITESTDEBUG
    ${COMMON_C_FLAGS}
    ${COMMON_FLAGS_LLVM}
    ${LLVM_ARCH_FLAGS}
    -Og
    ${SRSDK_INCLUDES}
)
set(CXX_FLAGS_CORE_LLVM_UNITESTDEBUG
    ${COMMON_CXX_FLAGS}
    -fno-rtti
    ${COMMON_FLAGS_LLVM}
    ${LLVM_ARCH_FLAGS}
    -Og
    ${SRSDK_INCLUDES}
    -nostdinc++
    -isystem \"${GCC_TOOLCHAIN_ROOT}/arm-none-eabi/include/c++/13.2.1\"
    -isystem \"${GCC_TOOLCHAIN_ROOT}/arm-none-eabi/include/c++/13.2.1/arm-none-eabi\"
)
set(LD_FLAGS_CORE_LLVM_UNITESTDEBUG
    ${COMMON_LD_FLAGS_LLVM}
    ${LLVM_LD_FLAGS_SEMIHOSTING}
)

# ==============================================================================
# 8. Build Configuration Selector
# ==============================================================================

function(set_build_config project compiler build_type)
    string(TOUPPER "${project}" project_upper)
    string(TOUPPER "${compiler}" compiler_upper)
    string(TOUPPER "${build_type}" build_type_upper)

    # Compose variable names for project-specific flags
    set(flag_prefix "CC_FLAGS_${project_upper}_${compiler_upper}_${build_type_upper}")
    set(cxx_flag_prefix "CXX_FLAGS_${project_upper}_${compiler_upper}_${build_type_upper}")
    set(ld_flag_prefix  "LD_FLAGS_${project_upper}_${compiler_upper}_${build_type_upper}")

    # Fallback to CORE namespace if project-specific variables are not defined
    if(NOT DEFINED ${flag_prefix})
        set(flag_prefix "CC_FLAGS_CORE_${compiler_upper}_${build_type_upper}")
    endif()
    if(NOT DEFINED ${cxx_flag_prefix})
        set(cxx_flag_prefix "CXX_FLAGS_CORE_${compiler_upper}_${build_type_upper}")
    endif()
    if(NOT DEFINED ${ld_flag_prefix})
        set(ld_flag_prefix  "LD_FLAGS_CORE_${compiler_upper}_${build_type_upper}")
    endif()

    # Export to parent scope
    set(CC_FLAGS_GLOBAL  ${${flag_prefix}}     PARENT_SCOPE)
    set(CXX_FLAGS_GLOBAL ${${cxx_flag_prefix}} PARENT_SCOPE)
    set(LD_FLAGS_GLOBAL  ${${ld_flag_prefix}}  PARENT_SCOPE)
endfunction()
