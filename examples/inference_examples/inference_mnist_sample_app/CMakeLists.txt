#SRSDK Sample Applications - Inference Mnist Model Sample App - CMakeLists.txt

if(CONFIG_INFERENCE_MNIST_MODEL_SAMPLE_APP)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/mnist_model.cc
    ${CMAKE_CURRENT_LIST_DIR}/mnist_model_io.cc
    ${CMAKE_CURRENT_LIST_DIR}/inference_mnist_sample_app.cc
    ${CMAKE_CURRENT_LIST_DIR}/main.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()
