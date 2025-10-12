#SRSDK OS - CMakeLists.txt

target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/freertos/10.5.1/portable/GCC/ARM_CM55_NTZ/non_secure/portasm.c
    ${CMAKE_CURRENT_LIST_DIR}/freertos/10.5.1/portable/GCC/ARM_CM55_NTZ/non_secure/port.c
    ${CMAKE_CURRENT_LIST_DIR}/freertos/10.5.1/portable/Common/mpu_wrappers.c
)

# Conditionally include heap source file based on the selected config
if(CONFIG_RTOS_FreeRTOS_HEAP_5)
    target_sources(${TARGET} PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/freertos/10.5.1/portable/MemMang/heap_5.c
    )
elseif(CONFIG_RTOS_FreeRTOS_HEAP_4)
    target_sources(${TARGET} PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/freertos/10.5.1/portable/MemMang/heap_4.c
    )
endif()

target_include_directories(${TARGET} PUBLIC
${CMAKE_CURRENT_LIST_DIR}/freertos/10.5.1/config
${CMAKE_CURRENT_LIST_DIR}/freertos/10.5.1/portable/GCC/ARM_CM55_NTZ/non_secure
)
