# Copyright (c) 2025 Synaptics Incorporated
# SPDX-License-Identifier: Apache-2.0

#SRSDK - Tflite_micro - Third_party - CMakeLists.txt

add_subdirectory(cmsis)
add_subdirectory(cmsis_nn)
add_subdirectory(ethos_u_core_driver)
add_subdirectory(flatbuffers)
add_subdirectory(gemmlowp)
add_subdirectory(kissfft)
add_subdirectory(ruy)

target_include_directories(${TARGET} PUBLIC
${CMAKE_CURRENT_LIST_DIR}/third_party/gemmlowp
${CMAKE_CURRENT_LIST_DIR}/third_party/flatbuffers/include
${CMAKE_CURRENT_LIST_DIR}/third_party/kissfft
${CMAKE_CURRENT_LIST_DIR}/third_party/kissfft/tools
${CMAKE_CURRENT_LIST_DIR}/third_party/ruy
${CMAKE_CURRENT_LIST_DIR}/third_party/cmsis_nn
${CMAKE_CURRENT_LIST_DIR}/third_party/cmsis_nn/Include
${CMAKE_CURRENT_LIST_DIR}/third_party/cmsis/CMSIS/Core/Include
${CMAKE_CURRENT_LIST_DIR}/third_party/ethos_u_core_driver/include
)
