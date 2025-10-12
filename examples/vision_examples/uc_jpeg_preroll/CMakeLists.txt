#SRSDK Usecases - UC JPEG Preroll - CMakeLists.txt

if(CONFIG_UC_DOORBELL_ENABLED OR CONFIG_UC_JPEG_PREROLL_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/uc_jpeg_preroll.c
    ${CMAKE_CURRENT_LIST_DIR}/infer.cc
    ${CMAKE_CURRENT_LIST_DIR}/model.cc
    ${CMAKE_CURRENT_LIST_DIR}/main.c
    )

    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()

