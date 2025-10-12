#ML Usecases - UC Person classification - CMakeLists.txt

if(CONFIG_UC_PERSON_CLASSIFICATION_ENABLED)
    target_sources(${TARGET} PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}/uc_person_classification.c
    ${CMAKE_CURRENT_LIST_DIR}/infer.cc
    ${CMAKE_CURRENT_LIST_DIR}/main.c
    )
    if(CONFIG_WQVGA_MODEL)
        target_sources(${TARGET} PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/model_wqvga.cc 
        )
    elseif(CONFIG_VGA_MODEL)
        target_sources(${TARGET} PRIVATE
        ${CMAKE_CURRENT_LIST_DIR}/model_vga.cc 
        )
    endif()
    target_include_directories(${TARGET} PUBLIC
    ${CMAKE_CURRENT_LIST_DIR}
    )
endif()