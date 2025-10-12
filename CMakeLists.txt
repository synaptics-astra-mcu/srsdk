#SRSDK Main CMakeLists.txt

cmake_minimum_required(VERSION 3.22)

include(${CMAKE_SOURCE_DIR}/tools/cmake/ParseConfigHeader.cmake)

parse_config_header(${CMAKE_SOURCE_DIR}/build/config.h)

set(TARGET "${CONFIG_TARGET}")
set(CPU "${CONFIG_SYNA_CPU}")
set(FPU "${CONFIG_SYNA_FPU}")

include(${CMAKE_SOURCE_DIR}/tools/cmake/flags.cmake)

if(CONFIG_SYNA_CPU_HAS_DSP)
    set(DSP DSP)
endif()

if(CONFIG_TZ)
    set(TZ TZ)
endif()

if(CONFIG_SECURE)
    set(SECURE Secure)
endif()

set(MVE ${CONFIG_SYNA_MVE})
set(BYTE_ORDER ${CONFIG_BYTE_ORDER})

if(CONFIG_SYNA_CPU_ARCH_ARM_CM55)
set(CMSE_LIB "sr110_cm55_fw_CMSE_Lib.o")
endif()

#---------------------------SR110_CM55_FW---------------------------------------------------
if(CONFIG_PROJECT_SR110_CM55_FW)
    include(${CMAKE_SOURCE_DIR}/soc/SR110/SR110.cmake)
    #CONFIGURATION FOR CM55_FW
    #AC6 CONFIGURATION
    if(CONFIG_COMPILER_AC6)
        set(LD_SCRIPT ${LD_SCRIPT_CM55_AC6})
        set(ASM_FLAGS ${ASM_FLAGS_AC6})
        #AC6 RELEASE
        if(CONFIG_BUILD_TYPE_RELEASE)
            set_build_config("CM55" "AC6" "RELEASE")
            set(OUT_DIR ${OUT_DIR_SOC}/release)
            SET(DEFINES
            REMOVE_SEMIHOSTING_USAGE=1
            DISABLE_SCATTER_LOADING=1
            )
            set(LIB_FILES
                "${CMAKE_SOURCE_DIR}/out/tflite_micro/Debug/tflm.lib"
            )
        endif() #AC6 RELEASE
        #AC6 DEBUG
        if(CONFIG_BUILD_TYPE_DEBUG)
            set_build_config("CM55" "AC6" "DEBUG")
            set(OUT_DIR ${OUT_DIR_SOC}/debug)
            SET(DEFINES
                REMOVE_SEMIHOSTING_USAGE=1 
                ) #Disabled semihosting by default.
                #Enable this for debug context to redirect logs to the debugger.
            set(LIB_FILES
                "${CMAKE_SOURCE_DIR}/out/tflite_micro/Release/tflm.lib"
            )
        endif() #AC6 DEBUG
        #AC6 UNITESTDEBUG
        if(CONFIG_BUILD_TYPE_UNITESTDEBUG)
            set(OUT_DIR ${OUT_DIR_SOC}/unitestdebug)
            set_build_config("CM55" "AC6" "DEBUG")
            set(DEFINES
            DRIVER_TESTS_ENABLED=1
            SERVICES_TESTS_ENABLED=1
            RUN_UNITY_TEST=1
            )
            set(LIB_FILES
                "${CMAKE_SOURCE_DIR}/out/tflite_micro/Debug/tflm.lib"
            )
        endif() #AC6 UNITESTDEBUG
    #GCC CONFIGURATION
    elseif(CONFIG_COMPILER_GCC)
        set(LD_SCRIPT ${LD_SCRIPT_CM55_GCC})
        #GCC RELEASE
        if(CONFIG_BUILD_TYPE_RELEASE)
            set(OUT_DIR ${OUT_DIR_SOC}/release)
            set_build_config("CM55" "GCC" "RELEASE")
            SET(DEFINES
            REMOVE_SEMIHOSTING_USAGE=1
            DISABLE_SCATTER_LOADING=1
            )
            set(LIB_FILES
                "${CMAKE_SOURCE_DIR}/out/tflite_micro/Release/libtflm.a"
            )
        endif() #GCC RELEASE
        #GCC DEBUG
        if(CONFIG_BUILD_TYPE_DEBUG)
            set(OUT_DIR ${OUT_DIR_SOC}/debug)
            set_build_config("CM55" "GCC" "DEBUG")
            SET(DEFINES
                REMOVE_SEMIHOSTING_USAGE=1
                ) #Disabled semihosting by default.
                #Enable this for debug context to redirect logs to the debugger.
            set(LIB_FILES
                "${CMAKE_SOURCE_DIR}/out/tflite_micro/Debug/libtflm.a"
            )
        endif() #GCC DEBUG
        #GCC UNITESTDEBUG
        if(CONFIG_BUILD_TYPE_UNITESTDEBUG)
            set(OUT_DIR ${OUT_DIR_SOC}/unitestdebug)
            set_build_config("CM55" "GCC" "UNITESTDEBUG")
            set(DEFINES
            DRIVER_TESTS_ENABLED=1
            SERVICES_TESTS_ENABLED=1
            RUN_UNITY_TEST=1
            )
            set(LIB_FILES
                "${CMAKE_SOURCE_DIR}/out/tflite_micro/Debug/libtflm.a"
            )
        endif() #GCC UNITESTDEBUG
    endif() #GCC CONFIGURATION
endif() #CONFIG_PROJECT_SR110_CM55_FW
#---------------------------END OF SR110_CM55_FW---------------------------------------------------

#---------------------------BOOTLOADER---------------------------------------------------
if(CONFIG_PROJECT_SR110_BOOTLOADER)
    include(${CMAKE_SOURCE_DIR}/bootloader/SR110/SR110_BOOTLOADER.cmake)
    #CONFIGURATION FOR BOOTLOADER
    #AC6 CONFIGURATION
    if(CONFIG_COMPILER_AC6)
        set(LD_SCRIPT ${LD_SCRIPT_BOOTLOADER_AC6})
        set(ASM_FLAGS ${ASM_FLAGS_BOOTLOADER_AC6})
        #AC6 Release
        if(CONFIG_BUILD_TYPE_RELEASE)
            set(OUT_DIR "${OUT_DIR_BOOTLOADER}/release")
            set_build_config("BOOTLOADER" "AC6" "RELEASE")
            SET(DEFINES
                REMOVE_SEMIHOSTING_USAGE=1
                DISABLE_SCATTER_LOADING=1
                )  
        endif() #AC6 Release
        #AC6 Debug
        if(CONFIG_BUILD_TYPE_DEBUG)
            set(OUT_DIR "${OUT_DIR_BOOTLOADER}/debug")
            set_build_config("BOOTLOADER" "AC6" "DEBUG")
            SET(DEFINES
            REMOVE_SEMIHOSTING_USAGE=1
            ) 
        endif() #AC6 Debug
        #AC6 UnitestDebug
        if(CONFIG_BUILD_TYPE_UNITESTDEBUG)
            set(OUT_DIR "${OUT_DIR_BOOTLOADER}/unitestdebug")
            set_build_config("BOOTLOADER" "AC6" "DEBUG")
        endif() #AC6 UnitestDebug
    endif() #AC6 CONFIGURATION
    #GCC CONFIGURATION
    #GCC
    if(CONFIG_COMPILER_GCC)
        set(LD_SCRIPT ${LD_SCRIPT_BOOTLOADER_GCC})
        #GCC Release
        if(CONFIG_BUILD_TYPE_RELEASE)
            set(OUT_DIR "${OUT_DIR_BOOTLOADER}/release")
            set_build_config("BOOTLOADER" "GCC" "RELEASE")
            SET(DEFINES
            REMOVE_SEMIHOSTING_USAGE=1
            DISABLE_SCATTER_LOADING=1
            ) 
        endif()
        #GCC Debug
        if(CONFIG_BUILD_TYPE_DEBUG)
            set(OUT_DIR "${OUT_DIR_BOOTLOADER}/debug")
            set_build_config("BOOTLOADER" "GCC" "DEBUG")
            SET(DEFINES
            REMOVE_SEMIHOSTING_USAGE=1
            ) 
        endif()
        #GCC UnitestDebug
        if(CONFIG_BUILD_TYPE_UNITESTDEBUG)
            set(OUT_DIR "${OUT_DIR_BOOTLOADER}/unitestdebug")
            set_build_config("BOOTLOADER" "GCC" "UNITESTDEBUG")
        endif()
    endif()

endif() #CONFIG_PROJECT_SR110_BOOTLOADER
#---------------------------END OF BOOTLOADER---------------------------------------------------

#---------------------------TENSORFLOW---------------------------------------------------
if(CONFIG_PROJECT_TENSORFLOW)
    include(${CMAKE_SOURCE_DIR}/AI/tflite_micro/TFLITE_MICRO.cmake)
    set(DEFINES
    TF_LITE_STATIC_MEMORY
    TF_LITE_STRIP_ERROR_STRINGS
    CMSIS_NN
    )
    #CONFIGURATION FOR TENSORFLOW
    #AC6 CONFIGURATION
    if(CONFIG_COMPILER_AC6)
        set(AS_FLAGS_GLOBAL ${AS_FLAGS_TENSORFLOW})
        set(LD_SCRIPT ${LD_SCRIPT_TENSORFLOW_AC6})
        #AC6 RELEASE
        if(CONFIG_BUILD_TYPE_RELEASE)
            set(OUT_DIR ${OUT_DIR_TFLM}/release)
            set(DEBUG off)
            set_build_config("TENSORFLOW" "AC6" "RELEASE")
        endif() #AC6 RELEASE
        #AC6 DEBUG
        if(CONFIG_BUILD_TYPE_DEBUG)
            set(OUT_DIR ${OUT_DIR_TFLM}/debug)
            set(OPTIMIZE none)
            set(DEBUG off)
            set_build_config("TENSORFLOW" "AC6" "DEBUG")
        endif() #AC6 DEBUG
        #AC6 UNITESTDEBUG
        if(CONFIG_BUILD_TYPE_UNITESTDEBUG)
            set(OUT_DIR ${OUT_DIR_TFLM}/unitestdebug)
            set(OPTIMIZE none)
            set(DEBUG off)
            set_build_config("TENSORFLOW" "AC6" "DEBUG")
        endif() #AC6 UNITESTDEBUG
    endif() #AC6 CONFIGURATION
    if(CONFIG_COMPILER_GCC) #GCC CONFIGURATION
        set(LD_SCRIPT ${LD_SCRIPT_TENSORFLOW_GCC})
        #GCC RELEASE
        if(CONFIG_BUILD_TYPE_RELEASE)
            set(OUT_DIR ${OUT_DIR_TFLM}/release)
            set(DEBUG off)
            set_build_config("TENSORFLOW" "GCC" "RELEASE")
        endif() #GCC RELEASE
        if(CONFIG_BUILD_TYPE_DEBUG)
            set(OUT_DIR ${OUT_DIR_TFLM}/debug)
            set(OPTIMIZE none)
            set_build_config("TENSORFLOW" "GCC" "DEBUG")
        endif() #GCC DEBUG
        if(CONFIG_BUILD_TYPE_UNITESTDEBUG)
            set(OUT_DIR ${OUT_DIR_TFLM}/unitestdebug)
            set(OPTIMIZE none)
            set_build_config("TENSORFLOW" "GCC" "DEBUG")
        endif() #GCC UNITESTDEBUG
    endif() #GCC CONFIGURATION
endif() #CONFIG_PROJECT_TENSORFLOW
#---------------------------END OF TENSORFLOW---------------------------------------------------


#toolchain configuration
#AC6
if(CONFIG_COMPILER_AC6)
    set(REGISTERED_TOOLCHAIN_ROOT $ENV{AC6_TOOLCHAIN_6_19_0})
    string(REPLACE "\\" "/" REGISTERED_TOOLCHAIN_ROOT "${REGISTERED_TOOLCHAIN_ROOT}")
    include ("${CMAKE_SOURCE_DIR}/tools/cmake/AC6.6.18.0.cmake")

#GCC
elseif(CONFIG_COMPILER_GCC)
    set(REGISTERED_TOOLCHAIN_ROOT $ENV{GCC_TOOLCHAIN_13_2_1})
    string(REPLACE "\\" "/" REGISTERED_TOOLCHAIN_ROOT "${REGISTERED_TOOLCHAIN_ROOT}")
    include ("${CMAKE_SOURCE_DIR}/tools/cmake/GCC.10.3.1.cmake")
endif()

string(JOIN " " CC_FLAGS_GLOBAL_STR ${CC_FLAGS_GLOBAL})
string(JOIN " " CXX_FLAGS_GLOBAL_STR ${CXX_FLAGS_GLOBAL})
string(JOIN " " LD_FLAGS_GLOBAL_STR ${LD_FLAGS_GLOBAL})
string(JOIN " " ASM_FLAGS_STR ${ASM_FLAGS})

# Setup project
project(${TARGET} LANGUAGES ASM C CXX)

set(CMAKE_ASM_FLAGS "${ASM_CPU} ${ASM_BYTE_ORDER} ${ASM_DEFINES} ${ASM_FLAGS_STR}")
set(CMAKE_C_FLAGS "${CC_CPU} ${CC_BYTE_ORDER} ${CC_DEFINES} ${CC_SECURE} ${CC_FLAGS} ${CC_FLAGS_GLOBAL_STR} ${CC_SYS_INC_PATHS}")
set(CMAKE_CXX_FLAGS "${CXX_CPU} ${CXX_BYTE_ORDER} ${CXX_DEFINES} ${CXX_SECURE} ${CXX_FLAGS} ${CXX_FLAGS_GLOBAL_STR} ${CXX_SYS_INC_PATHS}")
set(CMAKE_CXX_LINK_FLAGS "${LD_CPU} ${_LS}\"${LD_SCRIPT}\" ${LD_SECURE} ${LD_FLAGS_GLOBAL_STR} ${LD_FLAGS}")
set(CMAKE_C_LINK_FLAGS "${LD_CPU} ${_LS}\"${LD_SCRIPT}\" ${LD_SECURE} ${LD_FLAGS_GLOBAL_STR} ${LD_FLAGS}")

if(NOT CONFIG_PROJECT_TENSORFLOW)
    add_executable(${TARGET})

    add_subdirectory(examples)
    add_subdirectory(AI)
    add_subdirectory(os)
    add_subdirectory(soc)
    add_subdirectory(drivers)
    add_subdirectory(third_party)
    add_subdirectory(utilities)
    add_subdirectory(board)
    add_subdirectory(off_chip_components)
    add_subdirectory(bootloader)
    add_subdirectory(tests)

    target_include_directories(${TARGET} PUBLIC 
    ${CMAKE_SOURCE_DIR}
    )

    target_link_libraries(${TARGET} ${LIB_FILES})

    #AC6
    if(CONFIG_COMPILER_AC6)
        set_target_properties(${TARGET} PROPERTIES PREFIX "" SUFFIX ".axf" OUTPUT_NAME "${TARGET}" )
        set_target_properties(${TARGET} PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${OUT_DIR} LINK_DEPENDS ${LD_SCRIPT})
    endif()
    #GCC
    if(CONFIG_COMPILER_GCC)
        set_target_properties(${TARGET} PROPERTIES PREFIX "" SUFFIX ".elf" OUTPUT_NAME "${TARGET}" )
        set_target_properties(${TARGET} PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${OUT_DIR} LINK_DEPENDS ${LD_SCRIPT})
    endif()
endif()

if(CONFIG_PROJECT_TENSORFLOW)
    add_library(${TARGET})
    add_subdirectory(AI/tflite_micro)
    #AC6
    if(CONFIG_COMPILER_AC6)
        set_target_properties(${TARGET} PROPERTIES PREFIX "" SUFFIX ".lib" OUTPUT_NAME "tflm")
        set_target_properties(${TARGET} PROPERTIES ARCHIVE_OUTPUT_DIRECTORY ${OUT_DIR})
    endif()

    #GCC
    if(CONFIG_COMPILER_GCC)
        set_target_properties(${TARGET} PROPERTIES PREFIX "" SUFFIX ".a" OUTPUT_NAME "libtflm")
        set_target_properties(${TARGET} PROPERTIES ARCHIVE_OUTPUT_DIRECTORY ${OUT_DIR})
    endif()
endif()
