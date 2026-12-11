#SRSDK - Tflite_micro - Tensorflow Lite - kernels - CMakeLists.txt

target_sources(${TARGET} PRIVATE
${CMAKE_CURRENT_LIST_DIR}/internal/portable_tensor_utils.cc
${CMAKE_CURRENT_LIST_DIR}/internal/quantization_util.cc
${CMAKE_CURRENT_LIST_DIR}/internal/reference/portable_tensor_utils.cc
${CMAKE_CURRENT_LIST_DIR}/internal/tensor_utils.cc
${CMAKE_CURRENT_LIST_DIR}/internal/tensor_ctypes.cc
${CMAKE_CURRENT_LIST_DIR}/kernel_util.cc
)
