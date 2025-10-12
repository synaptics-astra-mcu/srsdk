
# Common flags across all projects and compilers
set(COMMON_FLAGS_BASE
    "-fshort-enums -ffunction-sections -Wno-packed -Wno-missing-noreturn -Wno-sign-conversion -Wno-unused-macros"
)


# Common AC6 compiler flags
set(COMMON_FLAGS_AC6
    "${COMMON_FLAGS_BASE} -fno-rtti -fshort-wchar -Wno-missing-variable-declarations -Wno-missing-prototypes"
    "-Wno-nonportable-include-path -Wno-reserved-id-macro -Wno-documentation-unknown-command"
    "-Wno-documentation -Wno-license-management -Wno-parentheses-equality -Wno-reserved-identifier"
)

# Common GCC compiler flags
set(COMMON_FLAGS_GCC
    "${COMMON_FLAGS_BASE} -DARM_MATH_AUTOVECTORIZE"
)

# Common C flags
set(COMMON_C_FLAGS "-std=c11")

# Common CXX flags
set(COMMON_CXX_FLAGS "-std=c++11 -fno-exceptions -fno-threadsafe-statics")

# Common AC6 linker flags
set(COMMON_LD_FLAGS_AC6
    "--summary_stderr --info summarysizes --load_addr_map_info --entry=Reset_Handler --strict"
    "--diag_suppress=L6314,L6329 --map --verbose --info=sizes --info=totals --info=unused --info=stack --list=\"${TARGET}.map\""
)

# Common GCC linker flags
set(COMMON_LD_FLAGS_GCC
    "--entry=Reset_Handler -Wl,-Map,${TARGET}.map -Wl,--print-memory-usage -Wl,--cref -Wl,--gc-sections -Wl,--no-warn-rwx-segment"
)

# ASM flags
set(ASM_FLAGS_AC6 "-masm=auto")
set(AS_FLAGS_TENSORFLOW "${ASM_FLAGS_AC6}")

#SR110_CM55_FW PROJECT

# SR110_CM55_FW common include flags
set(SR110_CM55_FW_INCLUDES 
    "-include \"${CMAKE_SOURCE_DIR}/build/config.h\""
    "-include \"${CMAKE_SOURCE_DIR}/soc/SR110/config/platform_device_config.h\""
)

# AC6 RELEASE
set(CC_FLAGS_CM55_AC6_RELEASE "${COMMON_C_FLAGS} ${COMMON_FLAGS_AC6} -O2 ${SR110_CM55_FW_INCLUDES}")
set(CXX_FLAGS_CM55_AC6_RELEASE "${COMMON_CXX_FLAGS} ${COMMON_FLAGS_AC6} -O2 ${SR110_CM55_FW_INCLUDES}")
set(LD_FLAGS_CM55_AC6_RELEASE "${COMMON_LD_FLAGS_AC6} --info unused --diag_suppress 6314,6848 --predefine=\"-I${CMAKE_CONFIG_DIR}/\"")

# AC6 DEBUG
set(CC_FLAGS_CM55_AC6_DEBUG "${COMMON_C_FLAGS} ${COMMON_FLAGS_AC6} -O2 -gdwarf-4 ${SR110_CM55_FW_INCLUDES}")
set(CXX_FLAGS_CM55_AC6_DEBUG "${COMMON_CXX_FLAGS} ${COMMON_FLAGS_AC6} -O2 -gdwarf-4 ${SR110_CM55_FW_INCLUDES}")
set(LD_FLAGS_CM55_AC6_DEBUG "${COMMON_LD_FLAGS_AC6} --info unused --predefine=\"-I${CMAKE_CONFIG_DIR}/\"")

# GCC RELEASE
set(CC_FLAGS_CM55_GCC_RELEASE "${COMMON_C_FLAGS} ${COMMON_FLAGS_GCC} -Wno-missing-prototypes -O2 ${SR110_CM55_FW_INCLUDES}")
set(CXX_FLAGS_CM55_GCC_RELEASE "${COMMON_CXX_FLAGS} -fno-rtti ${COMMON_FLAGS_GCC} -O2 ${SR110_CM55_FW_INCLUDES}")
set(LD_FLAGS_CM55_GCC_RELEASE "${COMMON_LD_FLAGS_GCC} --specs=nosys.specs")

# GCC DEBUG
set(CC_FLAGS_CM55_GCC_DEBUG "${COMMON_C_FLAGS} ${COMMON_FLAGS_GCC} -Wno-missing-prototypes -O2 -gdwarf-4 ${SR110_CM55_FW_INCLUDES}")
set(CXX_FLAGS_CM55_GCC_DEBUG "${COMMON_CXX_FLAGS} -fno-rtti ${COMMON_FLAGS_GCC} -O2 -gdwarf-4 ${SR110_CM55_FW_INCLUDES}")
set(LD_FLAGS_CM55_GCC_DEBUG "${COMMON_LD_FLAGS_GCC} --specs=nosys.specs") #Removed rdimon library
#Enable it for debug context to redirect logs to the debugger.

#GCC UNITESTDEBUG
set(CC_FLAGS_CM55_GCC_UNITESTDEBUG "${COMMON_C_FLAGS} ${COMMON_FLAGS_GCC} -Wno-missing-prototypes -O2 -gdwarf-4 ${SR110_CM55_FW_INCLUDES}")
set(CXX_FLAGS_CM55_GCC_UNITESTDEBUG "${COMMON_CXX_FLAGS} -fno-rtti ${COMMON_FLAGS_GCC} -O2 -gdwarf-4 ${SR110_CM55_FW_INCLUDES}")
set(LD_FLAGS_CM55_GCC_UNITESTDEBUG "${COMMON_LD_FLAGS_GCC} --specs=rdimon.specs")

#SR100_B0_BOOTLOADER PROJECT

# BOOTLOADER common include flags
set(BOOTLOADER_INCLUDES
    "-include \"${CMAKE_SOURCE_DIR}/build/config.h\""
)

# AC6 RELEASE
set(CC_FLAGS_BOOTLOADER_AC6_RELEASE "${COMMON_C_FLAGS} ${COMMON_FLAGS_AC6} -O2 ${BOOTLOADER_INCLUDES}")
set(CXX_FLAGS_BOOTLOADER_AC6_RELEASE "${COMMON_CXX_FLAGS} ${COMMON_FLAGS_AC6} -O2 ${BOOTLOADER_INCLUDES}")
set(LD_FLAGS_BOOTLOADER_AC6_RELEASE "${COMMON_LD_FLAGS_AC6} --info unused --diag_suppress 6314,6848 --predefine=\"-I${CMAKE_CONFIG_DIR}/\"")

# AC6 DEBUG
set(CC_FLAGS_BOOTLOADER_AC6_DEBUG "${COMMON_C_FLAGS} ${COMMON_FLAGS_AC6} -O0 -gdwarf-4 ${BOOTLOADER_INCLUDES}")
set(CXX_FLAGS_BOOTLOADER_AC6_DEBUG "${COMMON_CXX_FLAGS} ${COMMON_FLAGS_AC6} -O0 -gdwarf-4 ${BOOTLOADER_INCLUDES}")
set(LD_FLAGS_BOOTLOADER_AC6_DEBUG "${COMMON_LD_FLAGS_AC6} --info unused --diag_suppress 6314,6848")

# GCC RELEASE
set(CC_FLAGS_BOOTLOADER_GCC_RELEASE "${COMMON_C_FLAGS} ${COMMON_FLAGS_GCC} -Wno-missing-prototypes -O2 ${BOOTLOADER_INCLUDES}")
set(CXX_FLAGS_BOOTLOADER_GCC_RELEASE "${COMMON_CXX_FLAGS} -fno-rtti ${COMMON_FLAGS_GCC} -O2 ${BOOTLOADER_INCLUDES}")
set(LD_FLAGS_BOOTLOADER_GCC_RELEASE "${COMMON_LD_FLAGS_GCC}")

# GCC DEBUG
set(CC_FLAGS_BOOTLOADER_GCC_DEBUG "${COMMON_C_FLAGS} ${COMMON_FLAGS_GCC} -O2 -gdwarf-4 ${BOOTLOADER_INCLUDES}")
set(CXX_FLAGS_BOOTLOADER_GCC_DEBUG "${COMMON_CXX_FLAGS} ${COMMON_FLAGS_GCC} -O0 -gdwarf-4 ${BOOTLOADER_INCLUDES}")
set(LD_FLAGS_BOOTLOADER_GCC_DEBUG "${COMMON_LD_FLAGS_GCC}")

#TENSORFLOW PROJECT

# Tensorflow compiler flags
set(TENSORFLOW_EXTRA_FLAGS "-fmessage-length=0 -fdata-sections")

# AC6 RELEASE
set(CC_FLAGS_TENSORFLOW_AC6_RELEASE "${COMMON_C_FLAGS} ${COMMON_FLAGS_AC6} -O2 ${TENSORFLOW_EXTRA_FLAGS}")
set(CXX_FLAGS_TENSORFLOW_AC6_RELEASE "${COMMON_CXX_FLAGS} ${COMMON_FLAGS_AC6} -O2 ${TENSORFLOW_EXTRA_FLAGS}")
set(LD_FLAGS_TENSORFLOW_AC6_RELEASE "${COMMON_LD_FLAGS_AC6} --info unused")

# AC6 DEBUG
set(CC_FLAGS_TENSORFLOW_AC6_DEBUG "${COMMON_C_FLAGS} ${COMMON_FLAGS_AC6} -O2 ${TENSORFLOW_EXTRA_FLAGS}")
set(CXX_FLAGS_TENSORFLOW_AC6_DEBUG "${COMMON_CXX_FLAGS} ${COMMON_FLAGS_AC6} -O2 ${TENSORFLOW_EXTRA_FLAGS}")
set(LD_FLAGS_TENSORFLOW_AC6_DEBUG "${COMMON_LD_FLAGS_AC6} --info unused")

# GCC RELEASE
set(CC_FLAGS_TENSORFLOW_GCC_RELEASE "${COMMON_C_FLAGS} ${COMMON_FLAGS_GCC} -Wno-missing-prototypes -O2 ${TENSORFLOW_EXTRA_FLAGS}")
set(CXX_FLAGS_TENSORFLOW_GCC_RELEASE "${COMMON_CXX_FLAGS} -fno-rtti ${COMMON_FLAGS_GCC} -O2 ${TENSORFLOW_EXTRA_FLAGS}")
set(LD_FLAGS_TENSORFLOW_GCC_RELEASE "${COMMON_LD_FLAGS_GCC}")

# GCC DEBUG
set(CC_FLAGS_TENSORFLOW_GCC_DEBUG "${COMMON_C_FLAGS} ${COMMON_FLAGS_GCC} -Wno-missing-prototypes -O2 ${TENSORFLOW_EXTRA_FLAGS} -g")
set(CXX_FLAGS_TENSORFLOW_GCC_DEBUG "${COMMON_CXX_FLAGS} -fno-rtti ${COMMON_FLAGS_GCC} -O2 ${TENSORFLOW_EXTRA_FLAGS} -g")
set(LD_FLAGS_TENSORFLOW_GCC_DEBUG "${COMMON_LD_FLAGS_GCC}")

#-----------------------------helper functions -------------------------------------------------
function(set_build_config project compiler build_type)
    string(TOUPPER "${project}" project_upper)
    string(TOUPPER "${compiler}" compiler_upper)
    string(TOUPPER "${build_type}" build_type_upper)

    # Compose variable names for project-specific flags
    set(flag_prefix "CC_FLAGS_${project_upper}_${compiler_upper}_${build_type_upper}")
    set(cxx_flag_prefix "CXX_FLAGS_${project_upper}_${compiler_upper}_${build_type_upper}")
    set(ld_flag_prefix "LD_FLAGS_${project_upper}_${compiler_upper}_${build_type_upper}")

    # Export to parent scope
    set(CC_FLAGS_GLOBAL ${${flag_prefix}} PARENT_SCOPE)
    set(CXX_FLAGS_GLOBAL ${${cxx_flag_prefix}} PARENT_SCOPE)
    set(LD_FLAGS_GLOBAL ${${ld_flag_prefix}} PARENT_SCOPE)
endfunction()
 